#ifndef InterimBundle_hpp
#define InterimBundle_hpp

#include "files/InstalledPROMs.hpp"

#include <string>


class InterimBundle {
private:
  static std::string folder(const std::string& name);

public:
  static std::string rootFolder();

  static std::string promFolder();

  static InstalledPROMs installedPROMs();

  static std::string runFolder();

  static std::string roomFolder();

  static std::string helpFolder();

  static std::string restrictedFolder();

};


#endif
