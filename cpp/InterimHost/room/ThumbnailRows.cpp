#include "ThumbnailRows.hpp"

#include "SharedMath.hpp"

#include <algorithm>
#include <cmath>


static const double SAME_ZOOMS = 10000;

ThumbnailRows::ThumbnailRows(const AltoPage& page, double focusedZoom, const TitlePlace& focusedTitle, const TitlePlace& titles, const ScreenRows& rows, bool isBelow) :
  _page(page),
  _focusedZoom(focusedZoom),
  _focusedTitle(&focusedTitle),
  _titles(&titles),
  _rows(rows),
  _isBelow(isBelow)
{
}

std::optional<ThumbnailRows> ThumbnailRows::largest(const AltoPage& page, double focusedZoom, const TitlePlace& focusedTitle, int thumbnails) {
  std::optional<ThumbnailRows> largest;
  for (const ScreenRows& rows : ScreenRows::of(thumbnails)) {
    for (const bool isBelow : { true, false }) {
      for (const TitlePlace* titles : { &page.titleBars().above(), &page.titleBars().turned() }) {
        const ThumbnailRows candidate(page, focusedZoom, focusedTitle, *titles, rows, isBelow);
        if (candidate.zoom() > 0 && (!largest.has_value() || candidate.isBetterThan(*largest))) {
          largest.emplace(candidate);
        }
      }
    }
  }
  return largest;
}

double ThumbnailRows::zoom() const {
  return _rows.zoomIn(areaBeyond(_isBelow ? _focusedTitle->gapAbove() : _focusedTitle->gapBeside()), *_titles, RowLanes::none());
}

const TitlePlace& ThumbnailRows::titles() const {
  return *_titles;
}

bool ThumbnailRows::isBetterThan(const ThumbnailRows& other) const {
  if (shownZoom() != other.shownZoom()) {
    return shownZoom() > other.shownZoom();
  }
  if (_titles->isTurned() != other._titles->isTurned()) {
    return other._titles->isTurned();
  }
  if (followsTheShapeOfThePage() != other.followsTheShapeOfThePage()) {
    return followsTheShapeOfThePage();
  }
  return _rows.rows() < other._rows.rows();
}

double ThumbnailRows::shownZoom() const {
  return SharedMath::round(std::min(zoom(), _focusedZoom) * SAME_ZOOMS);
}

bool ThumbnailRows::followsTheShapeOfThePage() const {
  return _isBelow == (_page.rect().width() <= _page.rect().height());
}

AltoPage ThumbnailRows::areaBeyond(double gap) const {
  const PageRect& rect    = _page.rect();
  const PageSize  focused = _page.screenAt(_focusedZoom);
  const double    right   = _isBelow ? 0 : gap + focused.width();
  const double    down    = _isBelow ? gap + focused.height() : 0;
  return _page.withRect(PageRect(rect.minX() + right, rect.minY() + down, rect.width() - right, rect.height() - down));
}

double ThumbnailRows::evenGap(double zoom) const {
  const PageSize focused   = _page.screenAt(_focusedZoom);
  const PageSize thumbnail = _page.screenAt(zoom);
  if (_isBelow) {
    return gapOfTheFocused(_page.rect().height() - _focusedTitle->spaceAbove() - focused.height() - _rows.rows() * (_titles->spaceAbove() + thumbnail.height()), _rows.rows() + 1, _focusedTitle->leastMarginAbove(), _titles->leastMarginAbove());
  }
  return gapOfTheFocused(_page.rect().width() - _focusedTitle->spaceBeside() - focused.width() - _rows.widest() * (_titles->spaceBeside() + thumbnail.width()), _rows.widest() + 1, _focusedTitle->leastMarginBeside(), _titles->leastMarginBeside());
}

double ThumbnailRows::gapOfTheFocused(double black, int gapsOfTheThumbnails, double leastOfTheFocused, double leastOfAThumbnail) const {
  const double even = black / (gapsOfTheThumbnails + 1);
  return std::max(leastOfTheFocused, std::min(even, black - gapsOfTheThumbnails * leastOfAThumbnail));
}

double ThumbnailRows::startOfTheFocused(double zoom) const {
  return evenGap(zoom) + (_isBelow ? _focusedTitle->spaceAbove() : _focusedTitle->spaceBeside());
}

PageRect ThumbnailRows::focusedFrame(double zoom) const {
  const PageRect centred = _page.centredWithTitle(_focusedZoom, *_focusedTitle);
  if (_isBelow) {
    return _page.placed(centred.minX(), _page.rect().minY() + startOfTheFocused(zoom), _focusedZoom);
  }
  return _page.placed(_page.rect().minX() + startOfTheFocused(zoom), centred.minY(), _focusedZoom);
}

std::vector<PageRect> ThumbnailRows::frames(double zoom) const {
  return _rows.spreadIn(areaBeyond(startOfTheFocused(zoom)), zoom, *_titles, RowLanes::none());
}
