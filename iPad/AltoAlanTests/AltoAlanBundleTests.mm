#import "AltoAlanBundle.hpp"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"
#include "files/DiskPackFile.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/RunFolderFiles.hpp"

static const char* const ALTO_II_PROMS[]     = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM       = "ACSOURCE.NEW";
static const int         DIABLO_31_CYLINDERS = 203;
static const char* const XMSMALL_RUN         = "xmsmall.json";

@interface AltoAlanBundleTests : XCTestCase
@end

@implementation AltoAlanBundleTests

- (void)testHoldsTheAltoIIPROMsAndTheDispatchPROMInOneFolder {
  const PROMImageFiles proms(AltoAlanBundle::promFolder());
  for (const char* prom : ALTO_II_PROMS) {
    XCTAssertGreaterThan(proms.size(prom), 0, @"%s", prom);
  }
  XCTAssertGreaterThan(proms.size(DISPATCH_PROM), 0);
}

- (void)testHoldsXmsmallAsADiablo31Pack {
  const DiskPackFile pack(AltoAlanBundle::diskPath("xmsmall.dsk"));
  XCTAssertEqual(pack.cylinders(), DIABLO_31_CYLINDERS);
}

- (void)testHoldsTheWebsRunsAndReadsThemAllWithNoProblem {
  const RunFolderFiles folder(AltoAlanBundle::runFolder());
  const RunCatalogue   catalogue(&folder);
  XCTAssertGreaterThan(catalogue.size(), 0);
  XCTAssertEqual(catalogue.problems().size(), 0u, @"%s", catalogue.problems().empty() ? "" : catalogue.problems()[0].c_str());
}

- (void)testHoldsThePackOfTheXmsmallRunInItsRestrictedFolder {
  const RunFolderFiles     folder(AltoAlanBundle::runFolder());
  const RunCatalogue       catalogue(&folder);
  const LocalResourceFiles files;
  bool                     found = false;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (run.file() == XMSMALL_RUN) {
      found = true;
      XCTAssertTrue(run.isAvailableIn(AltoAlanBundle::restrictedFolder(), &files));
      XCTAssertEqual(DiskPackFile(run.drive0In(AltoAlanBundle::restrictedFolder())).cylinders(), DIABLO_31_CYLINDERS);
    }
  }
  XCTAssertTrue(found);
}

@end
