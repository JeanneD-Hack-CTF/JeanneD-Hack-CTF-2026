from Crypto.Cipher import AES
from Crypto.Random import get_random_bytes
from Crypto.Util.Padding import pad, unpad
import base64

def _pad_key(key: str) -> bytes:
    """Pad key to 32 bytes for AES-256"""
    key_bytes = key.encode('utf-8')
    if len(key_bytes) >= 32:
        return key_bytes[:32]
    else:
        padded = bytearray(32)
        padded[:len(key_bytes)] = key_bytes
        return bytes(padded)

def get_server_key() -> bytes:
    """Get the server key - import here to avoid circular imports"""
    from main import SERVER_KEY
    return _pad_key(SERVER_KEY)

def encrypt(data: str) -> str:
    """Encrypt data using AES-256-CBC with the server key"""
    key = get_server_key()
    iv = get_random_bytes(16)  # Generate random IV
    cipher = AES.new(key, AES.MODE_CBC, iv)
    padded_data = pad(data.encode(), AES.block_size)
    encrypted_data = cipher.encrypt(padded_data)
    # Combine IV and encrypted data, then base64 encode
    return base64.b64encode(iv + encrypted_data).decode('utf-8')

def decrypt(encrypted_data: str) -> str:
    """Decrypt data using AES-256-CBC with the server key"""
    try:
        key = get_server_key()
        # Decode base64 and split IV and ciphertext
        raw = base64.b64decode(encrypted_data.encode('utf-8'))
        iv = raw[:16]
        ciphertext = raw[16:]
        
        cipher = AES.new(key, AES.MODE_CBC, iv)
        decrypted_data = unpad(cipher.decrypt(ciphertext), AES.block_size)
        return decrypted_data.decode('utf-8')
    except Exception as e:
        print(f"Decryption error: {e}")
        raise  # Re-raise the exception so the main.py can catch it