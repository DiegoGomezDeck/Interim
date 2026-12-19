#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "files/DiskPackFile.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "listing/AltoFileListing.hpp"

#include <sstream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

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
    MESSAGE("no xmsmall.dsk or games.dsk in " << AltoIIDisks::folder() << ": their listing tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

TEST_CASE("AltoFileListing lists the 12 files of xmsmall.dsk in SysDir's order, with the lengths, created and written times of a reading after aar.c (L. Stewart), whose lengths add the leader page's 512 bytes" * doctest::skip(WITHOUT_XMSMALL)) {
  CHECK(listingOf("xmsmall.dsk") ==
        "Com.cm,22,1901-01-01T00:00:14Z,1901-01-01T00:00:14Z\n"
        "DiskDescriptor,642,1901-01-01T00:59:56Z,1901-01-01T00:59:56Z\n"
        "Executive.Run,53174,1988-06-13T02:21:13Z,1968-10-07T23:07:19Z\n"
        "Rem.Cm,0,1901-01-01T00:01:38Z,1901-01-01T00:01:38Z\n"
        "Smalltalk.Sources.5.5k,701823,1980-11-22T13:57:08Z,1919-02-24T02:35:48Z\n"
        "smalltalk.syms,7372,1980-11-20T14:57:00Z,1919-02-24T02:36:50Z\n"
        "Sys.Boot,130560,1991-08-15T02:25:00Z,1991-08-15T02:25:00Z\n"
        "SysDir,10000,1901-01-01T00:01:35Z,1901-01-01T00:01:35Z\n"
        "SysFont.Al,2442,1979-02-27T08:46:23Z,1968-10-07T23:05:02Z\n"
        "User.Cm,2659,1986-03-04T16:12:07Z,1968-10-07T23:04:37Z\n"
        "xmsmall.boot,978432,1901-01-01T00:01:30Z,1901-01-01T00:01:30Z\n"
        "Alto-File-System.st,0,1901-01-01T00:56:30Z,1901-01-01T00:56:30Z\n");
}

TEST_CASE("AltoFileListing lists aclock.run first on games.dsk, created 10-Feb-16 16:09:23 and written 15-Feb-88 16:22:13 GMT" * doctest::skip(WITHOUT_GAMES)) {
  const std::string firstLine = "aclock.run,12622,1916-02-10T16:09:23Z,1988-02-15T16:22:13Z\n";
  CHECK(listingOf("games.dsk").substr(0, firstLine.size()) == firstLine);
}

TEST_SUITE_END();
