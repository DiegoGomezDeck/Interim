#ifndef HaltText_hpp
#define HaltText_hpp

#include <string>


class HaltText {
public:
  static std::string of(const std::string& alto, const std::string& reason, long long cycles);

};


#endif
