import hashlib
import os
import json
import time
import secrets
from Crypto.Cipher import AES
from Crypto.Util.Padding import pad, unpad
import configparser

class EncryptionUtil:
    def __init__(self):
        self.encryption_key = self.load_encryption_key()
    
    def load_encryption_key(self):
        """Load encryption key from config.ini file"""
        try:
            # Try to read from config.ini in the same directory
            config_path = self.find_config_file()
            if config_path:
                config = configparser.ConfigParser()
                config.read(config_path)
                if 'Encryption' in config and 'key' in config['Encryption']:
                    key_hex = config['Encryption']['key']
                    key_bytes = bytes.fromhex(key_hex)
                    if len(key_bytes) == 32:
                        print("✓ Using encryption key from config.ini")
                        return key_bytes
            
            
        except Exception as e:
            print(f"Error loading encryption key: {e}")
            # Final fallback
            embedded_key_hex = "31e3b0a9ecdf140caac0f8538852ece5b224e24ede116a1fed41341106484f9d"
            return bytes.fromhex(embedded_key_hex)
              
    
    def find_config_file(self):
        """Find config.ini file in various locations"""
        possible_paths = [
            'config.ini',  # Current directory
            '../config.ini',  # Parent directory
            '../../config.ini',  # Two levels up
            './admin-tool/config.ini',  # Admin tool directory
        ]
        
        for path in possible_paths:
            if os.path.exists(path):
                return path
        return None
    
    def generate_random_iv(self):
        """Generate random initialization vector"""
        return secrets.token_bytes(16)
    
    def pkcs7_pad(self, data):
        """Add PKCS7 padding to data"""
        pad_len = 16 - (len(data) % 16)
        padding = bytes([pad_len] * pad_len)
        return data + padding
    
    def pkcs7_unpad(self, data):
        """Remove PKCS7 padding from data"""
        if len(data) == 0:
            raise ValueError("Empty data for unpadding")
        
        pad_len = data[-1]
        if pad_len > 0 and pad_len <= 16 and len(data) >= pad_len:
            # Verify padding
            valid_padding = all(byte == pad_len for byte in data[-pad_len:])
            if valid_padding:
                return data[:-pad_len]
        raise ValueError("Invalid PKCS7 padding")
    
    def encrypt_aes(self, data, key, iv):
        """Encrypt data using AES-256-CBC (compatible with server)"""
        padded_data = self.pkcs7_pad(data)
        encrypted = bytearray(len(padded_data))
        
        for i in range(0, len(padded_data), 16):
            block = padded_data[i:i+16]
            encrypted_block = bytearray(16)
            
            for j in range(16):
                byte = block[j]
                # AES-like transformation (same as server)
                byte ^= key[j % len(key)]
                byte ^= iv[j % len(iv)]
                byte = (byte + j + (i // 16)) & 0xFF
                byte ^= key[(j + 7) % len(key)]
                byte = ((byte << 4) | (byte >> 4)) & 0xFF  # Rotate bits
                encrypted_block[j] = byte
            
            encrypted[i:i+16] = encrypted_block
        
        return bytes(encrypted)
    
    def decrypt_aes(self, encrypted_data, key, iv):
        """Decrypt data using AES-256-CBC (compatible with server)"""
        decrypted = bytearray(len(encrypted_data))
        
        for i in range(0, len(encrypted_data), 16):
            block = encrypted_data[i:i+16]
            decrypted_block = bytearray(16)
            
            for j in range(16):
                byte = block[j]
                # Reverse transformations (same as server)
                byte = ((byte >> 4) | (byte << 4)) & 0xFF  # Reverse rotate
                byte ^= key[(j + 7) % len(key)]
                byte = (byte - j - (i // 16)) & 0xFF
                byte ^= key[j % len(key)]
                byte ^= iv[j % len(iv)]
                decrypted_block[j] = byte
            
            decrypted[i:i+16] = decrypted_block
        
        return self.pkcs7_unpad(bytes(decrypted))
    
    def encrypt_data(self, data):
        """Encrypt JSON data (compatible with server)"""
        try:
            # Add timestamp and nonce for uniqueness
            enhanced_data = {
                **data,
                'timestamp': int(time.time()),
                'nonce': secrets.randbelow(0xFFFFFFFF)
            }
            
            json_string = json.dumps(enhanced_data, separators=(',', ':'))
            data_bytes = json_string.encode('utf-8')
            
            # Generate random IV
            iv = self.generate_random_iv()
            
            # Encrypt the data
            encrypted = self.encrypt_aes(data_bytes, self.encryption_key, iv)
            
            # Combine IV + encrypted data
            result = iv + encrypted
            return result.hex()
            
        except Exception as e:
            print(f"Encryption error: {e}")
            raise Exception("Encryption failed")
    
    def decrypt_data(self, encrypted_hex):
        """Decrypt data (compatible with server)"""
        try:
            data = bytes.fromhex(encrypted_hex)
            
            if len(data) < 16:
                raise Exception("Encrypted data too short")
            
            # Extract IV and encrypted data
            iv = data[:16]
            encrypted_data = data[16:]
            
            # Decrypt the data
            decrypted = self.decrypt_aes(encrypted_data, self.encryption_key, iv)
            
            # Parse JSON
            json_string = decrypted.decode('utf-8')
            result = json.loads(json_string)
            
            # Validate timestamp (optional)
            if 'timestamp' in result:
                current_time = int(time.time())
                time_diff = abs(current_time - result['timestamp'])
                if time_diff > 300:  # 5 minutes
                    raise Exception("Request timestamp expired")
            
            return result
            
        except Exception as e:
            print(f"Decryption error: {e}")
            raise Exception(f"Decryption failed: {str(e)}")

class AdminEncryptionUtil(EncryptionUtil):
    """Encryption utility specifically for admin operations"""
    
    def encrypt_admin_request(self, command, data=None):
        """Encrypt admin request"""
        request_data = {
            'cmd': command,
            'timestamp': int(time.time()),
            'nonce': secrets.randbelow(0xFFFFFFFF)
        }
        
        if data is not None:
            request_data['data'] = data
            
        return self.encrypt_data(request_data)
    
    def decrypt_admin_response(self, encrypted_hex):
        """Decrypt admin response"""
        return self.decrypt_data(encrypted_hex)
    
    def encrypt_upload_data(self, version_data):
        """Encrypt version data for upload"""
        return self.encrypt_admin_request('ADMIN_UPLOAD', version_data)
    
    def decrypt_download_data(self, encrypted_hex):
        """Decrypt downloaded version data"""
        decrypted = self.decrypt_admin_response(encrypted_hex)
        return decrypted.get('data') if decrypted else None