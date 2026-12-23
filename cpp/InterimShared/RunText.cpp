#include "RunText.hpp"

#include "SharedConversions.hpp"


const std::string RunText::IVY_PACK        = "ivy.dsk300";
const std::string RunText::FETCH_RESOURCES = "./fetch-resources.sh";
const std::string RunText::BUILD_IVY_PACK  = "./build-ivy-pack.sh";

std::vector<std::string> RunText::details(const Run& run) {
  std::vector<std::string> details;
  details.push_back(run.systemName());
  details.push_back(run.controlRAM() + " control RAM");
  details.push_back(pack(0, run.drive0()));
  if (run.hasDrive1()) {
    details.push_back(pack(1, run.drive1()));
  }
  return details;
}

std::string RunText::pack(int unit, const std::string& path) {
  const std::string file = path.empty() ? "none" : fileOf(path);
  return "drive " + std::to_string(unit) + ": " + file;
}

std::string RunText::fileOf(const std::string& path) {
  return path.substr(path.rfind('/') + 1);
}

std::string RunText::scriptsFor(const std::vector<std::string>& packs) {
  bool isIvyMissing     = false;
  bool isAnotherMissing = false;
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    const bool isIvy = fileOf(packs[SharedConversions::toIndex(index)]) == IVY_PACK;
    isIvyMissing     = isIvyMissing || isIvy;
    isAnotherMissing = isAnotherMissing || !isIvy;
  }
  if (isIvyMissing && isAnotherMissing) {
    return FETCH_RESOURCES + ", then " + BUILD_IVY_PACK;
  }
  return isIvyMissing ? BUILD_IVY_PACK : FETCH_RESOURCES;
}

std::string RunText::missingPacks(const std::vector<std::string>& packs) {
  std::string files = "";
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    files += (index == 0 ? "" : ", ") + fileOf(packs[SharedConversions::toIndex(index)]);
  }
  return "The app was built without " + files + ".\n\nRun " + scriptsFor(packs) + " and, when it ends, build the app again.";
}

std::string RunText::notInTheApp(const std::vector<std::string>& packs) {
  return "Not in the app: " + scriptsFor(packs) + ", then build again";
}

std::string RunText::notOnTheServer(const std::string& pack) {
  std::vector<std::string> packs;
  packs.push_back(pack);
  return "Run " + scriptsFor(packs) + " and then ./serve-wasm.sh again.";
}
