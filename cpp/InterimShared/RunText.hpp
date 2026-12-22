#ifndef RunText_hpp
#define RunText_hpp

#include "Run.hpp"

#include <string>
#include <vector>


class RunText {
private:
  static const std::string SEPARATOR;

  static std::string pack(int unit, const std::string& path);

  static std::string fileOf(const std::string& path);

public:
  static std::string details(const Run& run);

  static std::string missingPacks(const std::vector<std::string>& packs);

};


#endif
