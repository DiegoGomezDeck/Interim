#ifndef AltoIIDisks_hpp
#define AltoIIDisks_hpp

#include <string>


class AltoIIDisks {
public:
  static std::string folder();

  static std::string path(const std::string& disk);

  static bool present(const std::string& disk);

  static std::string goodDiabloPath(const std::string& disk);

  static bool goodDiabloPresent(const std::string& disk);

  static std::string builtDiabloPath(const std::string& disk);

  static bool builtDiabloPresent(const std::string& disk);

  static std::string tridentPath(const std::string& disk);

  static bool tridentPresent(const std::string& disk);

};


#endif
