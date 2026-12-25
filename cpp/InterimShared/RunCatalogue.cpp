#include "RunCatalogue.hpp"

#include "FlatJSONObject.hpp"
#include "NamedSnapshotsJSON.hpp"
#include "RunJSON.hpp"
#include "SharedConversions.hpp"

#include <algorithm>
#include <exception>


const std::string RunCatalogue::RUN_FILE_SUFFIX = ".json";
const std::string RunCatalogue::LAUNCHER_INDEX  = "index.json";

RunCatalogue::RunCatalogue(const RunFolder* folder) :
  _runs(),
  _rooms(),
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
    const std::string text = folder->text(fileName);
    const Run         run  = RunJSON::read(fileName, text);
    _rooms.push_back(roomOf(run, text));
    _runs.push_back(run);
  }
  catch (const std::exception& unreadable) {
    _problems.push_back(unreadable.what());
  }
}

Room RunCatalogue::roomOf(const Run& run, const std::string& text) {
  return Room(run).withSnapshots(NamedSnapshotsJSON::read(RunJSON::nameOf(run.file()), FlatJSONObject(text)));
}

int RunCatalogue::size() const {
  return SharedConversions::toInt(_runs.size());
}

const Run& RunCatalogue::run(int index) const {
  return _runs.at(SharedConversions::toIndex(index));
}

const Room& RunCatalogue::room(int index) const {
  return _rooms.at(SharedConversions::toIndex(index));
}

const std::vector<std::string>& RunCatalogue::problems() const {
  return _problems;
}
