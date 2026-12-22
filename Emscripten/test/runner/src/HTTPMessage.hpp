#ifndef HTTPMessage_hpp
#define HTTPMessage_hpp

#include "Socket.hpp"

#include <string>
#include <utility>
#include <vector>


class HTTPMessage {
public:
  using Headers = std::vector<std::pair<std::string, std::string>>;

private:
  std::vector<std::string> _startLine;
  Headers                  _headers;
  std::string              _body;

  static std::vector<std::string> wordsOf(const std::string& line);

  static std::string readChunks(Socket& socket);

  static std::string lowercase(const std::string& text);

public:
  HTTPMessage(const std::vector<std::string>& startLine, const Headers& headers, const std::string& body);

  static HTTPMessage readFrom(Socket& socket);

  const std::string& startWord(size_t index) const;

  int status() const;

  std::string header(const std::string& name) const;

  const Headers& headers() const;

  const std::string& body() const;

  bool keepsAlive() const;

};


#endif
