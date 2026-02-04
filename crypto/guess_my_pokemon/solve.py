#!/usr/bin/env python3

import requests
import hashlib
import base64

from Crypto.Cipher import AES
from Crypto.Util.Padding import pad, unpad
from tqdm import tqdm

APP = "http://127.0.0.1:5001"

# Helper for solving proof-of-work
def solve_pow(challenge: str, difficulty: int):
    prefix = "0" * difficulty
    nonce = 0

    while True:
        data = f"{challenge}{nonce}".encode("utf-8")
        hash_hex = hashlib.sha256(data).hexdigest()

        if hash_hex.startswith(prefix):
            return {
                "challenge": challenge,
                "nonce": nonce,
                "hash": hash_hex
            }

        nonce += 1

def encrypt_pokemon(pokemon: str, iv: bytes, timestamp: str) -> str:
    # Compute the candidate key (SHA256(uniqid))
    key = hashlib.sha256(timestamp.encode()).digest()

    # Init AES-256-CBC cipher
    cipher = AES.new(key, AES.MODE_CBC, iv)
    encrypted = cipher.encrypt(pad(pokemon.encode(), AES.block_size))

    return base64.b64encode(iv + encrypted).decode()

def decrypt_pokemon(encrypted: bytes, key: str, iv: bytes) -> str:
    # Compute the key (SHA256(uniqid))
    key_hash = hashlib.sha256(key.encode()).digest()

    # Init AES-256-CBC cipher
    cipher = AES.new(key_hash, AES.MODE_CBC, iv)
    decrypted = cipher.decrypt(encrypted)

    return unpad(decrypted, AES.block_size).decode()

def main():
    sess = requests.Session()
    resp = sess.get(f"{APP}/api/game").json()

    # Get game infos
    start_time = resp["game_start_timestamp"]
    encrypted_hint = resp["game"]["encrypted_hint"]

    # Solve the PoW
    pow_data = sess.get(f"{APP}/api/pow-challenge").json()
    pow = solve_pow(pow_data["challenge"], pow_data["difficulty"])

    # Guess a random Pokemon
    guess = "Charizard"
    body = {
        "guess": guess,
        "pow": pow
    }
    resp = sess.post(f"{APP}/api/guess", json=body).json()
    encrypted_guess = resp["encrypted_guess"]

    print("[*] Game infos")
    print("Timestamp (hex):", hex(start_time))
    print("Guess:", guess)
    print("Encrypted guess:", encrypted_guess)

    print("[*] Brute-force microseconds of uniqid key")
    iv = base64.b64decode(encrypted_guess)[:16]
    tmstp_hex = hex(start_time)[2:]
    uniqid_key = None

    for ms in tqdm(range(0x100000)):
        candidate = f"{tmstp_hex}{ms:05x}"
        if encrypt_pokemon(guess, iv, candidate) == encrypted_guess:
            print("[+] Found candidate ! Key is:", candidate)
            uniqid_key = candidate
            break
    
    if uniqid_key is None:
        print("[-] No key found")
        return

    print("[*] Decrypt Pokemon to flag")
    encrypted_pokemon = base64.b64decode(encrypted_hint)[16:]
    iv = base64.b64decode(encrypted_hint)[:16]
    pokemon = decrypt_pokemon(encrypted_pokemon, uniqid_key, iv)
    print("[+] Pokemon is:", pokemon)

    # Solve the PoW (again)
    pow_data = sess.get(f"{APP}/api/pow-challenge").json()
    pow = solve_pow(pow_data["challenge"], pow_data["difficulty"])
    body = {
        "guess": pokemon,
        "pow": pow
    }
    # Send the correct guess
    resp = sess.post(f"{APP}/api/guess", json=body).json()
    print("[+] Flag:", resp["flag"])


if __name__ == "__main__":
    main()
