#!/usr/bin/env python3

import json
import base64

"""
AES nonce reuse (1/2) : challenge solve script
"""

# XOR bytes function
def xor_bytes(a: bytes, b: bytes) -> bytes:
    return bytes(x ^ y for x, y in zip(a, b))

def main():
    # Retrieve user inputs (stats and encrypted save)
    raw_input = input("Enter your stats (JSON format):\n> ")
    stats = json.loads(raw_input)

    raw_input = input("Enter the encrypted save:\n> ")
    encrypted_save = base64.b64decode(raw_input)

    # Perform a XOR between the cleartext and ciphertext to retrieve the keystream
    keystream = xor_bytes(json.dumps(stats).encode(), encrypted_save)

    print("Original stats length:", len(json.dumps(stats)))

    # Modify the save to meet challenge requirements
    stats["total_games"] = "100"  # Set total_games to 100
    stats["winrate"] = "100.0"    # Set winrate to 100%

    print("Modified stats length:", len(json.dumps(stats)))

    # Since the nonce is reused between encryption, the keystream will be the same,
    # so we can reuse it to encrypt our modified save
    result = base64.b64encode(
        xor_bytes(json.dumps(stats).encode(), keystream)
    )
    print(f"Modified save :\n> {result.decode()}")


if __name__ == "__main__":
    main()
