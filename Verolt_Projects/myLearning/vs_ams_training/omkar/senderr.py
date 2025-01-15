import socket
from Crypto.Cipher import AES
from Crypto.Random import get_random_bytes

# Server address and port
SERVER_HOST = '127.0.0.1'
SERVER_PORT = 8080

# Path of file to send
FILE_PATH = 'sent_file.txt'

# AES encryption key (must be 16, 24, or 32 bytes long)
KEY = b'twenty_four_0024'

# Path to save encrypted file
ENCRYPTED_FILE_PATH = 'encrypted_file.enc'

def encrypt_file(file_data, key):
    cipher = AES.new(key, AES.MODE_EAX)
    nonce = cipher.nonce
    ciphertext, tag = cipher.encrypt_and_digest(file_data)
    return nonce + tag + ciphertext

def main():
    # Create socket
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        # Connect to server
        s.connect((SERVER_HOST, SERVER_PORT))

        # Read file
        with open(FILE_PATH, 'rb') as file:
            file_data = file.read()

        # Encrypt file data
        encrypted_data = encrypt_file(file_data, KEY)

        # Save encrypted data to file
        with open(ENCRYPTED_FILE_PATH, 'wb') as encrypted_file:
            encrypted_file.write(encrypted_data)

        print(f"Encrypted file saved as {ENCRYPTED_FILE_PATH}")

        # Send encrypted file data
        s.sendall(encrypted_data)

        print(f"File {FILE_PATH} sent successfully!")

if __name__ == "__main__":
    main()
