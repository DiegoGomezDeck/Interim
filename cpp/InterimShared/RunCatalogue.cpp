#include "RunCatalogue.hpp"

#include "RunJSON.hpp"
#include "SharedConversions.hpp"

#include <algorithm>
#include <exception>


const std::string RunCatalogue::RUN_FILE_SUFFIX = ".json";
const std::string RunCatalogue::LAUNCHER_INDEX  = "index.json";

RunCatalogue::RunCatalogue(const RunFolder* folder) :
  _runs(),
  _problems()
{
  try {
    addAll(folder, catalogueFiles(folder));
  }
  catch (const std::exception& unlisted) {
    _problems.push_back(unlisted.what());
  }
}

void RunCatalogue::addAll(const RunFolder* folder, const std::vector<std::string>& fileNames) {
  for (int index = 0; index < SharedConversions::toInt(fileNames.size()); index++) {
    add(folder, fileNames[SharedConversions::toIndex(index)]);
  }
}

std::vector<std::string> RunCatalogue::catalogueFiles(const RunFolder* folder) {
  const std::vector<std::string> fileNames = folder->fileNames();
  std::vector<std::string>       runs;
  for (int index = 0; index < SharedConversions::toInt(fileNames.size()); index++) {
    const std::string& fileName = fileNames[SharedConversions::toIndex(index)];
    if (isRunFile(fileName)) {
      runs.push_back(fileName);
    }
  }
#ifdef C_CODE
  std::sort(runs.begin(), runs.end());
#endif
#ifdef JAVA_CODE
  runs.sort(java.util.Comparator.comparing((final String fileName) -> fileName.getBytes(java.nio.charset.StandardCharsets.UTF_8), java.util.Arrays::compareUnsigned));
#endif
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
  return SharedConversions::toInt(_runs.size());
}

const Run& RunCatalogue::run(int index) const {
  return _runs.at(SharedConversions::toIndex(index));
}

bool RunCatalogue::hasFile(const std::string& file) const {
  return indexOfFile(file) < size();
}

const Run& RunCatalogue::runOfFile(const std::string& file) const {
  return run(indexOfFile(file));
}

int RunCatalogue::indexOfFile(const std::string& file) const {
  int index = 0;
  while (index < size() && run(index).file() != file) {
    index++;
  }
  return index;
}

const std::vector<std::string>& RunCatalogue::problems() const {
  return _problems;
}
