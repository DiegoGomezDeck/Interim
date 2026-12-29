#ifndef SharedConversions_hpp
#define SharedConversions_hpp

#include <stddef.h>


class SharedConversions {
public:
  static size_t toIndex(int value);

  static int toInt(size_t value);

  static int truncated(double value);

  static double toDouble(long long value);

  static int codeOf(char character);

  static char charOf(int code);

};


#endif
