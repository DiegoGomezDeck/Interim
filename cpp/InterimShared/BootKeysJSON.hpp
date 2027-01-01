#ifndef BootKeysJSON_hpp
#define BootKeysJSON_hpp

#include "FlatJSONObject.hpp"

#include <string>
#include <vector>


class BootKeysJSON {
private:
  static const std::string BOOT_KEYS;

  static bool isEmptyList(const FlatJSONObject& object);

public:
  static std::vector<std::string> read(const std::string& owner, const FlatJSONObject& object);

};


#endif
