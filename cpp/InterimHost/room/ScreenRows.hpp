#ifndef ScreenRows_hpp
#define ScreenRows_hpp

#include "panels/PageRect.hpp"
#include "room/AltoPage.hpp"
#include "room/RowLanes.hpp"
#include "room/TitlePlace.hpp"

#include <vector>


class ScreenRows {
private:
  int _screens;
  int _rows;

  int screensIn(int row) const;

  static double gapAmong(double length, double titledLength, int screens);

public:
  ScreenRows(int screens, int rows);

  static std::vector<ScreenRows> of(int screens);

  int rows() const;

  int widest() const;

  double zoomIn(const AltoPage& area, const TitlePlace& titles, const RowLanes& lanes) const;

  std::vector<PageRect> spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const;

};


#endif
