var ISOLATED = ["document", "iframe", "worker"];

function isolated(response) {
  if (response.type === "opaqueredirect") {
    return response;
  }
  var headers = new Headers(response.headers);
  headers.set("Cross-Origin-Opener-Policy", "same-origin");
  headers.set("Cross-Origin-Embedder-Policy", "require-corp");
  return new Response(response.body, { status: response.status, statusText: response.statusText, headers: headers });
}

self.addEventListener("install", function() { self.skipWaiting(); });

self.addEventListener("fetch", function(event) {
  if (ISOLATED.includes(event.request.destination)) {
    event.respondWith(fetch(event.request).then(isolated));
  }
});
