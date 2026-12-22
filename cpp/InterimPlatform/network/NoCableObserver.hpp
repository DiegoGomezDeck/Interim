#ifndef NoCableObserver_hpp
#define NoCableObserver_hpp

#include "network/CableObserver.hpp"

#include <string>


class NoCableObserver : public CableObserver {
public:
  void couldNotSendTo(const std::string& destination) override;

};


#endif
