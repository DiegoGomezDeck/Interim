#ifndef RouteGate_hpp
#define RouteGate_hpp

#include <condition_variable>
#include <mutex>


class RouteGate {
private:
  mutable std::mutex              _mutex;
  mutable std::condition_variable _changed;
  bool                            _released;
  bool                            _closed;

public:
  RouteGate();

  void release();

  void close();

  void waitUntilReleased() const;

  void waitUntilClosed() const;

};


#endif
