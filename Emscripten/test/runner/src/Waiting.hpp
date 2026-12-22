#ifndef Waiting_hpp
#define Waiting_hpp

#include <functional>


class Waiting {
private:
  static const int POLL_MILLIS = 100;

public:
  static bool until(const std::function<bool()>& condition, int timeoutMillis);

};


#endif
