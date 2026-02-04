from fastapi import FastAPI, WebSocket, WebSocketDisconnect, Request
from fastapi.staticfiles import StaticFiles
from fastapi.templating import Jinja2Templates
from fastapi.responses import JSONResponse
import random
import asyncio
import json

app = FastAPI()

app.mount("/static", StaticFiles(directory="static"), name="static")
templates = Jinja2Templates(directory="templates")

# Game constants
NOTES = ['A', 'B', 'D', 'E', 'F']
FLAG = "JDHACK{0car1n4_m4st3ry_4ch13v3d_99_r0unds!}"

# Configuration constants
COOKIE_MAX_AGE = 3600
MAX_ROUNDS = 99
BASE_TIMEOUT_BUFFER = 10

# === OCARINA1 SPECIFIC: No encryption, basic game mechanics ===

async def send_and_close(websocket: WebSocket, message: dict):
    """Send message and close websocket"""
    try:
        await websocket.send_json(message)
    finally:
        await websocket.close()

@app.get("/")
async def get(request: Request):
    return templates.TemplateResponse("index.html", {"request": request})


@app.post("/set-name")
async def set_name(request: Request):
    try:
        body = await request.json()
        name = body.get('name', 'Jeanne')
    except:
        name = 'Jeanne'
    
    name = str(name).strip() or 'Jeanne'
    
    if '<' in name or '>' in name:
        return JSONResponse({"status": "error", "message": "Invalid characters"}, status_code=400)

    resp = JSONResponse({"status": "ok", "name": name})
    resp.set_cookie(key='player_name', value=name, max_age=COOKIE_MAX_AGE, path='/')
    return resp

@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await websocket.accept()
    
    current_round = 1  # Local variable for this connection's round count
    
    try:
        while True:
            # Generate and send sequence
            sequence = [random.choice(NOTES) for _ in range(current_round)]
            await websocket.send_json({
                "type": "sequence", 
                "data": sequence,
                "round": current_round
            })
            
            # Wait for player response
            try:
                timeout_seconds = len(sequence) + BASE_TIMEOUT_BUFFER
                player_data = await asyncio.wait_for(websocket.receive_json(), timeout=timeout_seconds)
                
                # Validate response (no encryption for ocarina1)
                is_correct = False
                if isinstance(player_data, dict):
                    received_sequence = player_data.get("sequence")
                    is_correct = received_sequence == sequence
                
                if is_correct:
                    current_round += 1
                    if current_round > MAX_ROUNDS:
                        return await send_and_close(websocket, {
                            "type": "flag",
                            "data": {"flag": FLAG, "message": f"Completed {MAX_ROUNDS} rounds!"}
                        })
                    else:
                        await websocket.send_json({
                            "type": "result",
                            "data": {"correct": True, "nextRound": current_round}
                        })
                else:
                    return await send_and_close(websocket, {
                        "type": "gameover",
                        "data": {"message": "Wrong sequence! Game Over.", "round": current_round - 1}
                    })
                    
            except asyncio.TimeoutError:
                return await send_and_close(websocket, {
                    "type": "timeout",
                    "data": {"message": "Time's up! Game Over.", "round": current_round}
                })
            except Exception:
                break
                
    except WebSocketDisconnect:
        pass

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)