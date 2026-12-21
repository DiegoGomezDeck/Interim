#ifndef LaneLocks_hpp
#define LaneLocks_hpp

#include "room/RoomLock.hpp"

#include <memory>
#include <mutex>
#include <vector>


class LaneLocks : public RoomLock {
private:
  std::vector<std::unique_ptr<std::mutex>> _lanes;

public:
  explicit LaneLocks(int lanes);

  LaneLocks(const LaneLocks&) = delete;

  LaneLocks& operator=(const LaneLocks&) = delete;

  std::mutex* lane(int index) const;

  void lock() override;

  void unlock() override;

};


#endif
