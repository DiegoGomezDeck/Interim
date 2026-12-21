#ifndef PressEntity_hpp
#define PressEntity_hpp

#include "press/PressFile.hpp"
#include "press/PressMarks.hpp"
#include "press/PressWidths.hpp"


class PressEntity {
private:
  static const int TRAILER_WORDS          = 12;
  static const int FONT_SET               = 0;
  static const int BEGIN_BYTE             = 1;
  static const int XE                     = 5;
  static const int YE                     = 6;
  static const int SHOW_SHORT             = 0;
  static const int SKIP_SHORT             = 040;
  static const int SHOW_AND_SKIP          = 0100;
  static const int SPACE_X_SHORT          = 0140;
  static const int SPACE_Y_SHORT          = 0150;
  static const int FONT                   = 0160;
  static const int AVAILABLE              = 0200;
  static const int SKIP_CONTROL_IMMEDIATE = 0353;
  static const int ONLY_ON_COPY           = 0355;
  static const int SET_X                  = 0356;
  static const int SET_Y                  = 0357;
  static const int SHOW                   = 0360;
  static const int SKIP                   = 0361;
  static const int SKIP_CONTROL           = 0362;
  static const int SHOW_IMMEDIATE         = 0363;
  static const int SPACE_X                = 0364;
  static const int SPACE_Y                = 0365;
  static const int RESET_SPACE            = 0366;
  static const int SPACE                  = 0367;
  static const int SET_BRIGHTNESS         = 0370;
  static const int SET_HUE                = 0371;
  static const int SET_SATURATION         = 0372;
  static const int SHOW_OBJECT            = 0373;
  static const int SHOW_DOTS              = 0374;
  static const int SHOW_DOTS_OPAQUE       = 0375;
  static const int SHOW_RECTANGLE         = 0376;
  static const int SHORT_COUNT            = 037;
  static const int SHORT_SPACE            = 07;
  static const int FONT_NUMBER            = 017;
  static const int SPACE_CHARACTER        = 040;

  const PressFile&   _press;
  const int          _record;
  const int          _trailer;
  int                _command;
  int                _dataByte;
  int                _fontSet;
  int                _font;
  double             _x;
  double             _y;
  bool               _spaceSet;
  double             _spaceX;
  double             _spaceY;
  const PressWidths* _widths;
  PressMarks*        _marks;

  int nextCommandByte();

  int nextCommandWord();

  long long nextCommandDouble();

  int trailerWord(int word) const;

  void interpret(int command);

  void interpretLong(int command);

  void showCharacters(int count);

  void showCharacter(int character);

  void skip(int count);

  void space();

public:
  PressEntity(const PressFile& press, int record, int first, int end);

  void show(const PressWidths& widths, PressMarks& marks);

};


#endif
