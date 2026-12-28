#!/usr/bin/env python3
"""Mock device API for testing the web UI resilience features.

Serves the same JSON contract as the ESP32 curling timer, with configurable
latency, failures, and disconnects via query parameters or environment vars.

Usage:
    python mock_device.py [--port 8080] [--delay 0] [--fail 0] [--disconnect 0]

Query params (per request):
    ?delay=MS       - delay response by MS milliseconds
    ?fail=CODE      - return HTTP error CODE (e.g. 500, 401, 409)
    ?disconnect=1   - drop the connection (simulate network failure)

Env vars:
    MOCK_DELAY      - default delay in ms
    MOCK_FAIL       - default fail code
    MOCK_DISCONNECT - default disconnect (0/1)

Examples:
    python mock_device.py
    python mock_device.py --port 8080 --delay 2000
    curl http://localhost:8080/api/status?delay=3000
    curl http://localhost:8080/api/status?fail=500
    curl http://localhost:8080/api/status?disconnect=1
"""
import argparse
import json
import os
import random
import time
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs

DEFAULT_PORT = 8080
DEFAULT_DELAY = int(os.environ.get("MOCK_DELAY", "0"))
DEFAULT_FAIL = int(os.environ.get("MOCK_FAIL", "0"))
DEFAULT_DISCONNECT = int(os.environ.get("MOCK_DISCONNECT", "0"))

STATE = {
    "status": {
        "current": {
            "name": "Test Game",
            "seconds_until_buzzer": 3600,
            "seconds_since_start": 120,
            "end_count": 8,
            "show_progress": True,
        },
        "now": "2026-12-28 12:00:00",
        "background_color": "#000000",
    },
    "settings": {
        "version": "mock-0000000000000001",
        "schedule": {"Monday": []},
        "exceptions": [],
        "inner_comments": "",
    },
    "authed": False,
    "password": "hurryharder",
}


def maybe_delay(qs):
    delay = int(qs.get("delay", [DEFAULT_DELAY])[0])
    if delay > 0:
        time.sleep(delay / 1000.0)


def maybe_fail(qs):
    code = int(qs.get("fail", [DEFAULT_FAIL])[0])
    if code > 0:
        return code
    return None


def maybe_disconnect(qs):
    disc = int(qs.get("disconnect", [DEFAULT_DISCONNECT])[0])
    if disc:
        return True
    return False


class MockHandler(BaseHTTPRequestHandler):
    def _handle(self, method):
        parsed = urlparse(self.path)
        qs = parse_qs(parsed.query)
        path = parsed.path

        # Simulate disconnect
        if maybe_disconnect(qs):
            self.close_connection = True
            return

        # Simulate delay
        maybe_delay(qs)

        # Simulate failure
        fail_code = maybe_fail(qs)
        if fail_code:
            self.send_response(fail_code)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps({"error": f"mock failure {fail_code}"}).encode())
            return

        # Route
        if path == "/api/login":
            body = self._read_body()
            data = json.loads(body) if body else {}
            if data.get("password") == STATE["password"]:
                STATE["authed"] = True
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Set-Cookie", "pitimer_session=mock-session; Path=/; HttpOnly")
                self.end_headers()
                self.wfile.write(json.dumps({"ok": True}).encode())
            else:
                self.send_response(401)
                self.send_header("Content-Type", "application/json")
                self.end_headers()
                self.wfile.write(json.dumps({"error": "invalid password"}).encode())
            return

        if path == "/api/setup_status":
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps({"setup_mode": False}).encode())
            return

        if path == "/api/status":
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps(STATE["status"]).encode())
            return

        if path == "/api/settings":
            if method == "GET":
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("ETag", f'"{STATE["settings"]["version"]}"')
                self.end_headers()
                self.wfile.write(json.dumps(STATE["settings"]).encode())
                return
            if method == "POST":
                body = self._read_body()
                data = json.loads(body) if body else {}
                # Version check
                if data.get("version") != STATE["settings"]["version"]:
                    self.send_response(409)
                    self.send_header("Content-Type", "application/json")
                    self.end_headers()
                    self.wfile.write(json.dumps({"error": "settings file changed since you loaded it"}).encode())
                    return
                # Accept update
                STATE["settings"]["schedule"] = data.get("schedule", STATE["settings"]["schedule"])
                STATE["settings"]["exceptions"] = data.get("exceptions", STATE["settings"]["exceptions"])
                import hashlib
                new_ver = hashlib.sha256(json.dumps(STATE["settings"]).encode()).hexdigest()[:16]
                STATE["settings"]["version"] = new_ver
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("ETag", f'"{new_ver}"')
                self.end_headers()
                self.wfile.write(json.dumps({"ok": True, "version": new_ver}).encode())
                return

        if path == "/api/raw":
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps({"version": STATE["settings"]["version"], "text": "# mock yaml"}).encode())
            return

        if path == "/":
            self.send_response(200)
            self.send_header("Content-Type", "text/html")
            self.end_headers()
            self.wfile.write(b"<html><body>Mock device - open web UI from firmware</body></html>")
            return

        self.send_response(404)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps({"error": "not found"}).encode())

    def _read_body(self):
        length = int(self.headers.get("Content-Length", 0))
        if length:
            return self.rfile.read(length).decode()
        return ""

    def do_GET(self):
        self._handle("GET")

    def do_POST(self):
        self._handle("POST")

    def log_message(self, fmt, *args):
        print(f"[mock] {self.address_string()} - {fmt % args}")


def main():
    global DEFAULT_DELAY, DEFAULT_FAIL, DEFAULT_DISCONNECT
    parser = argparse.ArgumentParser(description="Mock curling timer device API")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT)
    parser.add_argument("--delay", type=int, default=DEFAULT_DELAY)
    parser.add_argument("--fail", type=int, default=DEFAULT_FAIL)
    parser.add_argument("--disconnect", type=int, default=DEFAULT_DISCONNECT)
    args = parser.parse_args()

    # Apply CLI defaults to module globals
    DEFAULT_DELAY = args.delay
    DEFAULT_FAIL = args.fail
    DEFAULT_DISCONNECT = args.disconnect

    server = HTTPServer(("0.0.0.0", args.port), MockHandler)
    print(f"Mock device running on http://localhost:{args.port}")
    print(f"  Default delay: {DEFAULT_DELAY}ms, fail: {DEFAULT_FAIL}, disconnect: {DEFAULT_DISCONNECT}")
    print(f"  Password: {STATE['password']}")
    print(f"  Try: curl http://localhost:{args.port}/api/status")
    print(f"  Slow: curl 'http://localhost:{args.port}/api/status?delay=3000'")
    print(f"  Fail: curl 'http://localhost:{args.port}/api/status?fail=500'")
    print(f"  Drop: curl 'http://localhost:{args.port}/api/status?disconnect=1'")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down.")
        server.shutdown()


if __name__ == "__main__":
    main()
