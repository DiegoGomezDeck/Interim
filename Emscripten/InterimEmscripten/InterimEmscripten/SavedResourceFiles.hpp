#ifndef SavedResourceFiles_hpp
#define SavedResourceFiles_hpp

#include "ResourceFiles.hpp"

#include <set>
#include <string>
#include <vector>


class SavedResourceFiles : public ResourceFiles {
private:
  std::set<std::string> _paths;

public:
  static const std::string RESTRICTED;

  explicit SavedResourceFiles(const std::vector<std::string>& listed);

  bool exists(const std::string& path) const override;

};


#endif
