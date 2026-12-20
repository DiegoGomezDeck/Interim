#ifndef ROMFolderPROMs_hpp
#define ROMFolderPROMs_hpp

#include "cpu/PROMImages.hpp"
#include "files/PROMImageFiles.hpp"

#include <string>


class ROMFolderPROMs : public PROMImages {
private:
  const std::string    _systemFolder;
  const PROMImageFiles _system;
  const PROMImageFiles _shared;

  const PROMImageFiles& filesOf(const std::string& prom) const;

public:
  ROMFolderPROMs(const std::string& romFolder, const std::string& systemFolder);

  int size(const std::string& prom) const override;

  unsigned int read(const std::string& prom, int address) const override;

};


#endif
