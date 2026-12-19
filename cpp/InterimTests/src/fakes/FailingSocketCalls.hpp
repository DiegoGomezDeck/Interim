#ifndef FailingSocketCalls_hpp
#define FailingSocketCalls_hpp

#include "network/SocketCalls.hpp"

#include <fcntl.h>
#include <string>


class FailingSocketCalls : public SocketCalls {
private:
  const std::string _failing;

  bool fails(const std::string& call) const {
    return call == _failing;
  }

public:
  explicit FailingSocketCalls(const std::string& failing) :
  _failing(failing)
  {
  }

  int setsockopt(int socket, int level, int option, const void* value, socklen_t length) const override {
    return fails("setsockopt") ? -1 : SocketCalls::setsockopt(socket, level, option, value, length);
  }

};


#endif
