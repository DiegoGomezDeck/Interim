#ifndef LaurelUser_hpp
#define LaurelUser_hpp

#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "input/MouseButton.hpp"

#include <string>


class LaurelUser {
private:
  static const long long CLICK_CYCLES  = 6000000;
  static const long long LETTER_CYCLES = 8000000;
  static const long long TYPING_CYCLES = 25000000;
  static const long long FORM_CYCLES   = 20000000;
  static const long long MAIL_CYCLES   = 120000000;
  static const long long PRINT_CYCLES  = 500000000;

  CabledRoomRun* const _roomRun;
  CabledStation* const _alto;

  void click(MouseButton button, int x, int y);

  void typeESC();

public:
  LaurelUser(CabledRoomRun* roomRun, CabledStation* alto);

  LaurelUser(const LaurelUser&) = delete;

  LaurelUser& operator=(const LaurelUser&) = delete;

  void invoke(int x, int y);

  void replace(int x, int y, const std::string& text);

  void remove(int x, int y);

  void deliver(const std::string& subject, const std::string& to, const std::string& letter);

  void readNewMail();

  void hardcopy();

};


#endif
