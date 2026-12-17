#include "AltoAlanResources.hpp"

#include <cstdlib>
#include <filesystem>


std::string AltoAlanResources::folder() {
  const char* overridden = std::getenv("ALTOALAN_RESOURCES");
  if (overridden != nullptr) {
    return overridden;
  }
  return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "resources").string();
}
