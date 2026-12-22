#include "doctest.h"

#include "Resources.hpp"
#include "TemporaryFolder.hpp"

#include <cstdio>
#include <string>


namespace {
  void addAltoIIPROMsAndXMSMALL(const TemporaryFolder& resources) {
    resources.makeFolder("restricted/contralto2/ROM/AltoII");
    resources.makeFolder("restricted/contralto2/Disks");
    for (const std::string& prom : { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3" }) {
      resources.write("restricted/contralto2/ROM/AltoII/" + prom, "prom");
    }
    resources.write("restricted/contralto2/ROM/ACSOURCE.NEW", "prom");
    resources.write("restricted/contralto2/ROM/ACSOURCE.OLD", "prom");
    resources.write("restricted/contralto2/Disks/xmsmall.dsk", "pack");
  }
}

TEST_CASE("Resources has what boots xmsmall.dsk only with the 12 Alto II XM PROMs, both dispatch PROMs and xmsmall.dsk") {
  const TemporaryFolder resources;
  CHECK_FALSE(Resources(resources.path()).bootXMSMALL());
  addAltoIIPROMsAndXMSMALL(resources);
  CHECK(Resources(resources.path()).bootXMSMALL());
  std::remove(resources.file("restricted/contralto2/ROM/ACSOURCE.OLD").c_str());
  CHECK_FALSE(Resources(resources.path()).bootXMSMALL());
}

TEST_CASE("Resources gives the files the unit tests fetch into their MEMFS relative to the resources, none when they are not all there") {
  const TemporaryFolder resources;
  CHECK(Resources(resources.path()).unitTestFiles().empty());
  addAltoIIPROMsAndXMSMALL(resources);
  const std::vector<std::string> files = Resources(resources.path()).unitTestFiles();
  CHECK(files.size() == 15);
  CHECK(files.front() == "restricted/contralto2/ROM/AltoII/U55");
  CHECK(files[12] == "restricted/contralto2/ROM/ACSOURCE.NEW");
  CHECK(files.back() == "restricted/contralto2/Disks/xmsmall.dsk");
}

TEST_CASE("Resources names the 36 Alto I PROMs, 00_23.BIN to 37_23.BIN in octal and C0_23.BIN to C3_23.BIN") {
  const std::vector<std::string> proms = Resources::ALTO_I_PROMS;
  CHECK(proms.size() == 36);
  CHECK(proms[0] == "00_23.BIN");
  CHECK(proms[8] == "10_23.BIN");
  CHECK(proms[31] == "37_23.BIN");
  CHECK(proms[35] == "C3_23.BIN");
}

TEST_CASE("Resources has what boots the Alto I with its 36 PROMs, ACSOURCE.NEW and music.dsk") {
  const TemporaryFolder resources;
  resources.makeFolder("restricted/contralto2/ROM/AltoI");
  resources.makeFolder("restricted/contralto2/Disks");
  for (const std::string& prom : Resources::ALTO_I_PROMS) {
    resources.write("restricted/contralto2/ROM/AltoI/" + prom, "prom");
  }
  resources.write("restricted/contralto2/ROM/ACSOURCE.NEW", "prom");
  CHECK_FALSE(Resources(resources.path()).bootTheAltoI());
  resources.write("restricted/contralto2/Disks/music.dsk", "pack");
  CHECK(Resources(resources.path()).bootTheAltoI());
}

TEST_CASE("Resources has what runs Spruce only with the Alto II XM PROMs, spruce-server.dsk and spruce-server.dsk300") {
  const TemporaryFolder resources;
  addAltoIIPROMsAndXMSMALL(resources);
  resources.makeFolder("restricted/disks/diablo/good");
  resources.makeFolder("restricted/disks/trident");
  resources.write("restricted/disks/diablo/good/spruce-server.dsk", "pack");
  CHECK_FALSE(Resources(resources.path()).runSpruce());
  resources.write("restricted/disks/trident/spruce-server.dsk300", "pack");
  CHECK(Resources(resources.path()).runSpruce());
  std::remove(resources.file("restricted/contralto2/ROM/AltoII/U55").c_str());
  CHECK_FALSE(Resources(resources.path()).runSpruce());
}
