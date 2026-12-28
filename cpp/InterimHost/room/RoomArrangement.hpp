#ifndef RoomArrangement_hpp
#define RoomArrangement_hpp

#include "room/ScreenPlacement.hpp"
#include "room/TitleBars.hpp"
#include "room/TitlePlace.hpp"


class RoomArrangement {
private:
  const TitleBars _titleBars;

protected:
  explicit RoomArrangement(const TitleBars& titleBars);

  virtual ScreenPlacement placedWith(const TitlePlace& titles) const = 0;

  virtual bool isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const;

public:
  virtual ~RoomArrangement() {
  }

  virtual ScreenPlacement placement() const;

};


#endif
