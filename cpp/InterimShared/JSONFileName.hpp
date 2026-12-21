#ifndef JSONFileName_hpp
#define JSONFileName_hpp

#include <string>


class JSONFileName {
private:
  static const std::string SUFFIX;

public:
  static std::string nameOf(const std::string& file);

};


#endif
