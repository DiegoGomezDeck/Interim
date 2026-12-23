#include "SavedResourceFiles.hpp"

#include "RestrictedPath.hpp"


const std::string SavedResourceFiles::RESTRICTED = "restricted";

SavedResourceFiles::SavedResourceFiles(const std::vector<std::string>& listed) {
  for (const std::string& file : listed) {
    _paths.insert(RestrictedPath::in(RESTRICTED, file));
  }
}

bool SavedResourceFiles::exists(const std::string& path) const {
  return _paths.count(path) > 0;
}
