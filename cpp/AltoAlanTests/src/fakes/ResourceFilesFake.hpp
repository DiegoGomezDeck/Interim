#ifndef ResourceFilesFake_hpp
#define ResourceFilesFake_hpp

#include "ResourceFiles.hpp"

#include <set>
#include <string>


class ResourceFilesFake : public ResourceFiles {
private:
  std::set<std::string> _paths;

public:
  ResourceFilesFake() :
    _paths()
  {
  }

  void add(const std::string& path) {
    _paths.insert(path);
  }

  bool exists(const std::string& path) const override {
    return _paths.count(path) > 0;
  }

};


#endif
