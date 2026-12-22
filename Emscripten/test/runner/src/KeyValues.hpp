#ifndef KeyValues_hpp
#define KeyValues_hpp

#include <map>
#include <string>


class KeyValues {
private:
  static const std::map<std::string, std::string> NAMED;

public:
  static std::string of(const std::string& code);

};


#endif
