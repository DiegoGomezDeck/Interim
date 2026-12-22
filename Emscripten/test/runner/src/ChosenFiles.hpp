#ifndef ChosenFiles_hpp
#define ChosenFiles_hpp

#include "TemporaryFolder.hpp"

#include <string>


class ChosenFiles {
private:
  TemporaryFolder _folder;
  mutable int     _count;

public:
  ChosenFiles();

  std::string copyOf(const std::string& file) const;

};


#endif
