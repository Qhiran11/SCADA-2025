import socket
import serial
import time

HOST = "192.168.43.159"  # Replace with the IP address of your server (C# app)
PORT = 28097  # Port used by your C# server

def socket_client():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((HOST, PORT))
        while True:
            try:
                # Create a socket connection to the server                                    

                    # Receive the response from the server  
                response = s.recv(1024).decode()
                print("Server:", response)
            except Exception as e:
                print(f"Error during connection: {e}")
                break

if __name__ == "__main__":
    socket_client()





