#ifndef GroupedDigits_hpp
#define GroupedDigits_hpp

#include <string>


class GroupedDigits {
private:
  static const int    THOUSAND = 1000;
  static const size_t DIGITS   = 3;

  static std::string padded(const std::string& digits);

public:
  static std::string of(int number);

};


#endif
