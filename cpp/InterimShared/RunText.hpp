#ifndef RunText_hpp
#define RunText_hpp

#include <string>
#include <vector>


class RunText {
private:
  static const std::string IVY_PACK;
  static const std::string INDIGO_PACK;
  static const std::string TEX_PACK;
  static const std::string MOCKINGBIRD_PACK;
  static const std::string STRAW_PACK;
  static const std::string BEADS_PACK;
  static const std::string SHAZAM_PACK;
  static const std::string POPLAR_PACK;
  static const std::string BOUNCE_PACK;
  static const std::string WOPR_PACK;
  static const std::string FETCH_RESOURCES;
  static const std::string BUILD_IVY_PACK;
  static const std::string BUILD_INDIGO_PACK;
  static const std::string BUILD_TEX_PACK;
  static const std::string BUILD_MOCKINGBIRD_PACK;
  static const std::string BUILD_STRAW_PACK;
  static const std::string BUILD_BEADS_PACK;
  static const std::string BUILD_SHAZAM_PACK;
  static const std::string BUILD_POPLAR_PACK;
  static const std::string BUILD_BOUNCE_PACK;
  static const std::string BUILD_WOPR_PACK;

  static std::string fileOf(const std::string& path);
  static std::string namesOf(const std::vector<std::string>& packs);

  static std::string scriptFor(const std::string& pack);

  static bool makesOneOf(const std::string& script, const std::vector<std::string>& packs);

  static std::string withScript(const std::string& scripts, const std::string& script, const std::vector<std::string>& packs);

  static std::string scriptsFor(const std::vector<std::string>& packs);

public:
  static std::string builtWithout(const std::vector<std::string>& packs);
  static std::string missingPacks(const std::vector<std::string>& packs);

  static std::string notInTheApp(const std::vector<std::string>& packs);

  static std::string notOnTheServer(const std::string& pack);

};


#endif
