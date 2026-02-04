#!/usr/bin/env python3

import requests
import hashlib
import time


APP = "http://127.0.0.1:5000"
BURP = {
    "http" : "http://127.0.0.1:8080",
    "https": "http://127.0.0.1:8080"
}

def solve_pow(challenge: str, difficulty: int):
    prefix = "0" * difficulty
    nonce = 0

    start = time.perf_counter()

    while True:
        data = f"{challenge}{nonce}".encode("utf-8")
        hash_hex = hashlib.sha256(data).hexdigest()

        if hash_hex.startswith(prefix):
            elapsed = time.perf_counter() - start
            print(f"[*] PoW solving Time: {elapsed:.6f} s")

            return {
                "challenge": challenge,
                "nonce": nonce,
                "hash": hash_hex
            }

        nonce += 1

def main():
    sess = requests.Session()
    sess.proxies = BURP

    sess.get(APP)
    resp = sess.get(f"{APP}/api/game")
    
    # Guess a random Pokemon
    guess = "Charizard"

    # Perform random guess while Pokemon is incorrect
    while 1:
        # Solve the PoW
        pow_data = sess.get(f"{APP}/api/pow-challenge").json()
        pow = solve_pow(pow_data["challenge"], pow_data["difficulty"])

        print("[*] Send guess:", guess)
        body = {
            "guess": guess,
            "pow": pow
        }
        resp = sess.post(f"{APP}/api/guess", json=body).json()

        if resp["correct"] == True:
            break

        # Solve the PoW for resetting
        pow_data = sess.get(f"{APP}/api/pow-challenge").json()
        pow = solve_pow(pow_data["challenge"], pow_data["difficulty"])

        # Reset the game
        print("[*] Reset game")
        sess.post(f"{APP}/api/new", json={"pow": pow})

    # Found the flag
    print("[+] Found:", resp)


if __name__ == "__main__":
    main()
