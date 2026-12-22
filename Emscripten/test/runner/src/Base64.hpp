#ifndef Base64_hpp
#define Base64_hpp

#include <string>


class Base64 {
private:
  static const std::string ALPHABET;
  static const char        PADDING = '=';

public:
  static std::string decoded(const std::string& text);

  static std::string encoded(const std::string& bytes);

};


#endif
