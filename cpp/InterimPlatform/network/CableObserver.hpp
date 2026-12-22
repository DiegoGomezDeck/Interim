#ifndef CableObserver_hpp
#define CableObserver_hpp

#include <string>


class CableObserver {
public:
  virtual ~CableObserver() {
  }

  virtual void couldNotSendTo(const std::string& destination) = 0;

};


#endif
