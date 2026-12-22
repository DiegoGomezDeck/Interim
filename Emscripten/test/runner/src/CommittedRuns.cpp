#include "CommittedRuns.hpp"

#include "TestSite.hpp"

#include <algorithm>
#include <filesystem>


CommittedRuns::CommittedRuns(const std::string& folder) :
  _folder(folder)
{
}

std::vector<CommittedRuns::Run> CommittedRuns::all() const {
  std::vector<std::string> files;
  for (const auto& entry : std::filesystem::directory_iterator(_folder)) {
    const std::string file = entry.path().filename().string();
    if (entry.path().extension() == ".json" && file != "index.json") {
      files.push_back(file);
    }
  }
  std::sort(files.begin(), files.end());
  std::vector<Run> runs;
  for (const std::string& file : files) {
    const std::string text = TestSite::readFile(_folder + "/" + file);
    runs.push_back({ file, text, JSON::parse(text) });
  }
  return runs;
}

JSON CommittedRuns::named(const std::string& file) const {
  for (const Run& run : all()) {
    if (run.file == file) {
      return run.run;
    }
  }
  return JSON();
}
