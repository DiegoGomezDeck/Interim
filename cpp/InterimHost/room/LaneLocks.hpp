#ifndef LaneLocks_hpp
#define LaneLocks_hpp

#include "room/LaneLock.hpp"
#include "room/RoomLock.hpp"

#include <memory>
#include <vector>


class LaneLocks : public RoomLock {
private:
  std::vector<std::unique_ptr<LaneLock>> _lanes;

public:
  explicit LaneLocks(int lanes);

  LaneLocks(const LaneLocks&) = delete;

  LaneLocks& operator=(const LaneLocks&) = delete;

  LaneLock* lane(int index) const;

  void lock() override;

  void unlock() override;

};


#endif
