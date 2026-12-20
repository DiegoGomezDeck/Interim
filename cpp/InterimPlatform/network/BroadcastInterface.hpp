#ifndef BroadcastInterface_hpp
#define BroadcastInterface_hpp

#include <ifaddrs.h>
#include <string>


class BroadcastInterface {
private:
  const std::string _name;
  const std::string _address;
  const std::string _broadcast;

  BroadcastInterface(const std::string& name, const std::string& address, const std::string& broadcast);

  static bool isIPv4Broadcast(const ifaddrs* interface);

  static std::string textOf(const sockaddr* address);

public:
  static BroadcastInterface chosen(const ifaddrs* interfaces, const std::string& name);

  static BroadcastInterface onThisMachine(const std::string& name);

  const std::string& name() const;

  const std::string& address() const;

  const std::string& broadcast() const;

};


#endif
