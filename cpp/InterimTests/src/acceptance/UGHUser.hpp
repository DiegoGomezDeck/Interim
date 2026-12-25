#ifndef UGHUser_hpp
#define UGHUser_hpp

#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenPoint.hpp"

#include <string>


class UGHUser {
private:
  static const int       KEYSET_KEYS    = 5;
  static const long long KEY_CYCLES     = 4000000;
  static const long long CLICK_CYCLES   = 3000000;
  static const long long COMMAND_CYCLES = 15000000;
  static const long long FILE_CYCLES    = 40000000;

  CabledRoomRun* const _roomRun;
  CabledStation* const _alto;

  void chord(char letter);

public:
  static constexpr ScreenPoint YEAR_1973        = { 40, 77 };
  static constexpr ScreenPoint YEAR_1974_FOLDED = { 40, 101 };
  static constexpr ScreenPoint EMPTY_SPACE      = { 300, 500 };

  UGHUser(CabledRoomRun* roomRun, CabledStation* alto);

  UGHUser(const UGHUser&) = delete;

  UGHUser& operator=(const UGHUser&) = delete;

  void type(const std::string& text);

  void chords(const std::string& letters);

  void click(const ScreenPoint& point);

  void accept();

  void acceptWithTheMouse();

  void load(const std::string& file);

  void waitForTheFile();

  std::string outline();

};


#endif
