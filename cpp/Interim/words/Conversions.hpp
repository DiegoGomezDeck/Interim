#ifndef Conversions_hpp
#define Conversions_hpp


class Conversions {
private:
  static const int UNSIGNED_SHORT_MASK = 0xFFFF;

public:
  static unsigned int toUnsignedInt(int value);

  static int toInt(unsigned int value);

  static unsigned short toUnsignedShort(int value);

};


#endif
