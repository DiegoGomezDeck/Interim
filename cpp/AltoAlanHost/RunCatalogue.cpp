#include "RunCatalogue.hpp"

#include "RunJSON.hpp"

#include <algorithm>
#include <exception>


static const std::string RUN_FILE_SUFFIX = ".json";
static const std::string LAUNCHER_INDEX  = "index.json";

RunCatalogue::RunCatalogue(const RunFolder* folder) :
  _runs(),
  _problems()
{
  try {
    addAll(folder, runFiles(folder));
  }
  catch (const std::exception& unlisted) {
    _problems.push_back(unlisted.what());
  }
}

void RunCatalogue::addAll(const RunFolder* folder, const std::vector<std::string>& fileNames) {
  for (size_t index = 0; index < fileNames.size(); index++) {
    add(folder, fileNames[index]);
  }
}

std::vector<std::string> RunCatalogue::runFiles(const RunFolder* folder) {
  const std::vector<std::string> fileNames = folder->fileNames();
  std::vector<std::string>       runs;
  for (size_t index = 0; index < fileNames.size(); index++) {
    if (isRunFile(fileNames[index])) {
      runs.push_back(fileNames[index]);
    }
  }
  std::sort(runs.begin(), runs.end());
  return runs;
}

bool RunCatalogue::isRunFile(const std::string& fileName) {
  const bool endsAsRun = fileName.size() > RUN_FILE_SUFFIX.size() &&
                         fileName.compare(fileName.size() - RUN_FILE_SUFFIX.size(), RUN_FILE_SUFFIX.size(), RUN_FILE_SUFFIX) == 0;
  return endsAsRun && fileName[0] != '.' && fileName != LAUNCHER_INDEX;
}

void RunCatalogue::add(const RunFolder* folder, const std::string& fileName) {
  try {
    _runs.push_back(RunJSON::read(fileName, folder->text(fileName)));
  }
  catch (const std::exception& unreadable) {
    _problems.push_back(unreadable.what());
  }
}

int RunCatalogue::size() const {
  return (int) _runs.size();
}

const Run& RunCatalogue::run(int index) const {
  return _runs.at((size_t) index);
}

const std::vector<std::string>& RunCatalogue::problems() const {
  return _problems;
}
