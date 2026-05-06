import socket

# Arabanın IP ve Port bilgileri
UDP_IP = "192.168.4.1"
UDP_PORT = 8888

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

print("Kablosuz Kontrol Aktif! (F=Ileri, B=Geri, L=Sol, R=Sağ, S=Dur, Q=Çıkış)")

while True:
    cmd = input("Komut girin: ").strip().upper()
    sock.sendto(cmd.encode(), (UDP_IP, UDP_PORT))
    if cmd == 'Q': 
        break
    if cmd in ['F', 'B', 'L', 'R', 'S']:
        sock.sendto(cmd.encode(), (UDP_IP, UDP_PORT))
        print(f"Gönderildi: {cmd}")
    else:
        print("Geçersiz komut")
sock.close()