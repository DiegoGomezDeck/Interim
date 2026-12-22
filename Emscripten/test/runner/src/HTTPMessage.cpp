#include "HTTPMessage.hpp"

#include <cctype>
#include <cstdlib>
#include <stdexcept>


HTTPMessage::HTTPMessage(const std::vector<std::string>& startLine, const Headers& headers, const std::string& body) :
  _startLine(startLine),
  _headers(headers),
  _body(body)
{
}

HTTPMessage HTTPMessage::readFrom(Socket& socket) {
  std::string line;
  if (!socket.readLine(line)) {
    throw std::runtime_error("the connection closed");
  }
  const std::vector<std::string> startLine = wordsOf(line);
  Headers                        headers;
  while (socket.readLine(line) && !line.empty()) {
    const size_t colon = line.find(':');
    const size_t value = line.find_first_not_of(' ', colon + 1);
    headers.emplace_back(line.substr(0, colon), value == std::string::npos ? "" : line.substr(value));
  }
  HTTPMessage message(startLine, headers, "");
  if (lowercase(message.header("Transfer-Encoding")) == "chunked") {
    message._body = readChunks(socket);
  }
  else if (!message.header("Content-Length").empty()) {
    message._body = socket.readBytes(std::strtoul(message.header("Content-Length").c_str(), nullptr, 10));
  }
  else if (startLine.size() > 1 && startLine[0].compare(0, 5, "HTTP/") == 0) {
    message._body = socket.readToTheEnd();
  }
  return message;
}

std::string HTTPMessage::readChunks(Socket& socket) {
  std::string body;
  std::string line;
  while (socket.readLine(line)) {
    const size_t size = std::strtoul(line.c_str(), nullptr, 16);
    if (size == 0) {
      socket.readLine(line);
      break;
    }
    body += socket.readBytes(size);
    socket.readLine(line);
  }
  return body;
}

std::vector<std::string> HTTPMessage::wordsOf(const std::string& line) {
  std::vector<std::string> words;
  size_t                   start = 0;
  while (words.size() < 2) {
    const size_t space = line.find(' ', start);
    if (space == std::string::npos) {
      break;
    }
    words.push_back(line.substr(start, space - start));
    start = space + 1;
  }
  words.push_back(line.substr(start));
  return words;
}

std::string HTTPMessage::lowercase(const std::string& text) {
  std::string lower;
  for (const char character : text) {
    lower += static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
  }
  return lower;
}

const std::string& HTTPMessage::startWord(size_t index) const {
  static const std::string NOTHING;
  return index < _startLine.size() ? _startLine[index] : NOTHING;
}

int HTTPMessage::status() const {
  return std::atoi(startWord(1).c_str());
}

std::string HTTPMessage::header(const std::string& name) const {
  for (const auto& header : _headers) {
    if (lowercase(header.first) == lowercase(name)) {
      return header.second;
    }
  }
  return "";
}

const HTTPMessage::Headers& HTTPMessage::headers() const {
  return _headers;
}

const std::string& HTTPMessage::body() const {
  return _body;
}

bool HTTPMessage::keepsAlive() const {
  return lowercase(header("Connection")) != "close" && startWord(2) != "HTTP/1.0";
}
