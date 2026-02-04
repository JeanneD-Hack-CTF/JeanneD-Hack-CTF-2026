import asyncio
import websockets
import json

# Game configuration
WEBSOCKET_URI = "ws://localhost:8000/ws"

async def handle_message(websocket, data):
    """Handle different message types from the server"""
    msg_type = data.get("type")
    
    if msg_type == "sequence":
        # For ocarina1: no encryption, direct sequence handling
        sequence = data["data"]
        round_num = data["round"]
        print(f"Round {round_num}: Received sequence {sequence}")
        
        # Send back the sequence we received (no encryption)
        response = {"sequence": sequence}
        await websocket.send(json.dumps(response))
        print(f"Round {round_num}: Sent response {sequence}")
        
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
    """Main game loop for ocarina1"""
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
    print("Starting Ocarina1 solution...")
    asyncio.run(play_ocarina())