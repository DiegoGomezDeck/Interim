#include "ThumbnailRows.hpp"

#include <cmath>
#include <tuple>


static const double SAME_ZOOMS = 10000;

ThumbnailRows::ThumbnailRows(const AltoPage& page, double focusedZoom, const TitlePlace& titles, const ScreenRows& rows, bool isBelow) :
  _page(page),
  _focusedZoom(focusedZoom),
  _titles(&titles),
  _rows(rows),
  _isBelow(isBelow)
{
}

std::optional<ThumbnailRows> ThumbnailRows::largest(const AltoPage& page, double focusedZoom, const TitlePlace& titles, int thumbnails) {
  std::optional<ThumbnailRows> largest;
  for (const ScreenRows& rows : ScreenRows::of(thumbnails)) {
    for (const bool isBelow : { true, false }) {
      const ThumbnailRows candidate(page, focusedZoom, titles, rows, isBelow);
      if (candidate.zoom() > 0 && (!largest.has_value() || candidate.isBetterThan(*largest))) {
        largest.emplace(candidate);
      }
    }
  }
  return largest;
}

double ThumbnailRows::zoom() const {
  return _rows.zoomIn(areaBeyond(_isBelow ? _titles->gapAbove() : _titles->gapBeside()), *_titles);
}

bool ThumbnailRows::isBetterThan(const ThumbnailRows& other) const {
  const auto rankOf = [](const ThumbnailRows& thumbnails) {
    return std::make_tuple(std::round(thumbnails.zoom() * SAME_ZOOMS), thumbnails.followsTheShapeOfThePage(), -thumbnails._rows.rows());
  };
  return rankOf(*this) > rankOf(other);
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
    return (_page.rect().height() - focused.height() - _rows.rows() * thumbnail.height()) / (_rows.rows() + 2);
  }
  return (_page.rect().width() - focused.width() - _rows.widest() * thumbnail.width()) / (_rows.widest() + 2);
}

PageRect ThumbnailRows::focusedFrame(double zoom) const {
  const PageRect centred = _page.centred(_focusedZoom);
  if (_isBelow) {
    return _page.placed(centred.minX(), _page.rect().minY() + evenGap(zoom), _focusedZoom);
  }
  return _page.placed(_page.rect().minX() + evenGap(zoom), centred.minY(), _focusedZoom);
}

std::vector<PageRect> ThumbnailRows::frames(double zoom) const {
  return _rows.spreadIn(areaBeyond(evenGap(zoom)), zoom);
}
