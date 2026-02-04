#!/usr/bin/env python3
import binascii

# Chiffré récupéré (à adapter avec la valeur vue en jeu)
CT_HEX = "1c0d0c040c1d3207710a057d161a18621a1b0410117d09761d2b"
ct = binascii.unhexlify(CT_HEX)

# On sait que le flag commence par JDHACK{
known = b"JDHACK{"

# Récupérer le début de la clé XOR
key_partial = bytes(ct[i] ^ known[i] for i in range(len(known)))
print("Début de la clé XOR :", key_partial)

# Ici on voit que la clé est VIDEO{, donc la vraie clé est:
key = key_partial[:5]  # b"VIDEO"
print("Clé utilisée :", key)

# Déchiffrer tout le flag
flag = bytes(ct[i] ^ key[i % len(key)] for i in range(len(ct)))
print("Flag :", flag.decode())