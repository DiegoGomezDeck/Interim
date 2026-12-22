#ifndef KeyCodes_hpp
#define KeyCodes_hpp

#include <map>
#include <string>
#include <vector>


class KeyCodes {
private:
  static const std::map<char, std::string> NAMED;

  static std::string of(char character);

public:
  static std::vector<std::string> typing(const std::string& command);

};


#endif
