#ifndef RunText_hpp
#define RunText_hpp

#include "Run.hpp"

#include <string>


class RunText {
private:
  static const std::string SEPARATOR;

  static std::string pack(int unit, const std::string& path);

public:
  static std::string details(const Run& run);

};


#endif
