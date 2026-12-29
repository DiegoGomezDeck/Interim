#import "InterimBundle.hpp"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"
#include "files/DiskPackFile.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/HelpPage.hpp"
#include "room/RoomCatalogue.hpp"
#include "session/SystemName.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/OriginalPacks.hpp"

#include <string>

static const char* const ALTOS[]             = { "Alto I", "Alto II XM" };
static const int         DIABLO_31_CYLINDERS = 203;
static const char* const XMSMALL_RUN         = "xmsmall.json";
static const char* const FIRST_ROOM          = "network-battleship.json";

@interface InterimBundleTests : XCTestCase
@end

@implementation InterimBundleTests

- (void)testHoldsThePROMsOfBothAltosAndTheirDispatchPROMsInOneFolder {
  const PROMImageFiles proms(InterimBundle::promFolder());
  for (const char* alto : ALTOS) {
    const AltoSystem& system = SystemName::named(alto);
    for (int prom = 0; prom < system.proms(); prom++) {
      XCTAssertGreaterThan(proms.size(system.prom(prom)), 0, @"%s", system.prom(prom).c_str());
    }
    XCTAssertGreaterThan(proms.size(system.dispatchPROMChip().prom()), 0, @"%s", system.dispatchPROMChip().prom().c_str());
  }
}

- (void)testHoldsTheWebsRunsAndReadsThemAllWithNoProblem {
  const RunFolderFiles folder(InterimBundle::runFolder());
  const RunCatalogue   catalogue(&folder);
  XCTAssertGreaterThan(catalogue.size(), 0);
  XCTAssertEqual(catalogue.problems().size(), 0u, @"%s", catalogue.problems().empty() ? "" : catalogue.problems()[0].c_str());
}

- (void)testHoldsThePackOfTheXmsmallRunInItsRestrictedFolder {
  const RunFolderFiles     folder(InterimBundle::runFolder());
  const RunCatalogue       catalogue(&folder);
  const LocalResourceFiles files;
  bool                     found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == XMSMALL_RUN) {
      found = true;
      XCTAssertTrue(run.isAvailableIn(InterimBundle::restrictedFolder(), &files));
      XCTAssertEqual(DiskPackFile(run.drive0In(InterimBundle::restrictedFolder())).geometry().cylinders(), DIABLO_31_CYLINDERS);
    }
  }
  XCTAssertTrue(found);
}

- (void)testHoldsTheWebsRoomsAndReadsThemAllWithNoProblem {
  const RunFolderFiles roomFolder(InterimBundle::roomFolder());
  const RoomCatalogue  rooms(&roomFolder);
  XCTAssertGreaterThan(rooms.size(), 0);
  XCTAssertEqual(rooms.file(0), FIRST_ROOM);
  XCTAssertEqual(rooms.problems().size(), 0u, @"%s", rooms.problems().empty() ? "" : rooms.problems()[0].c_str());
}

- (void)testHoldsSnapshotsThatOpenInTheirRooms {
  const RunFolderFiles     roomFolder(InterimBundle::roomFolder());
  const RoomCatalogue      rooms(&roomFolder);
  const PROMImageFiles     proms(InterimBundle::promFolder());
  const LocalResourceFiles files;
  for (int index = 0; index < rooms.size(); index++) {
    OfferedSnapshots offered(rooms.room(index), InterimBundle::restrictedFolder(), OriginalPacks(InterimBundle::restrictedFolder()), &proms, &files);
    for (int snapshot = 0; snapshot < offered.size(); snapshot++) {
      XCTAssertTrue(offered.open(snapshot) != nullptr, @"%s: %s", rooms.file(index).c_str(), offered.refusal(snapshot).c_str());
    }
  }
}

- (void)testHoldsTheHelpOfEveryRoomAndRunAndTheStyleSheetOfItsPages {
  const RunFolderFiles help(InterimBundle::helpFolder());
  const RunFolderFiles roomFolder(InterimBundle::roomFolder());
  const RoomCatalogue  rooms(&roomFolder);
  for (int index = 0; index < rooms.size(); index++) {
    XCTAssertTrue(HelpPage(&help).of(rooms.room(index), "rooms/" + rooms.file(index)).find("<details>") != std::string::npos, @"%s", rooms.file(index).c_str());
  }
  const RunFolderFiles runFolder(InterimBundle::runFolder());
  const RunCatalogue   runs(&runFolder);
  for (int index = 0; index < runs.size(); index++) {
    XCTAssertTrue(HelpPage(&help).of(Room(runs.run(index)), "runs/" + runs.run(index).file()).find("<details>") != std::string::npos, @"%s", runs.run(index).file().c_str());
  }
  XCTAssertTrue(HelpPage(&help).usingInterim().find("<svg") != std::string::npos);
  XCTAssertTrue(HelpPage(&help).aboutInterim().find("<p class=\"version\">Version ") != std::string::npos);
  XCTAssertTrue([NSFileManager.defaultManager fileExistsAtPath:[NSString stringWithUTF8String:(InterimBundle::helpFolder() + "/icons/icon-192.png").c_str()]]);
  XCTAssertTrue(HelpPage(&help).about().find("https://en.wikipedia.org/wiki/Xerox_Alto") != std::string::npos);
  XCTAssertTrue(HelpPage(&help).about().find("screenshots/bravo.png") != std::string::npos);
  XCTAssertTrue([NSFileManager.defaultManager fileExistsAtPath:@((InterimBundle::rootFolder() + "/help/screenshots/bravo.png").c_str())]);
  XCTAssertFalse(help.text("interim.css").empty());
  XCTAssertFalse(help.text("pressed-buttons.js").empty());
}

- (void)testHoldsTheEncyclopediaWithItsPicturesAndItsStyleSheet {
  const RunFolderFiles help(InterimBundle::helpFolder());
  const std::string    pygmalion = HelpPage(&help).entry("pygmalion");
  XCTAssertTrue(HelpPage(&help).encyclopedia().find("encyclopedia.html?entry=pygmalion") != std::string::npos);
  XCTAssertTrue(pygmalion.find("<h1>Pygmalion</h1>") != std::string::npos);
  XCTAssertTrue(pygmalion.find("src=\"encyclopedia/pictures/720.png\"") != std::string::npos);
  XCTAssertTrue([NSFileManager.defaultManager fileExistsAtPath:[NSString stringWithUTF8String:(InterimBundle::helpFolder() + "/encyclopedia/pictures/720.png").c_str()]]);
  XCTAssertFalse(help.text("encyclopedia.css").empty());
}

@end
