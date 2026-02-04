from Crypto.Cipher import AES
from Crypto.Random import get_random_bytes
from Crypto.Util.Padding import pad, unpad
import base64

# Shared AES key - 32 bytes for AES-256
AES_KEY = b'MyStr0ngSecretK3yForOcarin42024!'

def encrypt(data: str) -> str:
    """Encrypt data using AES-256-CBC with the hardcoded key"""
    iv = get_random_bytes(16)  # Generate random IV
    cipher = AES.new(AES_KEY, AES.MODE_CBC, iv)
    padded_data = pad(data.encode(), AES.block_size)
    encrypted_data = cipher.encrypt(padded_data)
    # Combine IV and encrypted data, then base64 encode
    return base64.b64encode(iv + encrypted_data).decode('utf-8')

def decrypt(encrypted_data: str) -> str:
    """Decrypt data using AES-256-CBC with the hardcoded key"""
    try:
        # Decode base64 and split IV and ciphertext
        raw = base64.b64decode(encrypted_data.encode('utf-8'))
        iv = raw[:16]
        ciphertext = raw[16:]
        
        cipher = AES.new(AES_KEY, AES.MODE_CBC, iv)
        decrypted_data = unpad(cipher.decrypt(ciphertext), AES.block_size)
        return decrypted_data.decode('utf-8')
    except Exception as e:
        print(f"Decryption error: {e}")
        return ""