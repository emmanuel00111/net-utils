import socket

HOST = "127.0.0.1"
PORT = 9000

with socket.create_connection((HOST, PORT)) as s:
    print("Connected! Type messages. Ctrl+C to quit.")
    while True:
        msg = input("> ")
        s.sendall((msg + "\n").encode())
        data = s.recv(1024)
        print("Echo:", data.decode(errors="replace"), end="")
