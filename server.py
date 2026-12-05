import os
import subprocess
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import urlparse, parse_qs

PORT = 8080
HERE = os.path.dirname(os.path.abspath(__file__))
PROGRAM = os.path.join(HERE, "arbitrage")

# Formdaki değerlerin adları, programa gidecekleri sırayla
NAMES = ["amount", "bist", "nyse", "db1", "usdtry", "eurtry",
         "bist_fee", "nyse_fee", "db1_fee"]


class Handler(BaseHTTPRequestHandler):
    def reply(self, code, text, content_type="text/plain; charset=utf-8"):
        self.send_response(code)
        self.send_header("Content-Type", content_type)
        self.end_headers()
        self.wfile.write(text.encode("utf-8"))

    def do_GET(self):
        url = urlparse(self.path)

        if url.path == "/":
            with open(os.path.join(HERE, "index.html"), encoding="utf-8") as f:
                self.reply(200, f.read(), "text/html; charset=utf-8")

        elif url.path == "/calculate":
            values = parse_qs(url.query)
            args = []
            for name in NAMES:
                if name not in values:
                    self.reply(400, f"Error: missing value '{name}'")
                    return
                args.append(values[name][0])

            result = subprocess.run([PROGRAM] + args, capture_output=True, text=True)

            if result.returncode == 0:
                self.reply(200, result.stdout)
            else:
                self.reply(400, result.stdout)

        else:
            self.reply(404, "Not found")


print(f"Server running on http://localhost:{PORT}")
HTTPServer(("0.0.0.0", PORT), Handler).serve_forever()