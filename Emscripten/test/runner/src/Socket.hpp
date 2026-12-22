#ifndef Socket_hpp
#define Socket_hpp

#include <string>
#include <utility>


class Socket {
  friend class ListeningSocket;

private:
  static const int NOT_OPEN    = -1;
  static const int NEVER       = 0;
  static const int CHUNK_BYTES = 65536;

  int         _descriptor;
  int         _timeoutMillis;
  std::string _received;
  size_t      _read;

  bool receiveMore();

public:
  using Pair = std::pair<Socket, Socket>;

  explicit Socket(int descriptor);

  Socket(Socket&& other) noexcept;

  Socket& operator=(Socket&& other) noexcept;

  Socket(const Socket&) = delete;

  Socket& operator=(const Socket&) = delete;

  ~Socket();

  static Socket connectTo(const std::string& host, int port);

  static Pair pair();

  void giveUpAfter(int millis);

  void send(const std::string& bytes);

  bool readLine(std::string& line);

  std::string readBytes(size_t count);

  std::string readToTheEnd();

  void shutDown();

  void close();

};


#endif
