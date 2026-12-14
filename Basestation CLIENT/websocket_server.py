import asyncio
import websockets

# Fungsi untuk menangani koneksi WebSocket
async def handle_client(websocket, path):
    print(f"Client connected: {websocket.remote_address}")

    try:
        async for message in websocket:
            print(f"Received: {message}")

            # Lakukan tindakan sesuai pesan yang diterima
            if message == "play":
                print("Play command received")
            elif message == "pause":
                print("Pause command received")
            elif message == "next":
                print("Next command received")
            elif message == "prev":
                print("Previous command received")
            else:
                print(f"Unknown command: {message}")

            # Balas pesan (opsional)
            await websocket.send(f"Command {message} executed")
    except websockets.ConnectionClosed:
        print(f"Client disconnected: {websocket.remote_address}")

# Mulai server WebSocket
async def main():
    server = await websockets.serve(handle_client, "192.168.43.173", 8080)  # Gunakan IP laptop
    print("WebSocket server is running on ws://192.168.43.173:8080")
    await server.wait_closed()

# Jalankan loop event
asyncio.run(main())
