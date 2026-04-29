import socket

# Arabanın IP ve Port bilgileri
UDP_IP = "192.168.4.1"
UDP_PORT = 8888

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

print("Kablosuz Kontrol Aktif! (F: Ileri, S: Dur)")

while True:
    cmd = input("Komut girin: ").upper()
    sock.sendto(cmd.encode(), (UDP_IP, UDP_PORT))
    if cmd == 'Q': break