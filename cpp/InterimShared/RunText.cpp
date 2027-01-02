#include "RunText.hpp"

#include "SharedConversions.hpp"


const std::string RunText::IVY_PACK               = "ivy.dsk300";
const std::string RunText::INDIGO_PACK            = "indigo.dsk300";
const std::string RunText::TEX_PACK               = "tex.dsk44";
const std::string RunText::MOCKINGBIRD_PACK       = "mockingbird.dsk44";
const std::string RunText::STRAW_PACK             = "straw.dsk44";
const std::string RunText::BEADS_PACK             = "beads.dsk44";
const std::string RunText::SHAZAM_PACK            = "shazam.dsk";
const std::string RunText::POPLAR_PACK            = "poplar.dsk44";
const std::string RunText::BOUNCE_PACK            = "bounce.dsk";
const std::string RunText::WOPR_PACK              = "wopr.dsk";
const std::string RunText::FETCH_RESOURCES        = "./fetch-resources.sh";
const std::string RunText::BUILD_IVY_PACK         = "./build-ivy-pack.sh";
const std::string RunText::BUILD_INDIGO_PACK      = "./build-indigo-pack.sh";
const std::string RunText::BUILD_TEX_PACK         = "./build-tex-pack.sh";
const std::string RunText::BUILD_MOCKINGBIRD_PACK = "./build-mockingbird-pack.sh";
const std::string RunText::BUILD_STRAW_PACK       = "./build-straw-pack.sh";
const std::string RunText::BUILD_BEADS_PACK       = "./build-beads-pack.sh";
const std::string RunText::BUILD_SHAZAM_PACK      = "./build-shazam-pack.sh";
const std::string RunText::BUILD_POPLAR_PACK      = "./build-poplar-pack.sh";
const std::string RunText::BUILD_BOUNCE_PACK      = "./build-bounce-pack.sh";
const std::string RunText::BUILD_WOPR_PACK        = "./build-wopr-pack.sh";

std::string RunText::fileOf(const std::string& path) {
  return path.substr(path.rfind('/') + 1);
}

std::string RunText::scriptFor(const std::string& pack) {
  if (fileOf(pack) == IVY_PACK) {
    return BUILD_IVY_PACK;
  }
  if (fileOf(pack) == INDIGO_PACK) {
    return BUILD_INDIGO_PACK;
  }
  if (fileOf(pack) == TEX_PACK) {
    return BUILD_TEX_PACK;
  }
  if (fileOf(pack) == MOCKINGBIRD_PACK) {
    return BUILD_MOCKINGBIRD_PACK;
  }
  if (fileOf(pack) == STRAW_PACK) {
    return BUILD_STRAW_PACK;
  }
  if (fileOf(pack) == BEADS_PACK) {
    return BUILD_BEADS_PACK;
  }
  if (fileOf(pack) == SHAZAM_PACK) {
    return BUILD_SHAZAM_PACK;
  }
  if (fileOf(pack) == POPLAR_PACK) {
    return BUILD_POPLAR_PACK;
  }
  if (fileOf(pack) == BOUNCE_PACK) {
    return BUILD_BOUNCE_PACK;
  }
  return fileOf(pack) == WOPR_PACK ? BUILD_WOPR_PACK : FETCH_RESOURCES;
}

bool RunText::makesOneOf(const std::string& script, const std::vector<std::string>& packs) {
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    if (scriptFor(packs[SharedConversions::toIndex(index)]) == script) {
      return true;
    }
  }
  return false;
}

std::string RunText::withScript(const std::string& scripts, const std::string& script, const std::vector<std::string>& packs) {
  if (!makesOneOf(script, packs)) {
    return scripts;
  }
  return scripts.empty() ? script : scripts + ", then " + script;
}

std::string RunText::scriptsFor(const std::vector<std::string>& packs) {
  const std::string fetch       = withScript("", FETCH_RESOURCES, packs);
  const std::string ivy         = withScript(fetch, BUILD_IVY_PACK, packs);
  const std::string indigo      = withScript(ivy, BUILD_INDIGO_PACK, packs);
  const std::string tex         = withScript(indigo, BUILD_TEX_PACK, packs);
  const std::string mockingbird = withScript(tex, BUILD_MOCKINGBIRD_PACK, packs);
  const std::string straw       = withScript(mockingbird, BUILD_STRAW_PACK, packs);
  const std::string beads       = withScript(straw, BUILD_BEADS_PACK, packs);
  const std::string shazam      = withScript(beads, BUILD_SHAZAM_PACK, packs);
  const std::string poplar      = withScript(shazam, BUILD_POPLAR_PACK, packs);
  const std::string bounce      = withScript(poplar, BUILD_BOUNCE_PACK, packs);
  return withScript(bounce, BUILD_WOPR_PACK, packs);
}

std::string RunText::namesOf(const std::vector<std::string>& packs) {
  std::string files = "";
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    files += (index == 0 ? "" : ", ") + fileOf(packs[SharedConversions::toIndex(index)]);
  }
  return files;
}

std::string RunText::builtWithout(const std::vector<std::string>& packs) {
  return "the app was built without " + namesOf(packs);
}

std::string RunText::missingPacks(const std::vector<std::string>& packs) {
  return "The app was built without " + namesOf(packs) + ".\n\nRun " + scriptsFor(packs) + " and, when it ends, build the app again.";
}

std::string RunText::notInTheApp(const std::vector<std::string>& packs) {
  return "Not in the app: " + scriptsFor(packs) + ", then build again";
}

std::string RunText::notOnTheServer(const std::string& pack) {
  std::vector<std::string> packs;
  packs.push_back(pack);
  return "Run " + scriptsFor(packs) + " and then ./serve-wasm.sh again.";
}
