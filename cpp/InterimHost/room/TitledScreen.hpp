#ifndef TitledScreen_hpp
#define TitledScreen_hpp

#include "panels/PageRect.hpp"
#include "room/TitlePlace.hpp"


class TitledScreen {
private:
  PageRect          _frame;
  const TitlePlace* _title;

public:
  TitledScreen(const PageRect& frame, const TitlePlace& title);

  const PageRect& frame() const;

  PageRect title() const;

  bool hasTurnedTitle() const;

  bool operator==(const TitledScreen& other) const;

};


#endif
