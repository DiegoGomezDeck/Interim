#include "doctest.h"

#include "HTTPClient.hpp"
#include "HTTPServer.hpp"
#include "Socket.hpp"

#include <chrono>
#include <string>
#include <thread>


namespace {
  HTTPResponse echo(const HTTPRequest& request) {
    return HTTPResponse(200, "text/plain", request.method() + " " + request.target() + " " + request.header("Content-Type") + " " + request.body());
  }
}

TEST_CASE("HTTPServer answers on 127.0.0.1 a request of an HTTPClient with what its handler gives") {
  HTTPServer         server(echo);
  const HTTPResponse response = HTTPClient("127.0.0.1", server.port()).request(HTTPRequest("POST", "/session?x=1", "application/json", "{\"a\":1}"));
  CHECK(response.status() == 200);
  CHECK(response.header("Content-Type") == "text/plain");
  CHECK(response.body() == "POST /session?x=1 application/json {\"a\":1}");
}

TEST_CASE("HTTPRequest gives the path of its target, without the query, its %-escapes decoded") {
  CHECK(HTTPRequest("GET", "/app/runs/a%20b.json?run=x", "", "").path() == "/app/runs/a b.json");
  CHECK(HTTPRequest("GET", "/app/", "", "").path() == "/app/");
}

TEST_CASE("HTTPServer answers the requests that come one after another on a kept-alive connection") {
  HTTPServer  server(echo);
  Socket      socket = Socket::connectTo("127.0.0.1", server.port());
  socket.send("GET /one HTTP/1.1\r\nHost: x\r\n\r\nGET /two HTTP/1.1\r\nHost: x\r\n\r\n");
  HTTPMessage first  = HTTPMessage::readFrom(socket);
  HTTPMessage second = HTTPMessage::readFrom(socket);
  CHECK(first.body() == "GET /one  ");
  CHECK(second.body() == "GET /two  ");
}

TEST_CASE("HTTPMessage reads a body sent in chunks, and one that ends when the connection closes") {
  SUBCASE("chunked") {
    Socket::Pair pair = Socket::pair();
    pair.first.send("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n7\r\n, world\r\n0\r\n\r\n");
    CHECK(HTTPMessage::readFrom(pair.second).body() == "hello, world");
  }
  SUBCASE("closed") {
    Socket::Pair pair = Socket::pair();
    pair.first.send("HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n\r\nall of it");
    pair.first.close();
    const HTTPMessage message = HTTPMessage::readFrom(pair.second);
    CHECK(message.status() == 200);
    CHECK(message.body() == "all of it");
  }
}

TEST_CASE("HTTPClient fails when nothing listens on its port") {
  int port = 0;
  {
    HTTPServer server(echo);
    port = server.port();
  }
  CHECK_THROWS(HTTPClient("127.0.0.1", port).request(HTTPRequest("GET", "/status", "", "")));
}

TEST_CASE("HTTPClient gives up on a server that does not answer in its timeout") {
  HTTPServer server([](const HTTPRequest& request) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return echo(request);
  });
  CHECK_THROWS_WITH(HTTPClient("127.0.0.1", server.port(), 100).request(HTTPRequest("GET", "/status", "", "")), "no answer in 100 ms");
}
