#ifndef RoomStart_hpp
#define RoomStart_hpp

#include "Room.hpp"
#include "cpu/PROMImages.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSessionHost.hpp"


class RoomStart {
public:
  virtual ~RoomStart() = default;

  virtual RunSession sessionOf(const Room& room, int machine, const PROMImages* proms, InterimSessionHost* host) const = 0;

  virtual bool isFromScratch() const = 0;

};


#endif
