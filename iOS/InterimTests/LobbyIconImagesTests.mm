#import "LobbyIconImages.h"

#import <XCTest/XCTest.h>

#include "RunTopic.hpp"

@interface LobbyIconImagesTests : XCTestCase
@end

@implementation LobbyIconImagesTests

- (void)testDrawsEachTopicWithAnImageOfItsOwn {
  NSMutableSet<NSData*>* drawings = [NSMutableSet set];
  for (const RunTopic& topic : RunTopic::all()) {
    UIImage* image = [LobbyIconImages imageOf:LobbyIcon::of(topic)];
    XCTAssertNotNil(image, @"%s", topic.name().c_str());
    [drawings addObject:UIImagePNGRepresentation(image) ?: [NSData data]];
  }
  XCTAssertEqual(drawings.count, RunTopic::all().size());
}

@end
