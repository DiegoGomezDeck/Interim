#include "doctest.h"

#include "Run.hpp"
#include "RunJSON.hpp"
#include "files/InstalledPROMs.hpp"
#include "platform/TemporaryFolder.hpp"

#include <filesystem>
#include <stdexcept>
#include <string>


static const std::string NO_RESTRICTED = "nowhere/restricted";

static std::string folderIn(const TemporaryFolder& folder, const std::string& name) {
  std::filesystem::create_directories(folder.file(name));
  return folder.file(name);
}

static Run runWith(const std::string& keys) {
  return RunJSON::read("x.json", "{" + keys + "\"drive0\": null}");
}

TEST_CASE("InstalledPROMs of a run with ROMs of its own are the images of its folder in the resources, all of them flat in it, with no restricted resources at all") {
  const TemporaryFolder resources;
  folderIn(resources, "roms/sieve");
  resources.write("roms/sieve/U55", "\x05");
  resources.write("roms/sieve/ACSOURCE.OLD", "\x07");
  const ROMFolderPROMs proms = InstalledPROMs::withContrAlto2sIn(resources.path(), NO_RESTRICTED).of(runWith("\"roms\": \"roms/sieve\", "));
  CHECK(proms.read("U55", 0) == 5u);
  CHECK(proms.read("ACSOURCE.OLD", 0) == 7u);
  CHECK_THROWS_WITH_AS(proms.size("U64"), ("no PROM image file " + resources.path() + "/roms/sieve/U64").c_str(), std::runtime_error);
}

TEST_CASE("InstalledPROMs of a run that names no ROMs are those of its system in ContrAlto 2's ROM folder of the restricted resources") {
  const TemporaryFolder restricted;
  folderIn(restricted, "contralto2/ROM/AltoII");
  folderIn(restricted, "contralto2/ROM/AltoI");
  restricted.write("contralto2/ROM/AltoII/C0", "\x02");
  restricted.write("contralto2/ROM/AltoI/C0", "\x01");
  const InstalledPROMs installed = InstalledPROMs::withContrAlto2sIn("nowhere", restricted.path());
  CHECK(installed.of(runWith("")).read("C0", 0) == 2u);
  CHECK(installed.of(runWith("\"system\": \"Alto I\", ")).read("C0", 0) == 1u);
}

TEST_CASE("InstalledPROMs of a run that names no ROMs are those of the one folder where a host has the images of every system") {
  const TemporaryFolder bundle;
  folderIn(bundle, "proms");
  bundle.write("proms/U55", "\x03");
  CHECK(InstalledPROMs(bundle.path(), bundle.file("proms")).of(runWith("")).read("U55", 0) == 3u);
}
