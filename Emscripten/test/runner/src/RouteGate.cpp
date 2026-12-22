#include "RouteGate.hpp"


RouteGate::RouteGate() :
  _released(false),
  _closed(false)
{
}

void RouteGate::release() {
  std::lock_guard<std::mutex> lock(_mutex);
  _released = true;
  _changed.notify_all();
}

void RouteGate::close() {
  std::lock_guard<std::mutex> lock(_mutex);
  _released = true;
  _closed   = true;
  _changed.notify_all();
}

void RouteGate::waitUntilReleased() const {
  std::unique_lock<std::mutex> lock(_mutex);
  _changed.wait(lock, [this]() { return _released; });
}

void RouteGate::waitUntilClosed() const {
  std::unique_lock<std::mutex> lock(_mutex);
  _changed.wait(lock, [this]() { return _closed; });
}
