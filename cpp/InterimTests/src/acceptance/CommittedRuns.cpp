#include "CommittedRuns.hpp"

#include <filesystem>


static std::filesystem::path webFolder() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
}

std::string CommittedRuns::runFolder() {
  return (webFolder() / "runs").string();
}

std::string CommittedRuns::roomFolder() {
  return (webFolder() / "rooms").string();
}
