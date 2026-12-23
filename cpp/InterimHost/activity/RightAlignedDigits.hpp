#ifndef RightAlignedDigits_hpp
#define RightAlignedDigits_hpp

#include <string>


class RightAlignedDigits {
public:
  static const std::string FIGURE_SPACE;

  static std::string of(const std::string& digits, size_t digitsWide);

};


#endif
