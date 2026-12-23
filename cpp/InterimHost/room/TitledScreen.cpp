#include "TitledScreen.hpp"

TitledScreen::TitledScreen(const PageRect& frame, const TitlePlace& title) :
  _frame(frame),
  _title(&title)
{
}

const PageRect& TitledScreen::frame() const {
  return _frame;
}

PageRect TitledScreen::title() const {
  return _title->titleOf(_frame);
}

bool TitledScreen::hasTurnedTitle() const {
  return _title->isTurned();
}

bool TitledScreen::operator==(const TitledScreen& other) const {
  return _title == other._title && _frame == other._frame;
}
