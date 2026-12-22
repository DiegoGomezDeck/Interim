#ifndef RoomArrangement_hpp
#define RoomArrangement_hpp

#include "room/ScreenPlacement.hpp"
#include "room/TitlePlace.hpp"


class RoomArrangement {
protected:
  virtual ScreenPlacement placedWith(const TitlePlace& titles) const = 0;

public:
  virtual ~RoomArrangement() {
  }

  virtual ScreenPlacement placement() const;

};


#endif
