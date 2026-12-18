#ifndef RunFolderFake_hpp
#define RunFolderFake_hpp

#include "RunFolder.hpp"

#include <map>
#include <stdexcept>
#include <string>
#include <vector>


class RunFolderFake : public RunFolder {
private:
  std::vector<std::string>           _fileNames;
  std::map<std::string, std::string> _texts;

public:
  RunFolderFake() :
    _fileNames(),
    _texts()
  {
  }

  void add(const std::string& fileName, const std::string& text) {
    _fileNames.push_back(fileName);
    _texts[fileName] = text;
  }

  void addUnreadable(const std::string& fileName) {
    _fileNames.push_back(fileName);
  }

  std::vector<std::string> fileNames() const override {
    return _fileNames;
  }

  std::string text(const std::string& fileName) const override {
    if (_texts.count(fileName) == 0) {
      throw std::runtime_error("no run file " + fileName);
    }
    return _texts.at(fileName);
  }

};


#endif
