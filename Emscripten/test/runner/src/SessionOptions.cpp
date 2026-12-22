#include "SessionOptions.hpp"


SessionOptions::SessionOptions(const std::string& downloadFolder, const std::string& pageLoadStrategy) :
  _downloadFolder(downloadFolder),
  _pageLoadStrategy(pageLoadStrategy)
{
}

const std::string& SessionOptions::downloadFolder() const {
  return _downloadFolder;
}

const std::string& SessionOptions::pageLoadStrategy() const {
  return _pageLoadStrategy;
}
