#include "HTTPResponse.hpp"


HTTPResponse::HTTPResponse(int status, const std::string& contentType, const std::string& body) :
  _status(status),
  _body(body)
{
  if (!contentType.empty()) {
    _headers.emplace_back("Content-Type", contentType);
  }
}

HTTPResponse::HTTPResponse(const HTTPMessage& message) :
  _status(message.status()),
  _headers(message.headers()),
  _body(message.body())
{
}

int HTTPResponse::status() const {
  return _status;
}

std::string HTTPResponse::header(const std::string& name) const {
  return HTTPMessage({}, _headers, "").header(name);
}

const std::string& HTTPResponse::body() const {
  return _body;
}

std::string HTTPResponse::text() const {
  std::string text = "HTTP/1.1 " + std::to_string(_status) + " " + (_status < 400 ? "OK" : "Not Found") + "\r\n";
  for (const auto& header : _headers) {
    text += header.first + ": " + header.second + "\r\n";
  }
  return text + "Content-Length: " + std::to_string(_body.size()) + "\r\n\r\n" + _body;
}
