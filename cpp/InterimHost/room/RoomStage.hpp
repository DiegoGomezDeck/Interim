#ifndef RoomStage_hpp
#define RoomStage_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoPage.hpp"
#include "room/MachineFocus.hpp"
#include "room/PinchTurn.hpp"
#include "room/RoomArrangement.hpp"
#include "room/RoomStop.hpp"
#include "room/ScreenPlacement.hpp"
#include "screen/ScreenScaling.hpp"

#include <memory>
#include <optional>


class RoomStage {
private:
  static constexpr double CARD_INSET         = 4;
  static constexpr double LEAST_FOCUS_GROWTH = 1.2;

  MachineFocus* const _focus;
  const int           _machines;
  AltoPage            _page;
  AltoPage            _window;
  RoomStop            _stop;
  RoomStop            _stopWithFocus;
  RoomStop            _stopBeforeAlone;
  std::optional<int>  _focused;

  bool isRoomOfOne() const;

  bool hasMachine(int machine) const;

  std::unique_ptr<RoomArrangement> arrangementAt(RoomStop stop) const;

  std::unique_ptr<RoomArrangement> focusedIn(const ScreenScaling& scaling) const;

  bool growsAtWholePixels() const;

  bool hasStop(int stop) const;

  bool step(int direction);

  void stopAt(RoomStop stop);

  bool moveFocus(int machine);

public:
  RoomStage(MachineFocus* focus, int machines, const PageSize& alto);

  RoomStage(const RoomStage&) = delete;

  RoomStage& operator=(const RoomStage&) = delete;

  void resize(const PageRect& page, const PageRect& window, double pixelsPerPoint);

  void showTitleBars(bool shown);

  ScreenPlacement placement() const;

  PageRect cardOf(int machine, const PageSize& card) const;

  RoomStop stop() const;

  bool tap(const PagePoint& point);

  bool focus(int machine);

  bool spread(const PagePoint& point);

  bool pinch();

  bool turn(PinchTurn turn, const PagePoint& point);

  void toggleAlone(int machine);

  void showOverview();

  std::optional<int> focused() const;

};


#endif
