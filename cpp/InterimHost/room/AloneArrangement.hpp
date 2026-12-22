#ifndef AloneArrangement_hpp
#define AloneArrangement_hpp

#include "room/AltoPage.hpp"
#include "room/RoomArrangement.hpp"


class AloneArrangement : public RoomArrangement {
private:
  const AltoPage _page;
  const int      _machine;

  ScreenPlacement placed(double fitting, const TitlePlace& titles) const;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

public:
  AloneArrangement(const AltoPage& page, int machine);

  ScreenPlacement placement() const override;

};


#endif
