#include "CommittedRuns.hpp"

#include <filesystem>


static std::filesystem::path resourcesFolder() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "resources";
}

std::string CommittedRuns::runFolder() {
  return (resourcesFolder() / "runs").string();
}

std::string CommittedRuns::roomFolder() {
  return (resourcesFolder() / "rooms").string();
}
