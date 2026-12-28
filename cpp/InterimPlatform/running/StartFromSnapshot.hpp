#ifndef StartFromSnapshot_hpp
#define StartFromSnapshot_hpp

#include "running/RoomStart.hpp"
#include "snapshots/RoomSnapshot.hpp"


class StartFromSnapshot : public RoomStart {
private:
  const RoomSnapshot _snapshot;

public:
  explicit StartFromSnapshot(const RoomSnapshot& snapshot);

  RunSession sessionOf(const Room& room, int machine, const PROMImages* proms, InterimSessionHost* host) const override;

  bool isFromScratch() const override;

};


#endif
