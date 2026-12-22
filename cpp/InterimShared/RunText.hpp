#ifndef RunText_hpp
#define RunText_hpp

#include "Run.hpp"

#include <string>
#include <vector>


class RunText {
private:
  static const std::string SEPARATOR;
  static const std::string IVY_PACK;
  static const std::string FETCH_RESOURCES;
  static const std::string BUILD_IVY_PACK;

  static std::string pack(int unit, const std::string& path);

  static std::string fileOf(const std::string& path);

  static std::string scriptsFor(const std::vector<std::string>& packs);

public:
  static std::string details(const Run& run);

  static std::string missingPacks(const std::vector<std::string>& packs);

  static std::string notInTheApp(const std::vector<std::string>& packs);

  static std::string notOnTheServer(const std::string& pack);

};


#endif
