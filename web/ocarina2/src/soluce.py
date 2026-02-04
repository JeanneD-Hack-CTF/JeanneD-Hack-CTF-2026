import asyncio
import websockets
import json
from crypto import encrypt, decrypt

# Game configuration
WEBSOCKET_URI = "ws://localhost:8000/ws"

async def handle_message(websocket, data):
    """Handle different message types from the server"""
    msg_type = data.get("type")
    
    if msg_type == "sequence":
        # For ocarina2: decrypt sequence, encrypt response
        encrypted_seq = data["seq"]
        round_num = data["round"]
        
        # Decrypt the sequence
        decrypted_seq = decrypt(encrypted_seq)
        sequence = decrypted_seq.split(',')
        print(f"Round {round_num}: Received sequence {sequence}")
        
        # Encrypt and send back the sequence
        sequence_str = ','.join(sequence)
        encrypted_response = encrypt(sequence_str)
        response = {"sequence": encrypted_response}
        await websocket.send(json.dumps(response))
        print(f"Round {round_num}: Sent encrypted response")
        
    elif msg_type == "result":
        result = data["data"]
        if result.get("correct"):
            print(f"Round completed successfully!")
        else:
            print("Incorrect sequence!")
            return False
            
    elif msg_type == "flag":
        print("\n🎉 Congratulations! 🎉")
        print(f"Flag received: {data['data']['flag']}")
        print(f"Message: {data['data']['message']}")
        return False
        
    elif msg_type in ["timeout", "gameover"]:
        print(f"Game Over: {msg_type}")
        print(f"Message: {data.get('data', {}).get('message', 'Unknown error')}")
        return False
        
    return True

async def play_ocarina():
    """Main game loop for ocarina2"""
    try:
        async with websockets.connect(WEBSOCKET_URI) as websocket:
            print("Connected to game server!")
            
            while True:
                try:
                    message = await websocket.recv()
                    data = json.loads(message)
                    
                    if not await handle_message(websocket, data):
                        break
                        
                except websockets.exceptions.ConnectionClosed:
                    print("Connection closed")
                    break
                except Exception as e:
                    print(f"Error: {e}")
                    break
                    
    except Exception as e:
        print(f"Failed to connect: {e}")

if __name__ == "__main__":
    print("Starting Ocarina2 solution...")
    asyncio.run(play_ocarina())
