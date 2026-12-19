#ifndef Octal_hpp
#define Octal_hpp

#include <string>


class Octal {
private:
  static const int RADIX = 8;

  static std::string digit(int value);

public:
  static std::string text(int value);

};


#endif
