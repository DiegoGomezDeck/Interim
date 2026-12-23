#ifndef FlagJSON_hpp
#define FlagJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>


class FlagJSON {
public:
  static bool read(const std::string& owner, const FlatJSONObject& object, const std::string& key);

};


#endif
