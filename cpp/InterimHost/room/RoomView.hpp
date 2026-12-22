#ifndef RoomView_hpp
#define RoomView_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/MachineFocus.hpp"
#include "room/RoomLayout.hpp"

#include <memory>
#include <optional>


class RoomView {
private:
  MachineFocus* const _focus;
  const int           _machines;
  PageRect            _page;
  const PageSize      _alto;
  const double        _gap;
  const double        _caption;
  std::optional<int>  _focused;

  bool isRoomOfOne() const;

  bool hasMachine(int machine) const;

  std::unique_ptr<RoomLayout> layout() const;

public:
  RoomView(MachineFocus* focus, int machines, const PageRect& page, const PageSize& alto, double gap, double caption);

  RoomView(const RoomView&) = delete;

  RoomView& operator=(const RoomView&) = delete;

  void resize(const PageRect& page);

  PageRect frameOf(int machine) const;

  PageRect captionOf(int machine) const;

  bool tap(const PagePoint& point);

  bool focus(int machine);

  void showOverview();

  bool showsOverview() const;

  std::optional<int> focused() const;

};


#endif
