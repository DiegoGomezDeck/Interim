#ifndef HTTPServer_hpp
#define HTTPServer_hpp

#include "HTTPRequest.hpp"
#include "HTTPResponse.hpp"
#include "ListeningSocket.hpp"

#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <set>
#include <thread>


class HTTPServer {
public:
  using Handler = std::function<HTTPResponse(const HTTPRequest& request)>;

private:
  const Handler           _handler;
  ListeningSocket         _listening;
  std::atomic<bool>       _stopped;
  std::mutex              _mutex;
  std::condition_variable _connectionEnded;
  std::set<Socket*>       _connections;
  std::thread             _accepting;

  void acceptConnections();

  void serve(Socket* connection);

  void answer(Socket& connection);

public:
  explicit HTTPServer(const Handler& handler);

  HTTPServer(const HTTPServer&) = delete;

  HTTPServer& operator=(const HTTPServer&) = delete;

  ~HTTPServer();

  int port() const;

  void stop();

};


#endif
