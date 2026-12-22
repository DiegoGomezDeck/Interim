#ifndef LaneLock_hpp
#define LaneLock_hpp

#include <mutex>


class LaneLock {
private:
  std::mutex _turn;
  std::mutex _lane;

public:
  void lock();

  bool try_lock();

  void unlock();

};


#endif
