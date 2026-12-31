#include "ThumbnailRows.hpp"

#include "SharedMath.hpp"

#include <algorithm>
#include <cmath>


static const double SAME_ZOOMS = 10000;

ThumbnailRows::ThumbnailRows(const AltoPage& page, const GroupRows& focused, double focusedZoom, const TitlePlace& focusedTitle, const TitlePlace& titles, const GroupRows& rows, const RowLanes& lanes, bool isBelow) :
  _page(page),
  _focused(&focused),
  _focusedZoom(focusedZoom),
  _focusedTitle(&focusedTitle),
  _titles(&titles),
  _rows(&rows),
  _lanes(lanes),
  _isBelow(isBelow)
{
}

std::optional<ThumbnailRows> ThumbnailRows::largest(const AltoPage& page, const GroupRows& focused, double focusedZoom, const TitlePlace& focusedTitle, const std::vector<GroupRows>& arrangements, const RowLanes& lanes) {
  std::optional<ThumbnailRows> largest;
  for (const GroupRows& rows : arrangements) {
    for (const bool isBelow : { true, false }) {
      for (const TitlePlace* titles : { &page.titleBars().above(), &page.titleBars().turned() }) {
        const ThumbnailRows candidate(page, focused, focusedZoom, focusedTitle, *titles, rows, lanes, isBelow);
        if (candidate.zoom() > 0 && (!largest.has_value() || candidate.isBetterThan(*largest))) {
          largest.emplace(candidate);
        }
      }
    }
  }
  return largest;
}

double ThumbnailRows::zoom() const {
  return _rows->zoomIn(areaBeyond(_isBelow ? _focusedTitle->gapAbove() - _focusedTitle->spaceAbove() : _focusedTitle->gapBeside() - _focusedTitle->spaceBeside()), *_titles, _lanes);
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
  return _rows->rows() < other._rows->rows();
}

double ThumbnailRows::shownZoom() const {
  return SharedMath::round(std::min(zoom(), _focusedZoom) * SAME_ZOOMS);
}

bool ThumbnailRows::followsTheShapeOfThePage() const {
  return _isBelow == (_page.rect().width() <= _page.rect().height());
}

double ThumbnailRows::widthOfTheFocused() const {
  return _focused->widthAt(_focusedZoom, *_focusedTitle, _lanes);
}

double ThumbnailRows::heightOfTheFocused() const {
  return _focused->heightAt(_focusedZoom, *_focusedTitle, _lanes);
}

AltoPage ThumbnailRows::areaBeyond(double gap) const {
  const PageRect& rect  = _page.rect();
  const double    right = _isBelow ? 0 : gap + widthOfTheFocused();
  const double    down  = _isBelow ? gap + heightOfTheFocused() : 0;
  return _page.withRect(PageRect(rect.minX() + right, rect.minY() + down, rect.width() - right, rect.height() - down));
}

AltoPage ThumbnailRows::areaOfTheFocused(double gap) const {
  const PageRect& rect = _page.rect();
  return _page.withRect(_isBelow ? PageRect(rect.minX(), rect.minY() + gap, rect.width(), heightOfTheFocused()) : PageRect(rect.minX() + gap, rect.minY(), widthOfTheFocused(), rect.height()));
}

double ThumbnailRows::evenGap(double zoom) const {
  if (_isBelow) {
    return gapOfTheFocused(_page.rect().height() - heightOfTheFocused() - _rows->heightAt(zoom, *_titles, _lanes), _rows->rows() + 1, _focusedTitle->leastMarginAbove(), _titles->leastMarginAbove());
  }
  return gapOfTheFocused(_page.rect().width() - widthOfTheFocused() - _rows->widthAt(zoom, *_titles, _lanes), _rows->longest() + 1, _focusedTitle->leastMarginBeside(), _titles->leastMarginBeside());
}

double ThumbnailRows::gapOfTheFocused(double black, int gapsOfTheThumbnails, double leastOfTheFocused, double leastOfAThumbnail) const {
  const double even = black / (gapsOfTheThumbnails + 1);
  return std::max(leastOfTheFocused, std::min(even, black - gapsOfTheThumbnails * leastOfAThumbnail));
}

PageRect ThumbnailRows::focusedGroup(double zoom) const {
  return _focused->spreadIn(areaOfTheFocused(evenGap(zoom)), _focusedZoom, *_focusedTitle, _lanes).front();
}

std::vector<PageRect> ThumbnailRows::groups(double zoom) const {
  return _rows->spreadIn(areaBeyond(evenGap(zoom)), zoom, *_titles, _lanes);
}
