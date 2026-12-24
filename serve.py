#!/usr/bin/env python3
import os
import shutil
import signal
import subprocess
import sys
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

FIRST_PORT = 8000
PORT_ATTEMPTS = 100
SECONDS_BETWEEN_QUIT_CHECKS = 0.5
TAILSCALE_FOLDERS = os.pathsep.join([r"C:\Program Files\Tailscale", "/Applications/Tailscale.app/Contents/MacOS"])

send_headers_end = SimpleHTTPRequestHandler.end_headers
def send_headers_end_without_caching(handler):
    handler.send_header("Cache-Control", "no-cache, no-store, must-revalidate")
    handler.send_header("Cross-Origin-Opener-Policy", "same-origin")
    handler.send_header("Cross-Origin-Embedder-Policy", "require-corp")
    send_headers_end(handler)
SimpleHTTPRequestHandler.end_headers = send_headers_end_without_caching

uses_tailscale = "tailscale" in sys.argv[1:]

ThreadingHTTPServer.allow_reuse_address = os.name != "nt"
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "build"))

server = None
for port in range(FIRST_PORT, FIRST_PORT + PORT_ATTEMPTS):
    if server is None:
        try:
            server = ThreadingHTTPServer(("", port), SimpleHTTPRequestHandler)
        except OSError:
            server = None
if server is None:
    sys.exit(f"no free port from {FIRST_PORT} to {FIRST_PORT + PORT_ATTEMPTS - 1}")

should_quit = False
def request_quit(signal_number, frame):
    global should_quit
    should_quit = True
signal.signal(signal.SIGINT, request_quit)

print(f"serving {os.getcwd()} at http://localhost:{server.server_port}/ (Ctrl-C to quit)", flush=True)

tailscale = None
if uses_tailscale:
    tailscale_program = shutil.which("tailscale") or shutil.which("tailscale", path=TAILSCALE_FOLDERS)
    if tailscale_program is None:
        sys.exit("tailscale is not installed")
    tailscale = subprocess.Popen([tailscale_program, "serve", f"http://localhost:{server.server_port}"])

server.timeout = SECONDS_BETWEEN_QUIT_CHECKS
while not should_quit:
    server.handle_request()
    tailscale_has_stopped = tailscale is not None and tailscale.poll() is not None
    should_quit = should_quit or tailscale_has_stopped
server.server_close()
if tailscale is not None:
    tailscale.terminate()
    tailscale.wait()
print("stopped", flush=True)
