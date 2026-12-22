#include "HTTPClient.hpp"

#include "Socket.hpp"


HTTPClient::HTTPClient(const std::string& host, int port) :
  _host(host),
  _port(port)
{
}

HTTPResponse HTTPClient::request(const HTTPRequest& request) const {
  Socket socket = Socket::connectTo(_host, _port);
  socket.send(request.text(_host, _port));
  return HTTPResponse(HTTPMessage::readFrom(socket));
}
