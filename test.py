#!/usr/bin/env python3

import queue
import signal
import subprocess
import sys
import threading
import time
from tkinter import E

if len(sys.argv) < 2:
    print("Usage: python test.py <test_file>")
    sys.exit(1)

PROGRAM = [sys.argv[1]]
INPUTS = ["5", "3", "7", "9", "6", "4", "2", None]
WAIT_TIME = 0.01
TIMEOUT = 0.01

def main():
    print(f"START TEST:{' '.join(PROGRAM)}")

    process = subprocess.Popen(
        PROGRAM,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1,
    )



    try:
        for i, inp in enumerate(INPUTS):
            time.sleep(WAIT_TIME)

            if inp is None:
                print(f"\n[SEND] Ctrl+C")
                process.send_signal(signal.CTRL_BREAK_EVENT)
                time.sleep(0.5)
                break
            else:
                print(f"[SEND] {inp}")
                if not process.stdout or not process.stdin:
                    print("Error: process has no stdin or stdout")
                    sys.exit(1)
                process.stdin.write(inp + "\n")
                process.stdin.flush()

                q = queue.Queue()

                def reader():
                    try:
                        if not process.stdout:
                            q.put("")
                            return
                        line = process.stdout.readline()
                        q.put(line)
                    except:
                        q.put("")

                t = threading.Thread(target=reader)
                t.daemon = True
                t.start()
                t.join(TIMEOUT)

                if not t.is_alive():
                    output = q.get_nowait()
                    if output:
                        print(f"[OUTPUT] {output.rstrip()}")

    except KeyboardInterrupt:
        print("\nInterrupted")
    finally:
        process.terminate()
        try:
            process.wait(timeout=2)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()

    print("FINISH")

if __name__ == "__main__":
    main()
