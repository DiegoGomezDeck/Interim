#include "TitledScreen.hpp"

TitledScreen::TitledScreen(const PageRect& screen, const TitlePlace& title) :
  TitledScreen(AltoFrames::ofTheScreen(screen), title)
{
}

TitledScreen::TitledScreen(const AltoFrames& frames, const TitlePlace& title) :
  _frames(frames),
  _title(&title)
{
}

TitledScreen TitledScreen::withFrames(const AltoFrames& frames) const {
  return TitledScreen(frames, *_title);
}

const AltoFrames& TitledScreen::frames() const {
  return _frames;
}

PageRect TitledScreen::title() const {
  return _title->titleOf(_frames.monitor());
}

double TitledScreen::top() const {
  return _frames.monitor().minY() - _title->spaceAbove();
}

bool TitledScreen::hasTurnedTitle() const {
  return _title->isTurned();
}

bool TitledScreen::operator==(const TitledScreen& other) const {
  return _title == other._title && _frames == other._frames;
}
