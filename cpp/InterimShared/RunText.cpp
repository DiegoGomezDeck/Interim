#include "RunText.hpp"

#include "SharedConversions.hpp"


const std::string RunText::SEPARATOR = " · ";

std::string RunText::details(const Run& run) {
  const std::string drive1 = run.hasDrive1() ? SEPARATOR + pack(1, run.drive1()) : "";
  return run.systemName() + SEPARATOR + run.controlRAM() + " control RAM" + SEPARATOR + pack(0, run.drive0()) + drive1;
}

std::string RunText::pack(int unit, const std::string& path) {
  const std::string file = path.empty() ? "none" : fileOf(path);
  return "drive " + std::to_string(unit) + ": " + file;
}

std::string RunText::fileOf(const std::string& path) {
  return path.substr(path.rfind('/') + 1);
}

std::string RunText::missingPacks(const std::vector<std::string>& packs) {
  std::string files = "";
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    files += (index == 0 ? "" : ", ") + fileOf(packs[SharedConversions::toIndex(index)]);
  }
  return "The app was built without " + files + ".\n\nRun ./fetch-resources.sh and, when it ends, build the app again.";
}
