#ifndef ThumbnailRows_hpp
#define ThumbnailRows_hpp

#include "panels/PageRect.hpp"
#include "room/AltoPage.hpp"
#include "room/ScreenRows.hpp"
#include "room/TitlePlace.hpp"

#include <optional>
#include <vector>


class ThumbnailRows {
private:
  AltoPage          _page;
  double            _focusedZoom;
  const TitlePlace* _focusedTitle;
  const TitlePlace* _titles;
  ScreenRows        _rows;
  bool              _isBelow;

  AltoPage areaBeyond(double gap) const;

  double evenGap(double zoom) const;

  double startOfTheFocused(double zoom) const;

  double gapOfTheFocused(double black, int gapsOfTheThumbnails, double leastOfTheFocused, double leastOfAThumbnail) const;

  double shownZoom() const;

  bool followsTheShapeOfThePage() const;

public:
  ThumbnailRows(const AltoPage& page, double focusedZoom, const TitlePlace& focusedTitle, const TitlePlace& titles, const ScreenRows& rows, bool isBelow);

  static std::optional<ThumbnailRows> largest(const AltoPage& page, double focusedZoom, const TitlePlace& focusedTitle, int thumbnails);

  double zoom() const;

  const TitlePlace& titles() const;

  bool isBetterThan(const ThumbnailRows& other) const;

  PageRect focusedFrame(double zoom) const;

  std::vector<PageRect> frames(double zoom) const;

};


#endif
