#ifndef ListeningSocket_hpp
#define ListeningSocket_hpp

#include "Socket.hpp"

#include <atomic>


class ListeningSocket {
private:
  static const int BACKLOG           = 64;
  static const int POLL_MILLISECONDS = 50;

  Socket _socket;
  int    _port;

public:
  ListeningSocket();

  int port() const;

  bool accept(Socket& connection, const std::atomic<bool>& stopped);

};


#endif
