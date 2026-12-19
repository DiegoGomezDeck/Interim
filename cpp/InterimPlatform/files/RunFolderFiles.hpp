#ifndef RunFolderFiles_hpp
#define RunFolderFiles_hpp

#include "RunFolder.hpp"

#include <string>
#include <vector>


class RunFolderFiles : public RunFolder {
private:
  const std::string _folder;

public:
  explicit RunFolderFiles(const std::string& folder);

  std::vector<std::string> fileNames() const override;

  std::string text(const std::string& fileName) const override;

};


#endif
