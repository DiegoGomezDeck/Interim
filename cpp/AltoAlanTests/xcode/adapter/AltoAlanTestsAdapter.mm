#import <XCTest/XCTest.h>

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#include "XCTestListener.hpp"


static XCTestCase* runningTestCase = nil;

void recordXCTestFailure(const std::string& file,
                         const int          line,
                         const std::string& description) {
  XCTSourceCodeLocation* location = [[XCTSourceCodeLocation alloc] initWithFilePath: @(file.c_str())
                                                                         lineNumber: line];
  XCTSourceCodeContext* context = [[XCTSourceCodeContext alloc] initWithLocation: location];
  XCTIssue* issue = [[XCTIssue alloc] initWithType: XCTIssueTypeAssertionFailure
                                compactDescription: @(description.c_str())
                               detailedDescription: nil
                                 sourceCodeContext: context
                                   associatedError: nil
                                       attachments: @[]];
  [runningTestCase recordIssue: issue];
}


@interface AltoAlanTests : XCTestCase
@end

@implementation AltoAlanTests

- (void)testAllAltoAlanTestCases {
  runningTestCase = self;

  doctest::Context context;
  const int result = context.run();

  runningTestCase = nil;

  XCTAssertEqual(result, 0, @"doctest failures: see the issues above and the console");
}

@end
