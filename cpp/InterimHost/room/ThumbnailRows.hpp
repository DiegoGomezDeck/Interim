#ifndef ThumbnailRows_hpp
#define ThumbnailRows_hpp

#include "panels/PageRect.hpp"
#include "room/AltoPage.hpp"
#include "room/GroupRows.hpp"
#include "room/RowLanes.hpp"
#include "room/TitlePlace.hpp"

#include <optional>
#include <vector>


class ThumbnailRows {
private:
  AltoPage          _page;
  const GroupRows*  _focused;
  double            _focusedZoom;
  const TitlePlace* _focusedTitle;
  const TitlePlace* _titles;
  const GroupRows*  _rows;
  RowLanes          _lanes;
  bool              _isBelow;

  double widthOfTheFocused() const;

  double heightOfTheFocused() const;

  AltoPage areaBeyond(double gap) const;

  AltoPage areaOfTheFocused(double gap) const;

  double evenGap(double zoom) const;

  double gapOfTheFocused(double black, int gapsOfTheThumbnails, double leastOfTheFocused, double leastOfAThumbnail) const;

  double shownZoom() const;

  bool followsTheShapeOfThePage() const;

public:
  ThumbnailRows(const AltoPage& page, const GroupRows& focused, double focusedZoom, const TitlePlace& focusedTitle, const TitlePlace& titles, const GroupRows& rows, const RowLanes& lanes, bool isBelow);

  static std::optional<ThumbnailRows> largest(const AltoPage& page, const GroupRows& focused, double focusedZoom, const TitlePlace& focusedTitle, const std::vector<GroupRows>& arrangements, const RowLanes& lanes);

  double zoom() const;

  const TitlePlace& titles() const;

  bool isBetterThan(const ThumbnailRows& other) const;

  PageRect focusedGroup(double zoom) const;

  std::vector<PageRect> groups(double zoom) const;

};


#endif
