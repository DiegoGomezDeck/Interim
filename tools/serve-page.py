import gzip
import os
import shutil
import sys
from functools import partial
from http import HTTPStatus
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from io import BytesIO

COMPRESSED              = ".gz"
COMPRESSED_TRIDENT_PACK = (".dsk80" + COMPRESSED, ".dsk300" + COMPRESSED)
FASTEST                 = 1


def compressed(file):
    result = BytesIO()
    with gzip.GzipFile(fileobj=result, mode="wb", compresslevel=FASTEST) as zipped:
        shutil.copyfileobj(file, zipped)
    return result.getvalue()


class PageHandler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cache-Control", "no-cache")
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        super().end_headers()

    def send_head(self):
        path = self.translate_path(self.path)
        if path.endswith(COMPRESSED_TRIDENT_PACK):
            return self.send_head_of_compressed(path[:-len(COMPRESSED)])
        return super().send_head()

    def send_head_of_compressed(self, path):
        try:
            with open(path, "rb") as pack:
                modified = self.date_time_string(os.fstat(pack.fileno()).st_mtime)
                if self.headers.get("If-Modified-Since") == modified:
                    self.send_response(HTTPStatus.NOT_MODIFIED)
                    self.end_headers()
                    return None
                body = compressed(pack)
        except OSError:
            self.send_error(HTTPStatus.NOT_FOUND)
            return None
        self.send_response(HTTPStatus.OK)
        self.send_header("Content-Type", "application/gzip")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Last-Modified", modified)
        self.end_headers()
        return BytesIO(body)


def serve(port, page):
    with ThreadingHTTPServer(("127.0.0.1", port), partial(PageHandler, directory=page)) as server:
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


serve(int(sys.argv[1]), sys.argv[2])
