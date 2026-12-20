#ifndef TTLROSAdapter_hpp
#define TTLROSAdapter_hpp

#include "orbit/ROSStatusWords.hpp"


class TTLROSAdapter : public ROSStatusWords {
private:
  static const int CODE_SHIFT       = 12;
  static const int ARGUMENT         = 07777;
  static const int SET_BIT_CLOCK    = 2;
  static const int SET_MOTOR_SPEED  = 3;
  static const int COMMAND_WORD     = 1;
  static const int BIT_CLOCK_WORD   = 2;
  static const int MOTOR_SPEED_WORD = 3;

  unsigned short _lastCommand;
  int            _bitClock;
  int            _motorSpeed;

public:
  TTLROSAdapter();

  void command(unsigned short word);

  unsigned short statusWord(int word) const;

};


#endif
