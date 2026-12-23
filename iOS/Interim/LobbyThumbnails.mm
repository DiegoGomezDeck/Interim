#import "LobbyThumbnails.h"

#import "PageGeometry.hpp"

#include "lobby/CoveringPicture.hpp"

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

- (UIImage*)thumbnailOf:(NSString*)path size:(CGSize)size {
  NSString* key  = [NSStringFromCGSize(size) stringByAppendingString:path];
  UIImage*  kept = [_kept objectForKey:key];
  if (kept != nil) {
    return kept;
  }
  UIImage* screenshot = [UIImage imageWithContentsOfFile:path];
  if (screenshot == nil) {
    return nil;
  }
  UIImage* thumbnail = [self cover:size with:screenshot];
  [_kept setObject:thumbnail forKey:key];
  return thumbnail;
}

- (UIImage*)cover:(CGSize)size with:(UIImage*)screenshot {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.opaque         = YES;
  format.preferredRange = UIGraphicsImageRendererFormatRangeStandard;
  return [[[UIGraphicsImageRenderer alloc] initWithSize:size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    CGContextSetInterpolationQuality(context.CGContext, kCGInterpolationHigh);
    [screenshot drawInRect:PageGeometry::cgRectOf(CoveringPicture::frameIn(PageGeometry::sizeOf(size), PageGeometry::sizeOf(screenshot.size)))];
  }];
}

@end
