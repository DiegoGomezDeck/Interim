#import "SnapshotScreenImages.hpp"

#import "AltoScreenImage.hpp"

#include "display/FrameBuffer.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <memory>

static const CGRect AREA = { { 0, 0 }, { 90, 120 } };

NSArray<UIImage*>* SnapshotScreenImages::of(const RoomSnapshot& snapshot) {
  NSMutableArray<UIImage*>* images = [NSMutableArray array];
  for (const std::unique_ptr<FrameBuffer>& frame : snapshot.screens()) {
    const FrameBufferScreen screen(frame.get());
    [images addObject:framed(AltoScreenImage(&screen).paint())];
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
