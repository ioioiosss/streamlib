import socket
import struct
import time

MCAST_GRP   = "239.1.2.3"
MCAST_PORT  = 12345
MCAST_TTL   = 1

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
sock.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_TTL, MCAST_TTL)
# sock.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_LOOP, 1)

print(f"Sending multicast packets to {MCAST_GRP}:{MCAST_PORT} (Ctrl+C to stop)...")

seq = 0
try:
    while True:
        payload = f"hello multicast #{seq}".encode("utf-8")
        sock.sendto(payload, (MCAST_GRP, MCAST_PORT))
        print(f"Sent {len(payload)} bytes: {payload!r}")
        seq += 1
        time.sleep(1.0)
except KeyboardInterrupt:
    print("Stopped.")
finally:
    sock.close()
