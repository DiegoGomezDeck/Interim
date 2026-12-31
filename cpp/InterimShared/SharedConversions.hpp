#ifndef SharedConversions_hpp
#define SharedConversions_hpp

#include <stddef.h>


class SharedConversions {
private:
  static const int FIRST_PRINTABLE = 0x20;

public:
  static size_t toIndex(int value);

  static int toInt(size_t value);

  static unsigned char toByte(int value);

  static int truncated(double value);

  static double toDouble(long long value);

  static float toFloat(double value);

  static bool isControl(char character);

  static char charOf(int code);

};


#endif
