#import "LobbyThumbnails.h"

#import "PageGeometry.hpp"

#include "lobby/CoveringPicture.hpp"
#include "lobby/LobbyCardShape.hpp"

static const NSUInteger MOST_KEPT = 60;

@implementation LobbyThumbnails {
  NSCache<NSString*, UIImage*>* _kept;
}

- (instancetype)init {
  self = [super init];
  if (self) {
    _kept            = [[NSCache alloc] init];
    _kept.countLimit = MOST_KEPT;
  }
  return self;
}

- (UIImage*)thumbnailOf:(NSString*)path shape:(const LobbyCardShape&)shape {
  NSString* key  = [NSStringFromCGRect(PageGeometry::cgRectOf(shape.thumbnailFrame())) stringByAppendingString:path];
  UIImage*  kept = [_kept objectForKey:key];
  if (kept != nil) {
    return kept;
  }
  UIImage* screenshot = [UIImage imageWithContentsOfFile:path];
  if (screenshot == nil) {
    return nil;
  }
  UIImage* thumbnail = [self cover:shape.thumbnailOf(PageGeometry::sizeOf(screenshot.size)) with:screenshot];
  [_kept setObject:thumbnail forKey:key];
  return thumbnail;
}

- (UIImage*)cover:(const PageSize&)size with:(UIImage*)screenshot {
  const CGRect                   place  = PageGeometry::cgRectOf(PageRect(PagePoint(0, 0), size));
  const CGRect                   frame  = PageGeometry::cgRectOf(CoveringPicture::frameIn(size, PageGeometry::sizeOf(screenshot.size)));
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.opaque         = YES;
  format.preferredRange = UIGraphicsImageRendererFormatRangeStandard;
  return [[[UIGraphicsImageRenderer alloc] initWithSize:place.size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    CGContextSetInterpolationQuality(context.CGContext, kCGInterpolationHigh);
    [screenshot drawInRect:frame];
  }];
}

@end
