"""
Version Manager - Admin Tool for Software Version Server
Command-line interface for managing server version data
"""

import argparse
import json
import requests
import sys
import os
from encryption_util import AdminEncryptionUtil

class VersionManager:
    def __init__(self, server_url="http://47.237.6.225:3333"):
        self.server_url = server_url
        self.encryption_util = AdminEncryptionUtil()
        self.key = None    
    def download_config(self, output_file, encrypt=True):
        """Download current configuration from server"""
        try:
            # print(f"Downloading configuration from {self.server_url}...")
            
            if encrypt:
                # Try encrypted download
                response = requests.get(f"{self.server_url}/admin/download-encrypted", timeout=30)
                if response.status_code == 200:
                    result = response.json()
                    if result.get('success'):
                        encrypted_data = result['data']
                        # Decrypt the data
                        version_data = self.encryption_util.decrypt_download_data(encrypted_data)
                        if version_data:
                            with open(output_file, 'w', encoding='utf-8') as f:
                                json.dump(version_data, f, indent=2)
                            print(f"✓ Encrypted configuration downloaded")
                            return True
                    else:
                        print(f"✗ Encrypted download failed: {result.get('error', 'Unknown error')}")
                
                print("⚠ Encrypted download failed, trying regular download...")
            
            # Regular download (fallback)
            response = requests.get(f"{self.server_url}/admin/download", timeout=30)
            
            if response.status_code == 200:
                data = response.json()
                if data.get('success'):
                    version_data = data['data']
                    with open(output_file, 'w', encoding='utf-8') as f:
                        json.dump(version_data, f, indent=2)
                    print(f"✓ Configuration saved to: {output_file}")
                    return True
                else:
                    print(f"✗ Server error: {data.get('error', 'Unknown error')}")
                    return False
            else:
                print(f"✗ HTTP Error: {response.status_code}")
                return False
                
        except requests.exceptions.ConnectionError:
            print(f"✗ Error: Cannot connect to server at {self.server_url}")
            print("Make sure the server is running and the URL is correct.")
            return False
        except Exception as e:
            print(f"✗ Error downloading configuration: {e}")
            return False
    
    def upload_config(self, input_file, encrypt=True):
        """Upload configuration to server"""
        try:
            # print(f"Uploading configuration to {self.server_url}...")
            
            # Read the configuration file
            with open(input_file, 'r', encoding='utf-8') as f:
                version_data = json.load(f)
            
            # Validate the data structure
            if not self.validate_version_data(version_data):
                return False
            
            if encrypt:
                # Try encrypted upload
                encrypted_data = self.encryption_util.encrypt_upload_data(version_data)
                response = requests.post(
                    f"{self.server_url}/admin/upload-encrypted",
                    json={"data": encrypted_data},
                    timeout=30
                )
                
                if response.status_code == 200:
                    result = response.json()
                    if result.get('success'):
                        print("✓ Configuration uploaded successfully with encryption!")
                        return True
                    else:
                        print(f"✗ Encrypted upload failed: {result.get('error', 'Unknown error')}")
                        return False
                else:
                    print(f"✗ Encrypted upload HTTP Error: {response.status_code}")
                    return False
            
            # Regular upload (only if encrypt=False)
            response = requests.post(
                f"{self.server_url}/admin/upload",
                json={"data": version_data},
                timeout=30
            )
            
            if response.status_code == 200:
                result = response.json()
                if result.get('success'):
                    print("✓ Configuration uploaded successfully!")
                    return True
                else:
                    print(f"✗ Upload failed: {result.get('error', 'Unknown error')}")
                    return False
            else:
                print(f"✗ HTTP Error: {response.status_code}")
                return False
                
        except FileNotFoundError:
            print(f"✗ Error: File not found: {input_file}")
            return False
        except json.JSONDecodeError:
            print(f"✗ Error: Invalid JSON file: {input_file}")
            return False
        except requests.exceptions.ConnectionError:
            print(f"✗ Error: Cannot connect to server at {self.server_url}")
            return False
        except Exception as e:
            print(f"✗ Error uploading configuration: {e}")
            return False
        
    def validate_version_data(self, data):
        """Validate the version data structure"""
        try:
            if not isinstance(data, dict):
                print("✗ Error: Data must be a JSON object")
                return False
            
            if 'version_info' not in data:
                print("✗ Error: Missing 'version_info' field")
                return False
            
            if not isinstance(data['version_info'], list):
                print("✗ Error: 'version_info' must be an array")
                return False
            
            product_ids = set()
            product_names = set()
            
            for i, item in enumerate(data['version_info']):
                if not isinstance(item, dict):
                    print(f"✗ Error: Item {i} must be an object")
                    return False
                
                required_fields = ['product', 'product_id', 'latest_version', 'link']
                for field in required_fields:
                    if field not in item:
                        print(f"✗ Error: Missing required field '{field}' in item {i}")
                        return False
                
                version_fields = ['major', 'minor', 'patch']
                for field in version_fields:
                    if field not in item['latest_version']:
                        print(f"✗ Error: Missing version field '{field}' in item {i}")
                        return False
                
                 # Validate version numbers are integers
                try:
                    int(item['latest_version']['major'])
                    int(item['latest_version']['minor'])
                    int(item['latest_version']['patch'])
                    int(item['product_id'])
                except ValueError:
                    print(f"✗ Error: Version numbers and product_id must be integers in item {i}")
                    return False
            
            # Check for unique product_id
                product_id = item['product_id']
                if product_id in product_ids:
                    print(f"✗ Error: Duplicate product_id {product_id} in item {i}")
                    return False
                product_ids.add(product_id)
                
                # Check for unique product names
                product_name = item['product']
                if product_name in product_names:
                    print(f"✗ Error: Duplicate product name '{product_name}' in item {i}")
                    return False
                product_names.add(product_name)
            
            print("✓ Data validation successful")
            return True
            
        except Exception as e:
            print(f"✗ Validation error: {e}")
            return False
    
    def test_connection(self):
        """Test connection to server"""
        try:
            response = requests.get(f"{self.server_url}/status", timeout=10)
            if response.status_code == 200:
                # print("✓ Server connection successful")
                
                # Test encrypted connection
                # if self.test_encrypted_connection():
                #     print("✓ Encrypted communication established")
                # else:
                #     print("⚠ Encrypted communication not available")
                
                return True
            else:
                print("✗ Server connection failed")
                return False
        except Exception as e:
            print(f"✗ Cannot connect to server: {e}")
            return False
        
    def test_encrypted_connection(self):
        """Test if encrypted communication works"""
        try:
            # Create a test request using the same encryption as client
            test_data = {
                'cmd': 'VERSION',
                'ID': 'TestApp',
                'major': 1,
                'minor': 0,
                'patch': 0
            }
            
            encrypted_command = self.encryption_util.encrypt_data(test_data)
            
            # Send to version endpoint (which supports encryption)
            response = requests.post(
                f"{self.server_url}/version",
                json={
                    'ID': 'TestApp',
                    'COMMAND': encrypted_command
                },
                timeout=10
            )
            
            return response.status_code == 200
        except:
            return False

def main():
    parser = argparse.ArgumentParser(description='Version Manager - Admin Tool')
    parser.add_argument('--cmd', required=True, choices=['download', 'upload', 'test'], 
                       help='Command to execute')
    parser.add_argument('--server', default='http://47.237.6.225:3333', 
                       help='Server URL (default: http://47.237.6.225:3333)')
    parser.add_argument('--output', help='Output file for download')
    parser.add_argument('--file', help='Input file for upload')
    parser.add_argument('--no-encrypt', action='store_true', 
                       help='Disable encryption (use regular communication)')
    
    args = parser.parse_args()
    
    manager = VersionManager(server_url=args.server)
    
    if args.cmd == 'test':
        success = manager.test_connection()
        sys.exit(0 if success else 1)
    
    elif args.cmd == 'download':
        if not args.output:
            print("✗ Error: --output parameter is required for download")
            sys.exit(1)
        success = manager.download_config(args.output, encrypt=not args.no_encrypt)
        sys.exit(0 if success else 1)
    
    elif args.cmd == 'upload':
        if not args.file:
            print("✗ Error: --file parameter is required for upload")
            sys.exit(1)
        success = manager.upload_config(args.file, encrypt=not args.no_encrypt)
        sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()