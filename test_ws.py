import asyncio
import websockets
import json

async def test():
    async with websockets.connect("ws://127.0.0.1:8765") as websocket:
        msg = await websocket.recv()
        data = json.loads(msg)
        f = data.get('friction', [])
        print("Max friction:", max(f) if f else "None")
        print("Sum friction:", sum(f) if f else "None")

asyncio.run(test())
