#import "SnapshotScreenImages.hpp"

#import "AltoScreenImage.hpp"

#include "display/FrameBuffer.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <exception>
#include <memory>

static const CGRect AREA = { { 0, 0 }, { 90, 120 } };

NSArray<UIImage*>* SnapshotScreenImages::of(const std::string& file) {
  NSMutableArray<UIImage*>* images = [NSMutableArray array];
  try {
    for (const std::unique_ptr<FrameBuffer>& frame : RoomSnapshot(file).screens()) {
      const FrameBufferScreen screen(frame.get());
      [images addObject:framed(AltoScreenImage(&screen).paint())];
    }
  }
  catch (const std::exception& refused) {
    [images removeAllObjects];
  }
  return images;
}

UIImage* SnapshotScreenImages::blank() {
  return framed(nil);
}

UIImage* SnapshotScreenImages::framed(UIImage* screen) {
  return [[[UIGraphicsImageRenderer alloc] initWithSize:AREA.size] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [UIColor.blackColor setFill];
    [context fillRect:AREA];
    CGContextSetInterpolationQuality(context.CGContext, kCGInterpolationHigh);
    [screen drawInRect:AREA];
    [UIColor.grayColor setStroke];
    [context strokeRect:AREA];
  }];
}
