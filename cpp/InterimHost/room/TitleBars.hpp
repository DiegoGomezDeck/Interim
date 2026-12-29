#ifndef TitleBars_hpp
#define TitleBars_hpp

#include "room/TitlePlace.hpp"


class TitleBars {
private:
  const TitlePlace* _above;
  const TitlePlace* _turned;

  TitleBars(const TitlePlace& above, const TitlePlace& turned);

public:
  static TitleBars shown();

  static TitleBars hidden();

  static TitleBars onTheMonitors();

  const TitlePlace& above() const;

  const TitlePlace& turned() const;

};


#endif
