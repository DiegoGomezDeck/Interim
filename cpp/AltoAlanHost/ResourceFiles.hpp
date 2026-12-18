#ifndef ResourceFiles_hpp
#define ResourceFiles_hpp

#include <string>


class ResourceFiles {
public:
  virtual ~ResourceFiles() {
  }

  virtual bool exists(const std::string& path) const = 0;

};


#endif
