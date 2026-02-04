#!/usr/bin/env python3

from Crypto.Util.number import inverse, bytes_to_long, long_to_bytes

ciphertext = 2142067835947378805635865892031195895336375309151350031041

N = 3434174781555557435778661741042500350456275506328603060487
e = 78676413582343569846949828607

# From online factorisation tool
p = 46875535636223175101301594203
q = 73261558186906160606731596229

# Check factorisation is correct
assert p * q == N

# Compute phi and d
phi = (p - 1) * (q - 1)
d = inverse(e, phi)

plaintext = pow(ciphertext, d, N)

# Here is the flag
print(long_to_bytes(plaintext).decode())
