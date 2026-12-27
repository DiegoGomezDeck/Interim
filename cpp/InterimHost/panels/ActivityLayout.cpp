#include "ActivityLayout.hpp"


ActivityLayout::ActivityLayout(double width, int groups, int drives, int details, bool detailsOpen) :
  _width(width),
  _groups(groups),
  _drives(drives),
  _details(details),
  _detailsOpen(detailsOpen)
{
}

double ActivityLayout::heightWithNothing() {
  return NOTHING;
}

double ActivityLayout::innerWidth() const {
  return _width - 2 * SIDE;
}

double ActivityLayout::groupTop(int group) const {
  return TOP + group * GROUP_HEIGHT;
}

double ActivityLayout::rowTop(int row) const {
  return groupTop(_groups) + GROUPS_GAP + row * ROW_HEIGHT;
}

double ActivityLayout::detailsTop() const {
  return detailsButtonFrame().maxY() + DETAILS_TOP;
}

PageRect ActivityLayout::groupNameFrame(int group) const {
  return PageRect(SIDE, groupTop(group), GROUP_NAME, GROUP_HEIGHT);
}

PageRect ActivityLayout::barFrame(int group) const {
  const double left = groupNameFrame(group).maxX() + GAP;
  return PageRect(left, groupTop(group) + (GROUP_HEIGHT - BAR_HEIGHT) / 2, percentFrame(group).minX() - GAP - left, BAR_HEIGHT);
}

PageRect ActivityLayout::filledBarFrame(int group, int percent) const {
  const PageRect bar = barFrame(group);
  return PageRect(bar.minX(), bar.minY(), bar.width() * percent / 100, bar.height());
}

PageRect ActivityLayout::percentFrame(int group) const {
  return PageRect(_width - SIDE - PERCENT_WIDTH, groupTop(group), PERCENT_WIDTH, GROUP_HEIGHT);
}

PageRect ActivityLayout::driveNameFrame(int drive) const {
  return PageRect(SIDE, rowTop(drive), DRIVE_NAME, ROW_HEIGHT);
}

PageRect ActivityLayout::lampFrame(int drive, int lamp) const {
  return PageRect(driveNameFrame(drive).maxX() + lamp * (LAMP_WIDTH + LAMP_GAP), rowTop(drive) + (ROW_HEIGHT - LAMP_HEIGHT) / 2, LAMP_WIDTH, LAMP_HEIGHT);
}

PageRect ActivityLayout::placeFrame(int drive, int lamps) const {
  const double left = lampFrame(drive, lamps).minX() + LAMP_GAP;
  return PageRect(left, rowTop(drive), _width - SIDE - left, ROW_HEIGHT);
}

PageRect ActivityLayout::etherNameFrame() const {
  return driveNameFrame(_drives);
}

PageRect ActivityLayout::etherFrame() const {
  const double left = etherNameFrame().maxX();
  return PageRect(left, rowTop(_drives), _width - SIDE - left, ROW_HEIGHT);
}

PageRect ActivityLayout::detailsButtonFrame() const {
  return PageRect(SIDE, rowTop(_drives + 1), innerWidth(), FOLD_HEIGHT);
}

PageRect ActivityLayout::detailFrame(int detail) const {
  const double width = (innerWidth() - COLUMN_GAP) / 2;
  return PageRect(SIDE + (detail % 2) * (width + COLUMN_GAP), detailsTop() + (detail / 2) * (DETAIL_HEIGHT + DETAIL_GAP), width, DETAIL_HEIGHT);
}

PageRect ActivityLayout::noteFrame() const {
  return PageRect(SIDE, detailFrame(_details - 1).maxY() + NOTE_GAP, innerWidth(), NOTE_HEIGHT);
}

double ActivityLayout::height() const {
  return (_detailsOpen ? noteFrame().maxY() : detailsButtonFrame().maxY()) + BOTTOM;
}
