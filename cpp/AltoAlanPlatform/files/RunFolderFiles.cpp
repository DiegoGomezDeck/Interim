#include "RunFolderFiles.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


RunFolderFiles::RunFolderFiles(const std::string& folder) :
  _folder(folder)
{
}

std::vector<std::string> RunFolderFiles::fileNames() const {
  std::error_code unlisted;
  std::filesystem::directory_iterator entries(_folder, unlisted);
  if (unlisted) {
    throw std::runtime_error("no run folder " + _folder);
  }
  std::vector<std::string> names;
  for (const std::filesystem::directory_entry& entry : entries) {
    if (entry.is_regular_file()) {
      names.push_back(entry.path().filename().string());
    }
  }
  return names;
}

std::string RunFolderFiles::text(const std::string& fileName) const {
  const std::string path = _folder + "/" + fileName;
  std::ifstream     file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no run file " + path);
  }
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}
