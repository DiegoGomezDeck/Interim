#ifndef ModernJSON_hpp
#define ModernJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>


class ModernJSON {
private:
  static const std::string MODERN;
  static const std::string NO_LABEL;
  static const std::string LABEL_START;
  static const std::string DIGITS;
  static const int         DIGITS_OF_A_YEAR = 4;

  static bool isAYear(const std::string& text);

public:
  static std::string readLabel(const std::string& owner, const FlatJSONObject& object);

};


#endif
