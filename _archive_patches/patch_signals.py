import re
with open("bardo/camera_gateway.py", "r") as f:
    content = f.read()

import_signal = "import signal\n"
if "import signal" not in content:
    content = content.replace("import atexit\n", "import atexit\n" + import_signal)

signal_handler = """
def signal_handler(signum, frame):
    cleanup_on_exit()
    import sys
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)
"""
if "signal.signal(signal.SIGINT" not in content:
    content = content.replace("atexit.register(cleanup_on_exit)\n", "atexit.register(cleanup_on_exit)\n" + signal_handler)

with open("bardo/camera_gateway.py", "w") as f:
    f.write(content)
print("Patched camera_gateway.py with signal handlers.")
