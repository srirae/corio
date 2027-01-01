import asyncio
import json
import socket
import struct
import websockets

UDP_IP = "0.0.0.0"
UDP_PORT = 5001
WS_PORT = 8765
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))
sock.setblocking(False)

async def handler(websocket):
    print("Three.js viewer connected!")
    loop = asyncio.get_running_loop()
    try:
        while True:
            try:
                data = await loop.sock_recv(sock, 12)
                if len(data) == 12:
                    x, y, z = struct.unpack("<fff", data)
                    msg = json.dumps({
                        "x": round(x, 2),
                        "y": round(y, 2),
                        "z": round(z, 2),
                        "state": "TRK"
                    })
                    await websocket.send(msg)
            except websockets.ConnectionClosed:
                print("Three.js viewer disconnected.")
                break
            except Exception:
                await asyncio.sleep(0.01)
    except websockets.ConnectionClosed:
        print("Three.js viewer disconnected.")

async def main():
    async with websockets.serve(handler, "localhost", WS_PORT):
        print(f"Bridge running: UDP :{UDP_PORT} -> WS ws://localhost:{WS_PORT}")
        await asyncio.Future()

if __name__ == "__main__":
    asyncio.run(main())
