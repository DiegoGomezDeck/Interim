#include "HTTPServer.hpp"

#include <exception>


HTTPServer::HTTPServer(const Handler& handler) :
  _handler(handler),
  _stopped(false),
  _accepting(&HTTPServer::acceptConnections, this)
{
}

HTTPServer::~HTTPServer() {
  stop();
}

int HTTPServer::port() const {
  return _listening.port();
}

void HTTPServer::acceptConnections() {
  Socket connection(-1);
  while (_listening.accept(connection, _stopped)) {
    std::lock_guard<std::mutex> lock(_mutex);
    Socket* const               served = new Socket(std::move(connection));
    _connections.insert(served);
    std::thread(&HTTPServer::serve, this, served).detach();
  }
}

void HTTPServer::serve(Socket* connection) {
  answer(*connection);
  std::lock_guard<std::mutex> lock(_mutex);
  _connections.erase(connection);
  delete connection;
  _connectionEnded.notify_all();
}

void HTTPServer::answer(Socket& connection) {
  try {
    for (;;) {
      const HTTPMessage message = HTTPMessage::readFrom(connection);
      connection.send(_handler(HTTPRequest(message)).text());
      if (!message.keepsAlive()) {
        return;
      }
    }
  }
  catch (const std::exception&) {
  }
}

void HTTPServer::stop() {
  if (_stopped.exchange(true)) {
    return;
  }
  _accepting.join();
  std::unique_lock<std::mutex> lock(_mutex);
  for (Socket* const connection : _connections) {
    connection->shutDown();
  }
  _connectionEnded.wait(lock, [this]() { return _connections.empty(); });
}
