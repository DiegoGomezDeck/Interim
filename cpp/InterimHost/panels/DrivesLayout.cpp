#include "DrivesLayout.hpp"


DrivesLayout::DrivesLayout(double width, double noteHeight) :
  _width(width),
  _noteHeight(noteHeight)
{
}

double DrivesLayout::textWidthIn(double width) {
  return width - 2 * SIDE;
}

double DrivesLayout::topOf(int drive) {
  return drive * (TEXT + TEXT_GAP + BUTTON + DRIVE_GAP);
}

double DrivesLayout::height() const {
  return noteFrame().maxY() + BOTTOM;
}

PageRect DrivesLayout::labelFrame(int drive) const {
  return PageRect(SIDE, topOf(drive), VALUES_LEFT, TEXT);
}

PageRect DrivesLayout::packFrame(int drive) const {
  return PageRect(SIDE + VALUES_LEFT, topOf(drive), textWidthIn(_width) - VALUES_LEFT, TEXT);
}

PageRect DrivesLayout::firstButtonFrame(int drive, double buttonWidth) const {
  return PageRect(SIDE, topOf(drive) + TEXT + TEXT_GAP, buttonWidth, BUTTON);
}

PageRect DrivesLayout::buttonFrameAfter(const PageRect& button, double buttonWidth) const {
  return PageRect(button.maxX() + BUTTON_GAP, button.minY(), buttonWidth, BUTTON);
}

PageRect DrivesLayout::noteFrame() const {
  return PageRect(SIDE, topOf(DRIVES), textWidthIn(_width), _noteHeight);
}
