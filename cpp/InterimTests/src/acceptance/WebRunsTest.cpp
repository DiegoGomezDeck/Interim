#include "doctest.h"

#include "RunCatalogue.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>
#include <set>
#include <string>


static std::string webRunFolder() {
  return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html" / "runs").string();
}

TEST_CASE("RunCatalogue reads every run the web launcher offers, with no problem") {
  const RunFolderFiles folder(webRunFolder());
  const RunCatalogue   catalogue(&folder);
  CHECK(catalogue.size() > 0);
  for (size_t index = 0; index < catalogue.problems().size(); index++) {
    FAIL_CHECK(catalogue.problems()[index]);
  }
}

static const std::string EXECUTIVE_HELP = "Executive: `?` lists the files and, as `Name.~`, its own commands; type a program name to run it; ESC completes a name, `?` after part of one lists the matches; `Type file`, `Copy new _ old`, `Rename old new`, `Delete file`.";

TEST_CASE("Every web run that boots into the Alto Executive ends its help with the Executive's commands (Executive User's Guide, version 11), and the runs that boot elsewhere do not: bravox boots straight into Bravo X, animation, animbkup and music boot the 1975 OS, whose command processor is the file command, with no Name.~ commands") {
  const std::set<std::string> elsewhere = {"bravox.json", "animation.json", "animbkup.json", "music.json"};
  const RunFolderFiles        folder(webRunFolder());
  const RunCatalogue          catalogue(&folder);
  size_t                      found     = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run&        run       = catalogue.run(index);
    const std::string help      = run.help();
    const bool        explained = help.size() >= EXECUTIVE_HELP.size() && help.compare(help.size() - EXECUTIVE_HELP.size(), EXECUTIVE_HELP.size(), EXECUTIVE_HELP) == 0;
    INFO(run.file() << ": " << help);
    if (elsewhere.count(run.file()) > 0) {
      found++;
      CHECK(help.find("`Name.~`") == std::string::npos);
    }
    else {
      CHECK(explained);
    }
  }
  CHECK(found == elsewhere.size());
}

TEST_CASE("RunCatalogue features some of the web's runs, not all, so the iOS app's list starts on a few") {
  const RunFolderFiles folder(webRunFolder());
  const RunCatalogue   catalogue(&folder);
  int                  featured = 0;
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.run(index).featured()) {
      featured++;
    }
  }
  CHECK(featured > 0);
  CHECK(featured < catalogue.size());
}

TEST_CASE("RunCatalogue reads the web's xmsmall run as the iOS app boots it: the Executive and Smalltalk-76 from xmsmall.dsk on the 1K control RAM") {
  const RunFolderFiles folder(webRunFolder());
  const RunCatalogue   catalogue(&folder);
  bool                 found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == "xmsmall.json") {
      found = true;
      CHECK(run.drive0() == "contralto2/Disks/xmsmall.dsk");
      CHECK(run.controlRAM() == "1K");
      CHECK(run.systemName() == "Alto II XM");
      CHECK_FALSE(run.hasDrive1());
    }
  }
  CHECK(found);
}
