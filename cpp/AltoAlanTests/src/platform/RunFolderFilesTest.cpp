#include "doctest.h"

#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>


static std::string temporaryFolder(const std::string& name) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / ("AltoAlanTests-" + name);
  std::filesystem::remove_all(folder);
  std::filesystem::create_directories(folder);
  return folder.string();
}

static void write(const std::string& folder, const std::string& fileName, const std::string& text) {
  std::ofstream file(std::filesystem::path(folder) / fileName, std::ios::binary);
  file << text;
}

TEST_CASE("RunFolderFiles names the files of its folder, not its subfolders") {
  const std::string folder = temporaryFolder("RunFolderFiles-names");
  write(folder, "games.json", "{}");
  write(folder, "index.json", "[]");
  std::filesystem::create_directories(std::filesystem::path(folder) / "screenshots");
  std::vector<std::string> fileNames = RunFolderFiles(folder).fileNames();
  std::sort(fileNames.begin(), fileNames.end());
  REQUIRE(fileNames.size() == 2);
  CHECK(fileNames[0] == "games.json");
  CHECK(fileNames[1] == "index.json");
}

TEST_CASE("RunFolderFiles reads the text of a file of its folder") {
  const std::string folder = temporaryFolder("RunFolderFiles-text");
  write(folder, "games.json", "{\"drive0\": null}\n");
  CHECK(RunFolderFiles(folder).text("games.json") == "{\"drive0\": null}\n");
}

TEST_CASE("RunFolderFiles refuses a file it does not have and a folder that is not there") {
  const std::string folder = temporaryFolder("RunFolderFiles-missing");
  CHECK_THROWS_WITH_AS(RunFolderFiles(folder).text("gone.json"), ("no run file " + folder + "/gone.json").c_str(), std::runtime_error);
  CHECK_THROWS_WITH_AS(RunFolderFiles(folder + "/runs").fileNames(), ("no run folder " + folder + "/runs").c_str(), std::runtime_error);
}

TEST_CASE("LocalResourceFiles tells whether a file is there") {
  const std::string folder = temporaryFolder("LocalResourceFiles");
  write(folder, "games.dsk", "pack");
  const LocalResourceFiles files;
  CHECK(files.exists(folder + "/games.dsk"));
  CHECK_FALSE(files.exists(folder + "/xmsmall.dsk"));
  CHECK_FALSE(files.exists(folder));
}
