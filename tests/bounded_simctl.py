"""Bound simulator operations and print diagnostics instead of hanging CI."""
import os
import signal
import subprocess
import sys

seconds = int(sys.argv[1])
command = ["xcrun", "simctl", *sys.argv[2:]]
print(f"simctl timeout={seconds}s command={command!r}", file=sys.stderr, flush=True)
process = subprocess.Popen(command, start_new_session=True)
try:
    sys.exit(process.wait(timeout=seconds))
except subprocess.TimeoutExpired:
    print(f"FAIL simulator operation timed out after {seconds}s: {command!r}", flush=True)
    os.killpg(process.pid, signal.SIGTERM)
    try:
        process.wait(timeout=5)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        process.wait()
    for diagnostic in (["xcrun", "simctl", "list", "devices"], ["pgrep", "-fl", "Simulator|simctl"]):
        try:
            subprocess.run(diagnostic, timeout=15, check=False)
        except subprocess.TimeoutExpired:
            print(f"Diagnostic timed out: {diagnostic!r}", flush=True)
    sys.exit(124)
