import asyncio
import websockets
import json
import urllib.request
import urllib.parse

# Game configuration
WEBSOCKET_URI = "ws://localhost:8000/ws"
BASE_URL = "http://localhost:8000"

def encrypt_via_endpoint(sequence_str, base_url):
    try:
        data = json.dumps({"name": sequence_str}).encode('utf-8')
        req = urllib.request.Request(
            f"{base_url}/set-name",
            data=data,
            headers={'Content-Type': 'application/json'}
        )
        
        with urllib.request.urlopen(req) as response:
            if response.status == 200:
                response_data = json.loads(response.read().decode('utf-8'))
                return response_data["encrypted"]
            else:
                print(f"Error: HTTP {response.status}")
                return None
    except Exception as e:
        print(f"Error calling /set-name endpoint: {e}")
        return None

async def handle_message(websocket, data):
    """Handle different message types from the server"""
    msg_type = data.get("type")
    
    if msg_type == "sequence":
        # For ocarina3: use /set-name endpoint for encryption
        seq_data = data["seq"]
        round_num = data["round"]
        sequence = seq_data.split(',')
        print(f"Round {round_num}: Received sequence {sequence}")
        
        # Use /set-name endpoint to encrypt the sequence
        sequence_str = ','.join(sequence)
        encrypted_sequence = encrypt_via_endpoint(sequence_str, BASE_URL)
        
        if encrypted_sequence:
            print(f"Round {round_num}: Encrypted sequence via /set-name")
            response = {"sequence": encrypted_sequence}
            await websocket.send(json.dumps(response))
            print(f"Round {round_num}: Sent encrypted response")
            return True
        else:
            print("Failed to encrypt sequence")
            return False
        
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
    """Main game loop for ocarina3"""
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
    print("Starting Ocarina3 solution...")
    asyncio.run(play_ocarina())