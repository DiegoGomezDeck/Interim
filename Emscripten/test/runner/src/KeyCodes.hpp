#ifndef KeyCodes_hpp
#define KeyCodes_hpp

#include <map>
#include <string>
#include <vector>


class KeyCodes {
private:
  static const std::map<char, std::string> NAMED;

public:
  static std::vector<std::string> typing(const std::string& command);

};


#endif
