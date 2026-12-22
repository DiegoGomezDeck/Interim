#ifndef RestrictedPath_hpp
#define RestrictedPath_hpp

#include "ResourceFiles.hpp"

#include <string>


class RestrictedPath {
public:
  static std::string in(const std::string& folder, const std::string& relative);

  static bool isIn(const std::string& folder, const std::string& relative, const ResourceFiles* files);

};


#endif
