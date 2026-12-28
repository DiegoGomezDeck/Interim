#ifndef IcarusUser_hpp
#define IcarusUser_hpp

#include "Room.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "input/MouseButton.hpp"

#include <string>


class IcarusUser {
private:
  static const long long BOOT_CYCLES    = 90000000;
  static const long long START_CYCLES   = 260000000;
  static const long long CLICK_CYCLES   = 4000000;
  static const long long MENU_CYCLES    = 60000000;
  static const long long READ_CYCLES    = 700000000;
  static const long long DRAWING_CYCLES = 400000000;

  CabledRoomRun* const _roomRun;
  CabledStation* const _alto;

  void click(MouseButton button, const ScreenPoint& point);

  void strikeESC();

  void choose(const ScreenPoint& command);

public:
  static constexpr ScreenPoint TOP     = { 160, 303 };
  static constexpr ScreenPoint BOT     = { 230, 303 };
  static constexpr ScreenPoint VIS_MAG = { 430, 303 };

  IcarusUser(CabledRoomRun* roomRun, CabledStation* alto);

  IcarusUser(const IcarusUser&) = delete;

  IcarusUser& operator=(const IcarusUser&) = delete;

  void openTheChip(const Room& room);

  void change(const ScreenPoint& number, const std::string& value);

  void lookAt(const ScreenPoint& point);

  void showItsParts();

  void waitForTheDrawing();

};


#endif
