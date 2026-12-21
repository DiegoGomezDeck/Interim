#include "PressEntity.hpp"


PressEntity::PressEntity(const PressFile& press, int record, int first, int end) :
  _press(press),
  _record(record),
  _trailer(end - TRAILER_WORDS),
  _command(2 * first),
  _dataByte(0),
  _fontSet(0),
  _font(0),
  _x(0),
  _y(0),
  _spaceSet(false),
  _spaceX(0),
  _spaceY(0),
  _widths(nullptr),
  _marks(nullptr)
{
}

void PressEntity::show(const PressWidths& widths, PressMarks& marks) {
  _widths   = &widths;
  _marks    = &marks;
  _fontSet  = trailerWord(FONT_SET) & 0377;
  _dataByte = trailerWord(BEGIN_BYTE) << 16 | trailerWord(BEGIN_BYTE + 1);
  _x        = (short) trailerWord(XE);
  _y        = (short) trailerWord(YE);
  while (_command < 2 * _trailer) {
    interpret(nextCommandByte());
  }
}

int PressEntity::nextCommandByte() {
  return _press.byte(_record, _command++);
}

int PressEntity::nextCommandWord() {
  const int high = nextCommandByte();
  return high << 8 | nextCommandByte();
}

long long PressEntity::nextCommandDouble() {
  const long long high = nextCommandWord();
  return high << 16 | nextCommandWord();
}

int PressEntity::trailerWord(int word) const {
  return _press.word(_record, _trailer + word);
}

void PressEntity::interpret(int command) {
  if (command < SKIP_SHORT) {
    showCharacters((command & SHORT_COUNT) + 1);
  } else if (command < SHOW_AND_SKIP) {
    skip((command & SHORT_COUNT) + 1);
  } else if (command < SPACE_X_SHORT) {
    showCharacters((command & SHORT_COUNT) + 1);
    skip(1);
  } else if (command < SPACE_Y_SHORT) {
    _spaceSet = true;
    _spaceX   = (command & SHORT_SPACE) << 8 | nextCommandByte();
  } else if (command < FONT) {
    _spaceSet = true;
    _spaceY   = (command & SHORT_SPACE) << 8 | nextCommandByte();
  } else if (command < AVAILABLE) {
    _font = command & FONT_NUMBER;
  } else {
    interpretLong(command);
  }
}

void PressEntity::interpretLong(int command) {
  const double xe = (short) trailerWord(XE);
  const double ye = (short) trailerWord(YE);
  switch (command) {
    case SKIP_CONTROL_IMMEDIATE:
      _command += nextCommandByte();
      break;
    case ONLY_ON_COPY:
    case SET_BRIGHTNESS:
    case SET_HUE:
    case SET_SATURATION:
      nextCommandByte();
      break;
    case SET_X:
      _x = xe + (short) nextCommandWord();
      break;
    case SET_Y:
      _y = ye + (short) nextCommandWord();
      break;
    case SHOW:
      showCharacters(nextCommandByte());
      break;
    case SKIP:
      skip(nextCommandByte());
      break;
    case SKIP_CONTROL:
      skip(nextCommandWord());
      nextCommandByte();
      break;
    case SHOW_IMMEDIATE:
      showCharacter(nextCommandByte());
      break;
    case SPACE_X:
      _spaceSet = true;
      _spaceX   = (short) nextCommandWord();
      break;
    case SPACE_Y:
      _spaceSet = true;
      _spaceY   = (short) nextCommandWord();
      break;
    case RESET_SPACE:
      _spaceSet = false;
      _spaceX   = 0;
      _spaceY   = 0;
      break;
    case SPACE:
      space();
      break;
    case SHOW_OBJECT:
      skip(2 * nextCommandWord());
      break;
    case SHOW_DOTS:
    case SHOW_DOTS_OPAQUE:
      skip((int) (2 * nextCommandDouble()));
      break;
    case SHOW_RECTANGLE: {
      const double width  = (short) nextCommandWord();
      const double height = (short) nextCommandWord();
      _marks->showRectangle(_x, _y, width, height);
      break;
    }
    default:
      break;
  }
}

void PressEntity::showCharacters(int count) {
  for (int index = 0; index < count; index++) {
    showCharacter(_press.byte(_record, _dataByte++));
  }
}

void PressEntity::showCharacter(int character) {
  _marks->showCharacter(_fontSet, _font, character, _x, _y);
  if (character == SPACE_CHARACTER) {
    space();
  } else {
    _x += _widths->width(_fontSet, _font, character);
  }
}

void PressEntity::skip(int count) {
  _dataByte += count;
}

void PressEntity::space() {
  if (_spaceSet) {
    _x += _spaceX;
    _y += _spaceY;
  } else {
    _x += _widths->width(_fontSet, _font, SPACE_CHARACTER);
  }
}
