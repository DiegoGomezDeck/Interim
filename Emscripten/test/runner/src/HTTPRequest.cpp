#include "HTTPRequest.hpp"

#include <cctype>


HTTPRequest::HTTPRequest(const std::string& method, const std::string& target, const std::string& contentType, const std::string& body) :
  _method(method),
  _target(target),
  _body(body)
{
  if (!contentType.empty()) {
    _headers.emplace_back("Content-Type", contentType);
  }
}

HTTPRequest::HTTPRequest(const HTTPMessage& message) :
  _method(message.startWord(0)),
  _target(message.startWord(1)),
  _headers(message.headers()),
  _body(message.body())
{
}

const std::string& HTTPRequest::method() const {
  return _method;
}

const std::string& HTTPRequest::target() const {
  return _target;
}

std::string HTTPRequest::path() const {
  const std::string escaped = _target.substr(0, _target.find('?'));
  std::string       path;
  for (size_t at = 0; at < escaped.size(); at++) {
    if (escaped[at] == '%' && at + 2 < escaped.size() && hexadecimalValueOf(escaped[at + 1]) >= 0 && hexadecimalValueOf(escaped[at + 2]) >= 0) {
      path += static_cast<char>(hexadecimalValueOf(escaped[at + 1]) * 16 + hexadecimalValueOf(escaped[at + 2]));
      at   += 2;
    }
    else {
      path += escaped[at];
    }
  }
  return path;
}

int HTTPRequest::hexadecimalValueOf(char digit) {
  if (std::isdigit(static_cast<unsigned char>(digit))) {
    return digit - '0';
  }
  if (digit >= 'a' && digit <= 'f') {
    return digit - 'a' + 10;
  }
  if (digit >= 'A' && digit <= 'F') {
    return digit - 'A' + 10;
  }
  return -1;
}

std::string HTTPRequest::header(const std::string& name) const {
  return HTTPMessage({}, _headers, "").header(name);
}

const std::string& HTTPRequest::body() const {
  return _body;
}

std::string HTTPRequest::text(const std::string& host, int port) const {
  std::string text = _method + " " + _target + " HTTP/1.1\r\nHost: " + host + ":" + std::to_string(port) + "\r\nConnection: close\r\n";
  for (const auto& header : _headers) {
    text += header.first + ": " + header.second + "\r\n";
  }
  return text + "Content-Length: " + std::to_string(_body.size()) + "\r\n\r\n" + _body;
}
