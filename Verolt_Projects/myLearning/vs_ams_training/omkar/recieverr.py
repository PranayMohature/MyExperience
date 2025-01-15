# 'C:/Users/Omkar Nakate/Documents/filetransferr/recvr/received.txt'

import socket
from Crypto.Cipher import AES

# Server address and port
SERVER_HOST = '127.0.0.1'
SERVER_PORT = 8080

# Path to save received file
RECEIVED_FILE_PATH = 'C:/Users/Omkar Nakate/Documents/filetransferr/recvr/received.txt'

# AES encryption key (must be 16, 24, or 32 bytes long)
KEY = b'twenty_four_0024'

def decrypt_file(encrypted_data, key):
    nonce = encrypted_data[:16]
    tag = encrypted_data[16:32]
    ciphertext = encrypted_data[32:]
    cipher = AES.new(key, AES.MODE_EAX, nonce=nonce)
    decrypted_data = cipher.decrypt_and_verify(ciphertext, tag)
    return decrypted_data

def main():
    # Create socket
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        # Bind socket to server address and port
        s.bind((SERVER_HOST, SERVER_PORT))
        
        # Listen for incoming connections
        s.listen(1)
        print(f"Receiver is listening on {SERVER_HOST}:{SERVER_PORT}")

        # Accept connection from sender
        conn, addr = s.accept()
        print(f"Connected to sender: {addr}")

        # Receive encrypted file data
        encrypted_data = b''
        while True:
            data = conn.recv(1024)
            if not data:
                break
            encrypted_data += data

        # Decrypt file data
        decrypted_data = decrypt_file(encrypted_data, KEY)

        # Write decrypted data to file
        with open(RECEIVED_FILE_PATH, 'wb') as file:
            file.write(decrypted_data)
        
        print("File received and decrypted successfully!")
        print(f"File saved as {RECEIVED_FILE_PATH}")

if __name__ == "__main__":
    main()
