#ifndef ActivityLayout_hpp
#define ActivityLayout_hpp

#include "panels/PageRect.hpp"


class ActivityLayout {
private:
  static constexpr double SIDE          = 14;
  static constexpr double TOP           = 12;
  static constexpr double BOTTOM        = 6;
  static constexpr double GROUP_HEIGHT  = 22;
  static constexpr double GROUP_NAME    = 100;
  static constexpr double BAR_HEIGHT    = 9;
  static constexpr double PERCENT_WIDTH = 34;
  static constexpr double GAP           = 10;
  static constexpr double GROUPS_GAP    = 6;
  static constexpr double ROW_HEIGHT    = 30;
  static constexpr double DRIVE_NAME    = 64;
  static constexpr double LAMP_WIDTH    = 44;
  static constexpr double LAMP_HEIGHT   = 22;
  static constexpr double LAMP_GAP      = 6;
  static constexpr double FOLD_HEIGHT   = 40;
  static constexpr double DETAIL_HEIGHT = 18;
  static constexpr double DETAIL_GAP    = 6;
  static constexpr double COLUMN_GAP    = 24;
  static constexpr double DETAILS_TOP   = 4;
  static constexpr double NOTE_GAP      = 10;
  static constexpr double NOTE_HEIGHT   = 32;
  static constexpr double NOTHING       = 46;

  const double _width;
  const int    _groups;
  const int    _drives;
  const int    _details;
  const bool   _detailsOpen;

  double innerWidth() const;

  double groupTop(int group) const;

  double rowTop(int row) const;

  double detailsTop() const;

public:
  static double heightWithNothing();

  ActivityLayout(double width, int groups, int drives, int details, bool detailsOpen);

  PageRect groupNameFrame(int group) const;

  PageRect barFrame(int group) const;

  PageRect filledBarFrame(int group, int percent) const;

  PageRect percentFrame(int group) const;

  PageRect driveNameFrame(int drive) const;

  PageRect lampFrame(int drive, int lamp) const;

  PageRect placeFrame(int drive, int lamps) const;

  PageRect etherNameFrame() const;

  PageRect etherFrame() const;

  PageRect detailsButtonFrame() const;

  PageRect detailFrame(int detail) const;

  PageRect noteFrame() const;

  double height() const;

};


#endif
