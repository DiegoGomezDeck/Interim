#ifndef BootKeyNames_hpp
#define BootKeyNames_hpp

#include <string>
#include <vector>


class BootKeyNames {
public:
  static const int NOT_NAMED = -1;

  static std::vector<std::string> all();

  static int indexOf(const std::string& name);

  static bool isNamed(const std::string& name);

};


#endif
