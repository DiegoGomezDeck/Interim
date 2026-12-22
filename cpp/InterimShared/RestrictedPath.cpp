#include "RestrictedPath.hpp"


std::string RestrictedPath::in(const std::string& folder, const std::string& relative) {
  if (relative.empty()) {
    return relative;
  }
  const bool endsWithSlash = !folder.empty() && folder.back() == '/';
  return folder + (endsWithSlash ? "" : "/") + relative;
}

bool RestrictedPath::isIn(const std::string& folder, const std::string& relative, const ResourceFiles* files) {
  return relative.empty() || files->exists(in(folder, relative));
}
