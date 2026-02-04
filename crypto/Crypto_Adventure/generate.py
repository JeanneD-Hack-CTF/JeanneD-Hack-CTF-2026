#!/usr/bin/env python3
"""
Générateur du challenge Crypto Adventure
Génère les messages chiffrés pour le jeu.

Salle 1  : César
Salle 2  : Substitution
Salle 3  : XOR (flag chiffré, affiché en hex)
"""

import random
import string


def caesar_cipher(text: str, shift: int) -> str:
    """Chiffre avec César (décalage)"""
    result = ""
    for char in text:
        if char.isalpha():
            ascii_offset = 65 if char.isupper() else 97
            shifted = (ord(char) - ascii_offset + shift) % 26
            result += chr(shifted + ascii_offset)
        else:
            result += char
    return result


def substitution_cipher(text: str, key_map: dict) -> str:
    """Chiffre avec substitution monoalphabétique"""
    result = ""
    for char in text:
        if char.isalpha():
            if char.isupper():
                result += key_map.get(char, char)
            else:
                result += key_map.get(char.upper(), char).lower()
        else:
            result += char
    return result


def create_substitution_key() -> dict:
    """Crée une clé de substitution aléatoire"""
    alphabet = list(string.ascii_uppercase)
    shuffled = alphabet.copy()
    random.shuffle(shuffled)
    return dict(zip(alphabet, shuffled))


def xor_encrypt_bytes(plaintext: bytes, key: bytes) -> bytes:
    """Chiffre en XOR (clé répétée) et renvoie des bytes"""
    return bytes([plaintext[i] ^ key[i % len(key)] for i in range(len(plaintext))])


def main() -> None:
    # Flag à mettre dans le challenge
    flag = "JDHACK{C4ES4R_W4S_A_G4M3R}"

    # Message 1 : Chiffrement de César (décalage de 3)
    message1 = "WELCOME TO THE FIRST CHAMBER"
    encrypted1 = caesar_cipher(message1, 3)

    # Message 2 : Substitution simple
    message2 = "THE SECOND ROOM REQUIRES PATIENCE"
    sub_key = create_substitution_key()
    encrypted2 = substitution_cipher(message2, sub_key)

    # Message 3 : Flag chiffré en XOR (clé répétée)
    xor_key = b"VIDEO"  # clé courte, thème jeux vidéo
    encrypted_flag_bytes = xor_encrypt_bytes(flag.encode(), xor_key)
    encrypted_flag_hex = encrypted_flag_bytes.hex()

    # Sauvegarder la clé de substitution pour le jeu
    sub_key_str = "".join([sub_key.get(chr(65 + i), chr(65 + i)) for i in range(26)])

    # Générer le fichier Python avec les données
    code = f'''# Données chiffrées générées automatiquement
# Ne pas modifier manuellement !

# Message 1 : Chiffrement de César (décalage de 3)
ENCRYPTED_MESSAGE_1 = "{encrypted1}"

# Message 2 : Substitution simple
ENCRYPTED_MESSAGE_2 = "{encrypted2}"
SUBSTITUTION_KEY = "{sub_key_str}"

# Message 3 : Flag chiffré en XOR (affiché en hex)
ENCRYPTED_FLAG_HEX = "{encrypted_flag_hex}"

# Flag attendu pour vérification
EXPECTED_FLAG = "{flag}"
'''

    with open("game_data.py", "w") as f:
        f.write(code)

    print("[+] Fichier game_data.py généré avec succès !")
    print(f"\n[*] Message 1 (César)           : {encrypted1}")
    print(f"[*] Message 2 (Substitution)    : {encrypted2}")
    print(f"[*] Flag chiffré (XOR, hex)     : {encrypted_flag_hex}")
    print(f"[*] Flag attendu                : {flag}")
    print("\n[+] Tu peux maintenant lancer le jeu avec : python3 game.py")


if __name__ == "__main__":
    main()

