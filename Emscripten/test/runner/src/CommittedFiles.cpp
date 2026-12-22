#include "CommittedFiles.hpp"

#include "TestSite.hpp"

#include <algorithm>
#include <filesystem>


CommittedFiles::CommittedFiles(const std::string& folder) :
  _folder(folder)
{
}

std::vector<CommittedFiles::File> CommittedFiles::all() const {
  std::vector<std::string> files;
  for (const auto& entry : std::filesystem::directory_iterator(_folder)) {
    const std::string file = entry.path().filename().string();
    if (entry.path().extension() == ".json" && file != "index.json") {
      files.push_back(file);
    }
  }
  std::sort(files.begin(), files.end());
  std::vector<File> committed;
  for (const std::string& file : files) {
    const std::string text = TestSite::readFile(_folder + "/" + file);
    committed.push_back({ file, text, JSON::parse(text) });
  }
  return committed;
}

JSON CommittedFiles::named(const std::string& file) const {
  for (const File& run : all()) {
    if (run.file == file) {
      return run.json;
    }
  }
  return JSON();
}
