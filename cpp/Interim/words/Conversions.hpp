#ifndef Conversions_hpp
#define Conversions_hpp


class Conversions {
public:
  static unsigned int toUnsignedInt(int value);

  static int toInt(unsigned int value);

  static unsigned short toUnsignedShort(int value);

  static unsigned short lowWordOf(long long value);

};


#endif
