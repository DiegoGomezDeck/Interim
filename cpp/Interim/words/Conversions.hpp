#ifndef Conversions_hpp
#define Conversions_hpp

#include <string>


class Conversions {
public:
  static unsigned int toUnsignedInt(int value);

  static int toInt(unsigned int value);

  static unsigned short toUnsignedShort(int value);

  static unsigned short lowWordOf(long long value);

  static int lowIntOf(long long value);

  static int lengthOf(const std::string& text);

  static int codeAt(const std::string& text, int index);

  static char characterOf(int code);

};


#endif
