#import <XCTest/XCTest.h>

#include <pthread.h>
#include <thread>

#import "FrameTimers_iOS.hpp"


@interface FrameTimers_iOSTests : XCTestCase

@end


@implementation FrameTimers_iOSTests

- (void)testTheThreadItRaisesHasThePriorityOfTheRoomsLanes {
  FrameTimers_iOS timers;
  qos_class_t     raised = QOS_CLASS_UNSPECIFIED;
  std::thread([&timers, &raised]() {
    timers.raiseThisThread();
    raised = qos_class_self();
  }).join();
  XCTAssertEqual(raised, QOS_CLASS_USER_INTERACTIVE);
}

@end
