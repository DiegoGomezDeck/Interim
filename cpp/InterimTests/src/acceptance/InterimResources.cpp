#include "InterimResources.hpp"

#include <cstdlib>
#include <filesystem>


std::string InterimResources::folder() {
  const char* overridden = std::getenv("INTERIM_RESOURCES");
  if (overridden != nullptr) {
    return overridden;
  }
  return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "resources").string();
}
