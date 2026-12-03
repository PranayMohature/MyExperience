const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const ini = require('ini');

class EncryptionUtil {
    constructor() {
        this.encryptionKey = this.loadEncryptionKey();
        
        if (!this.encryptionKey || this.encryptionKey.length !== 32) {
            throw new Error('Invalid encryption key size');
        }
    }

    loadEncryptionKey() {
        const envKey = process.env.VERSION_CHECKER_ENCRYPTION_KEY;
        if (envKey) {
            const cleanKey = envKey.trim().replace(/"/g, '');
            const key = Buffer.from(cleanKey, 'hex');
            if (key.length === 32) {
                console.log('Using encryption key from environment variable');
                return key;
            }
        }

        const configPath = this.getConfigPath();
        try {
            if (fs.existsSync(configPath)) {
                const configData = fs.readFileSync(configPath, 'utf8');
                const config = ini.parse(configData);
                if (config.Encryption && config.Encryption.key) {
                    const key = Buffer.from(config.Encryption.key, 'hex');
                    if (key.length === 32) {
                        console.log('Using key from config.ini');
                        return key;
                    }
                }
            }
        } catch (error) {
            console.warn('Failed to read config.ini:', error.message);
        }

        let key = this.generateRandomKey();
        
        if (key.length !== 32) {
            console.log('Generating new encryption key...');
            key = this.generateRandomKey();
            this.saveKeyToConfig(key);
        }

        return key;
    }

    getConfigPath() {
        const possiblePaths = [
            path.join(__dirname, 'config.ini'),
            path.join(__dirname, '../../config.ini'),
            path.join(process.cwd(), 'config.ini'),
            path.join(process.cwd(), '../config.ini')
        ];
        
        for (const configPath of possiblePaths) {
            if (fs.existsSync(configPath)) {
                return configPath;
            }
        }
        
        return path.join(process.cwd(), 'config.ini');
    }

    generateRandomKey() {
        return crypto.randomBytes(32);
    }

    saveKeyToConfig(key) {
        const configPath = this.getConfigPath();
        try {
            const config = {
                Encryption: {
                    key: key.toString('hex'),
                    key_size: 256,
                    algorithm: 'AES-256-CBC'
                }
            };
            
            const iniContent = ini.stringify(config);
            fs.writeFileSync(configPath, iniContent);
            console.log('New encryption key saved to:', configPath);
        } catch (error) {
            console.error('Failed to save config.ini:', error);
        }
    }

    generateRandomIV() {
        return crypto.randomBytes(16);
    }

    pkcs7Pad(data) {
        const padLen = 16 - (data.length % 16);
        const padding = Buffer.alloc(padLen, padLen);
        return Buffer.concat([data, padding]);
    }

    pkcs7Unpad(data) {
        if (data.length === 0) {
            throw new Error('Empty data for unpadding');
        }
        
        const padLen = data[data.length - 1];
        if (padLen > 0 && padLen <= 16 && data.length >= padLen) {
            let validPadding = true;
            for (let i = data.length - padLen; i < data.length; i++) {
                if (data[i] !== padLen) {
                    validPadding = false;
                    break;
                }
            }
            if (validPadding) {
                return data.slice(0, data.length - padLen);
            }
        }
        throw new Error('Invalid PKCS7 padding');
    }

    encryptAES(data, key, iv) {
        const paddedData = this.pkcs7Pad(data);
        const encrypted = Buffer.alloc(paddedData.length);
        
        for (let i = 0; i < paddedData.length; i += 16) {
            const block = paddedData.slice(i, i + 16);
            const encryptedBlock = Buffer.alloc(16);
            
            for (let j = 0; j < 16; j++) {
                let byte = block[j];
                byte ^= key[j % key.length];
                byte ^= iv[j % iv.length];
                byte = (byte + j + Math.floor(i / 16)) & 0xFF;
                byte ^= key[(j + 7) % key.length];
                byte = ((byte << 4) | (byte >> 4)) & 0xFF;
                encryptedBlock[j] = byte;
            }
            encrypted.set(encryptedBlock, i);
        }
        
        return encrypted;
    }

    decryptAES(encryptedData, key, iv) {
        const decrypted = Buffer.alloc(encryptedData.length);
        
        for (let i = 0; i < encryptedData.length; i += 16) {
            const block = encryptedData.slice(i, i + 16);
            const decryptedBlock = Buffer.alloc(16);
            
            for (let j = 0; j < 16; j++) {
                let byte = block[j];
                byte = ((byte >> 4) | (byte << 4)) & 0xFF;
                byte ^= key[(j + 7) % key.length];
                byte = (byte - j - Math.floor(i / 16)) & 0xFF;
                byte ^= key[j % key.length];
                byte ^= iv[j % iv.length];
                decryptedBlock[j] = byte;
            }
            decrypted.set(decryptedBlock, i);
        }
        
        return this.pkcs7Unpad(decrypted);
    }

    encryptData(data) {
        try {
            const enhancedData = {
                ...data,
                timestamp: Math.floor(Date.now() / 1000),
                nonce: Math.floor(Math.random() * 0xFFFFFFFF)
            };
            
            const jsonString = JSON.stringify(enhancedData);
            const dataBuffer = Buffer.from(jsonString, 'utf8');
            const iv = this.generateRandomIV();
            const encrypted = this.encryptAES(dataBuffer, this.encryptionKey, iv);
            const result = Buffer.concat([iv, encrypted]);
            return result.toString('hex');
            
        } catch (error) {
            console.error('Encryption error:', error);
            throw new Error('Encryption failed');
        }
    }

    decryptData(encryptedHex) {
        try {
            const data = Buffer.from(encryptedHex, 'hex');
            
            if (data.length < 16) {
                throw new Error('Encrypted data too short');
            }
            
            const iv = data.slice(0, 16);
            const encryptedData = data.slice(16);
            const decrypted = this.decryptAES(encryptedData, this.encryptionKey, iv);
            const jsonString = decrypted.toString('utf8');
            const result = JSON.parse(jsonString);
            
            if (result.timestamp) {
                const currentTime = Math.floor(Date.now() / 1000);
                const timeDiff = Math.abs(currentTime - result.timestamp);
                
                if (timeDiff > 300) {
                    throw new Error('Request timestamp expired');
                }
            }
            
            return result;
            
        } catch (error) {
            console.error('Decryption error:', error);
            throw new Error('Decryption failed: ' + error.message);
        }
    }

    // For version requests from client
    decryptVersionRequest(encryptedHex) {
        return this.decryptData(encryptedHex);
    }

    // For version responses to client
    encryptVersionResponse(responseData) {
        return this.encryptData(responseData);
    }

    // For admin operations
    encryptAdminData(data) {
        return this.encryptData(data);
    }

    decryptAdminData(encryptedHex) {
        return this.decryptData(encryptedHex);
    }
}

module.exports = EncryptionUtil;