import sys
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer


class RevalidatedPageHandler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cache-Control", "no-cache")
        super().end_headers()


def serve(port, page):
    with ThreadingHTTPServer(("127.0.0.1", port), partial(RevalidatedPageHandler, directory=page)) as server:
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


serve(int(sys.argv[1]), sys.argv[2])
