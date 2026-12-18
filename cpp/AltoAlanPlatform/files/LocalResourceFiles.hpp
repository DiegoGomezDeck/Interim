#ifndef LocalResourceFiles_hpp
#define LocalResourceFiles_hpp

#include "ResourceFiles.hpp"

#include <string>


class LocalResourceFiles : public ResourceFiles {
public:
  bool exists(const std::string& path) const override;

};


#endif
