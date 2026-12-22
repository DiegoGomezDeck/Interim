#ifndef OverviewArrangement_hpp
#define OverviewArrangement_hpp

#include "room/AltoPage.hpp"
#include "room/RoomArrangement.hpp"


class OverviewArrangement : public RoomArrangement {
private:
  const AltoPage _page;
  const int      _machines;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

public:
  OverviewArrangement(const AltoPage& page, int machines);

};


#endif
