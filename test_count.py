import subprocess
p = subprocess.Popen(["./build/f0"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
data = p.stdout.read(1024)
print(f"Data length: {len(data)}")
print(data.hex())
p.terminate()
