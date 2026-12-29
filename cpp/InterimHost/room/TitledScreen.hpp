#ifndef TitledScreen_hpp
#define TitledScreen_hpp

#include "panels/PageRect.hpp"
#include "room/AltoFrames.hpp"
#include "room/TitlePlace.hpp"


class TitledScreen {
private:
  AltoFrames        _frames;
  const TitlePlace* _title;

public:
  TitledScreen(const PageRect& screen, const TitlePlace& title);

  TitledScreen(const AltoFrames& frames, const TitlePlace& title);

  TitledScreen withFrames(const AltoFrames& frames) const;

  const AltoFrames& frames() const;

  PageRect title() const;

  double top() const;

  bool hasTurnedTitle() const;

  bool operator==(const TitledScreen& other) const;

};


#endif
