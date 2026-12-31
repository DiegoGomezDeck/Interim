#ifndef TurnBell_hpp
#define TurnBell_hpp

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>


class TurnBell {
private:
  static constexpr std::chrono::microseconds LONGEST_YIELD = std::chrono::microseconds(50);

  std::atomic<long long>  _rings;
  std::atomic<int>        _sleepers;
  std::mutex              _mutex;
  std::condition_variable _rung;

  bool yieldUntilRungAfter(long long ring) const;

  void sleepUntilRungAfter(long long ring);

public:
  TurnBell();

  TurnBell(const TurnBell&) = delete;

  TurnBell& operator=(const TurnBell&) = delete;

  long long rings() const;

  void ring();

  void awaitRingAfter(long long ring);

};


#endif
