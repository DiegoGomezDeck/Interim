#ifndef RoomArrangement_hpp
#define RoomArrangement_hpp

#include "panels/PageRect.hpp"
#include "room/AltoGroup.hpp"
#include "room/AltoPage.hpp"
#include "room/ScreenPlacement.hpp"
#include "room/TitleBars.hpp"
#include "room/TitlePlace.hpp"
#include "room/TitledScreen.hpp"


class RoomArrangement {
private:
  const TitleBars _titleBars;

protected:
  explicit RoomArrangement(const TitleBars& titleBars);

  static TitledScreen screenIn(const AltoPage& page, const PageRect& place, const AltoGroup& group, double zoom, const TitlePlace& titles);

  virtual ScreenPlacement placedWith(const TitlePlace& titles) const = 0;

  virtual bool isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const;

public:
  virtual ~RoomArrangement() {
  }

  virtual ScreenPlacement placement() const;

};


#endif
