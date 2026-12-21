#include "RoomView.hpp"

#include "room/FocusLayout.hpp"
#include "room/OverviewLayout.hpp"


RoomView::RoomView(MachineFocus* focus, int machines, const PageRect& page, const PageSize& alto, double gap) :
  _focus(focus),
  _machines(machines),
  _page(page),
  _alto(alto),
  _gap(gap),
  _focused()
{
  if (isRoomOfOne()) {
    _focused = 0;
  }
}

bool RoomView::isRoomOfOne() const {
  return _machines == 1;
}

std::unique_ptr<RoomLayout> RoomView::layout() const {
  if (_focused.has_value()) {
    return std::make_unique<FocusLayout>(_page, _machines, *_focused, _alto, _gap);
  }
  return std::make_unique<OverviewLayout>(_page, _machines, _alto, _gap);
}

void RoomView::resize(const PageRect& page) {
  _page = page;
}

PageRect RoomView::frameOf(int machine) const {
  return layout()->frameOf(machine);
}

bool RoomView::tap(const PagePoint& point) {
  const std::optional<int> tapped = layout()->machineAt(point);
  if (!tapped.has_value() || tapped == _focused) {
    return false;
  }
  _focused = tapped;
  _focus->focus(*tapped);
  return true;
}

void RoomView::showOverview() {
  if (isRoomOfOne()) {
    return;
  }
  _focused.reset();
  _focus->overview();
}

bool RoomView::showsOverview() const {
  return !_focused.has_value();
}

std::optional<int> RoomView::focused() const {
  return _focused;
}
