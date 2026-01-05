import threading
import time
import random

# Shared buffer (stores particles)
buffer = []

# Semaphores
space = threading.Semaphore(50)   # 50 pair slots
full = threading.Semaphore(0)     # number of full pairs
lock = threading.Lock()           # mutex for buffer

# Producer function
def producer(pid):
    while True:
        try:
            p1 = f"P{pid}-1"
            p2 = f"P{pid}-2"

            space.acquire()
            lock.acquire()

            buffer.append(p1)
            buffer.append(p2)
            print(f"[Producer {pid}] Produced {p1}, {p2}")

            lock.release()
            full.release()

            time.sleep(0.3)

        except Exception as e:
            print(f"[Producer {pid}] Error:", e)
            break

# Consumer function
def consumer():
    while True:
        try:
            full.acquire()
            lock.acquire()

            p1 = buffer.pop(0)
            p2 = buffer.pop(0)
            print(f"[Consumer] Consumed {p1}, {p2}")

            lock.release()
            space.release()

            time.sleep(0.4)

        except Exception as e:
            print("[Consumer] Error:", e)
            break

# Create threads
producers = []
for i in range(3):  # multiple producers
    t = threading.Thread(target=producer, args=(i,))
    producers.append(t)

c = threading.Thread(target=consumer)

# Start threads
for t in producers:
    t.daemon = True
    t.start()

c.daemon = True
c.start()

# Keep main thread alive
time.sleep(10)
print("Simulation finished.")
