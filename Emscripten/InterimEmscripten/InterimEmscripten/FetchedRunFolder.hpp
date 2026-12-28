#ifndef FetchedRunFolder_hpp
#define FetchedRunFolder_hpp

#include "RunFolder.hpp"

#include <map>
#include <string>
#include <vector>


class FetchedRunFolder : public RunFolder {
private:
  std::vector<std::string>           _fileNames;
  std::map<std::string, std::string> _texts;

public:
  FetchedRunFolder();

  FetchedRunFolder(const std::vector<std::string>& fileNames, const std::vector<std::string>& texts);

  void add(const std::string& fileName, const std::string& text);

  std::vector<std::string> fileNames() const override;

  std::string text(const std::string& fileName) const override;

};


#endif
