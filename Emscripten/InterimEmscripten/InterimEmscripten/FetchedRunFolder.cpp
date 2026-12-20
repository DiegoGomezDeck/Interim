#include "FetchedRunFolder.hpp"

#include <stdexcept>


FetchedRunFolder::FetchedRunFolder() :
  _fileNames(),
  _texts()
{
}

void FetchedRunFolder::add(const std::string& fileName, const std::string& text) {
  _fileNames.push_back(fileName);
  _texts[fileName] = text;
}

std::vector<std::string> FetchedRunFolder::fileNames() const {
  return _fileNames;
}

std::string FetchedRunFolder::text(const std::string& fileName) const {
  if (_texts.count(fileName) == 0) {
    throw std::runtime_error("no run file " + fileName);
  }
  return _texts.at(fileName);
}
