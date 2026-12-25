#ifndef PoppyUser_hpp
#define PoppyUser_hpp

#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenPoint.hpp"

#include <string>


class PoppyUser {
private:
  static const long long CLICK_CYCLES        = 3000000;
  static const long long FIRST_LETTER_CYCLES = 6000000;

  CabledRoomRun* const _roomRun;
  CabledStation* const _alto;

public:
  static const long long PROMPT_CYCLES = 10000000;
  static const long long PAGE_CYCLES   = 120000000;

  static constexpr ScreenPoint INFO_COMMAND       = { 277, 43 };
  static constexpr ScreenPoint QUIT               = { 416, 43 };
  static constexpr ScreenPoint GET                = { 47, 57 };
  static constexpr ScreenPoint BACK               = { 87, 57 };
  static constexpr ScreenPoint DEFINE             = { 200, 57 };
  static constexpr ScreenPoint AS_HERE            = { 255, 57 };
  static constexpr ScreenPoint LOGIN              = { 449, 57 };
  static constexpr ScreenPoint DIRECTORIES        = { 60, 449 };
  static constexpr ScreenPoint FONTS              = { 45, 491 };
  static constexpr ScreenPoint POPPY              = { 45, 589 };
  static constexpr ScreenPoint HOW_TO_GET_STARTED = { 80, 225 };

  PoppyUser(CabledRoomRun* roomRun, CabledStation* alto);

  PoppyUser(const PoppyUser&) = delete;

  PoppyUser& operator=(const PoppyUser&) = delete;

  void click(const ScreenPoint& point, long long cycles);

  void answer(const std::string& text, long long cycles);

  std::string page();

  std::string pageAt(const ScreenPoint& link, long long cycles);

  long long blackDotsOfFonts();

};


#endif
