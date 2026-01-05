import threading

# Semaphores (initial values)
a = threading.Semaphore(1)  # allows H, E
b = threading.Semaphore(0)  # controls L
c = threading.Semaphore(0)  # allows O

# Process 1: prints H then E
def process1():
    a.acquire()
    print("H")
    print("E")
    b.release()   # allow first L
    b.release()   # allow second L

# Process 2: prints L twice
def process2():
    b.acquire()
    print("L")
    c.release()   # allow O

# Process 3: prints O
def process3():
    c.acquire()
    c.acquire()
    print("O")

# Create threads
t1 = threading.Thread(target=process1)
t2 = threading.Thread(target=process2)
t3 = threading.Thread(target=process2)
t4 = threading.Thread(target=process3)

# Start threads
t1.start()
t2.start()
t3.start()
t4.start()

# Wait for all threads to finish
t1.join()
t2.join()
t3.join()
t4.join()