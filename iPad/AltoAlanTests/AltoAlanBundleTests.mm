#import "AltoAlanBundle.hpp"

#import <XCTest/XCTest.h>

#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"

static const char* const ALTO_II_PROMS[]     = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3" };
static const char* const DISPATCH_PROM       = "ACSOURCE.NEW";
static const int         DIABLO_31_CYLINDERS = 203;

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

@end
