#ifndef BackportJSON_hpp
#define BackportJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>


class BackportJSON {
private:
  static const std::string BACKPORT;
  static const std::string FULL;
  static const std::string PARTIAL;
  static const std::string NO_LABEL;
  static const std::string FULL_LABEL;
  static const std::string PARTIAL_LABEL;

  static std::string quoted(const std::string& text);

public:
  static std::string readLabel(const std::string& owner, const FlatJSONObject& object);

};


#endif
