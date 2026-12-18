#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "files/DiskPackFile.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "listing/AltoFileListing.hpp"

#include <sstream>
#include <string>


static const bool WITHOUT_XMSMALL = !AltoIIDisks::present("xmsmall.dsk");
static const bool WITHOUT_GAMES   = !AltoIIDisks::present("games.dsk");

static std::string listingOf(const std::string& disk) {
  const DiskPackFile pack(AltoIIDisks::path(disk));
  std::ostringstream out;
  AltoFileListing::write(AltoFileSystem(&pack), out);
  return out.str();
}

TEST_CASE("AltoFileListing of the real packs: the tests run only when xmsmall.dsk and games.dsk are in resources/") {
  if (WITHOUT_XMSMALL || WITHOUT_GAMES) {
    MESSAGE("no xmsmall.dsk or games.dsk in " << AltoIIDisks::folder() << ": their listing tests are skipped (ALTOALAN_RESOURCES names another resources folder)");
  }
}

TEST_CASE("AltoFileListing lists the 12 files of xmsmall.dsk in SysDir's order, with the lengths and written times of a reading after aar.c (L. Stewart), whose lengths add the leader page's 512 bytes" * doctest::skip(WITHOUT_XMSMALL)) {
  CHECK(listingOf("xmsmall.dsk") ==
        "Com.cm,22,1901-01-01T00:00:14\n"
        "DiskDescriptor,642,1901-01-01T00:59:56\n"
        "Executive.Run,53174,1968-10-07T23:07:19\n"
        "Rem.Cm,0,1901-01-01T00:01:38\n"
        "Smalltalk.Sources.5.5k,701823,1919-02-24T02:35:48\n"
        "smalltalk.syms,7372,1919-02-24T02:36:50\n"
        "Sys.Boot,130560,1991-08-15T02:25:00\n"
        "SysDir,10000,1901-01-01T00:01:35\n"
        "SysFont.Al,2442,1968-10-07T23:05:02\n"
        "User.Cm,2659,1968-10-07T23:04:37\n"
        "xmsmall.boot,978432,1901-01-01T00:01:30\n"
        "Alto-File-System.st,0,1901-01-01T00:56:30\n");
}

TEST_CASE("AltoFileListing lists aclock.run first on games.dsk, written 15-Feb-88 16:22:13" * doctest::skip(WITHOUT_GAMES)) {
  const std::string firstLine = "aclock.run,12622,1988-02-15T16:22:13\n";
  CHECK(listingOf("games.dsk").substr(0, firstLine.size()) == firstLine);
}
