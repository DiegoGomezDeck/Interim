#include "RoomView.hpp"

#include "room/FocusLayout.hpp"
#include "room/OverviewLayout.hpp"


RoomView::RoomView(MachineFocus* focus, int machines, const PageRect& page, const PageSize& alto, double gap, double caption) :
  _focus(focus),
  _machines(machines),
  _page(page),
  _alto(alto),
  _gap(gap),
  _caption(caption),
  _focused()
{
  if (isRoomOfOne()) {
    _focused = 0;
  }
}

bool RoomView::isRoomOfOne() const {
  return _machines == 1;
}

bool RoomView::hasMachine(int machine) const {
  return machine >= 0 && machine < _machines;
}

std::unique_ptr<RoomLayout> RoomView::layout() const {
  if (_focused.has_value()) {
    return std::make_unique<FocusLayout>(_page, _machines, *_focused, _alto, _gap, _caption);
  }
  return std::make_unique<OverviewLayout>(_page, _machines, _alto, _gap, _caption);
}

void RoomView::resize(const PageRect& page) {
  _page = page;
}

PageRect RoomView::frameOf(int machine) const {
  return layout()->frameOf(machine);
}

PageRect RoomView::captionOf(int machine) const {
  return layout()->captionOf(machine);
}

bool RoomView::tap(const PagePoint& point) {
  const std::optional<int> tapped = layout()->machineAt(point);
  return tapped.has_value() && focus(*tapped);
}

bool RoomView::focus(int machine) {
  if (!hasMachine(machine) || machine == _focused) {
    return false;
  }
  _focused = machine;
  _focus->focus(machine);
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
