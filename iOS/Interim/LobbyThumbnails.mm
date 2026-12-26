#import "LobbyThumbnails.h"

#import "PageGeometry.hpp"

#import <CoreImage/CoreImage.h>

#include "lobby/CoveringPicture.hpp"
#include "lobby/LobbyCardShape.hpp"

static const NSUInteger MOST_KEPT = 60;

@implementation LobbyThumbnails {
  NSCache<NSString*, UIImage*>* _kept;
  CIContext*                    _blurring;
}

- (instancetype)init {
  self = [super init];
  if (self) {
    _kept            = [[NSCache alloc] init];
    _kept.countLimit = MOST_KEPT;
    _blurring        = [CIContext contextWithOptions:@{ kCIContextWorkingColorSpace : NSNull.null }];
  }
  return self;
}

- (UIImage*)thumbnailOf:(NSString*)path shape:(const LobbyCardShape&)shape {
  NSString* key  = [self keyOf:path shape:shape];
  UIImage*  kept = [_kept objectForKey:key];
  if (kept != nil) {
    return kept;
  }
  UIImage* screenshot = [UIImage imageWithContentsOfFile:path];
  if (screenshot == nil) {
    return nil;
  }
  UIImage* sharp     = [self cover:shape.thumbnailOf(PageGeometry::sizeOf(screenshot.size)) with:screenshot];
  UIImage* thumbnail = [self blur:sharp underThePanelOf:shape];
  [_kept setObject:thumbnail forKey:key];
  return thumbnail;
}

- (NSString*)keyOf:(NSString*)path shape:(const LobbyCardShape&)shape {
  NSString* place = NSStringFromCGRect(PageGeometry::cgRectOf(shape.thumbnailFrame()));
  NSString* panel = NSStringFromCGRect(PageGeometry::cgRectOf(shape.panelFrame()));
  return [[place stringByAppendingString:panel] stringByAppendingString:path];
}

- (UIImage*)blur:(UIImage*)sharp underThePanelOf:(const LobbyCardShape&)shape {
  const CGRect picture = CGRectMake(0, 0, sharp.size.width, sharp.size.height);
  const CGRect covered = CGRectIntersection(picture, PageGeometry::cgRectOf(shape.panelFrame()));
  if (CGRectIsEmpty(covered)) {
    return sharp;
  }
  UIImage* blurred = [self blur:sharp by:shape.panelBlur() in:covered];
  return [[[UIGraphicsImageRenderer alloc] initWithSize:picture.size format:[self format]] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [sharp drawInRect:picture];
    [blurred drawInRect:covered];
  }];
}

- (UIImage*)blur:(UIImage*)sharp by:(CGFloat)radius in:(CGRect)covered {
  const CGFloat scale   = sharp.scale;
  const CGRect  pixels  = CGRectMake(covered.origin.x * scale, (sharp.size.height - CGRectGetMaxY(covered)) * scale, covered.size.width * scale, covered.size.height * scale);
  CIImage*      blurred = [[[CIImage imageWithCGImage:sharp.CGImage] imageByClampingToExtent] imageByApplyingGaussianBlurWithSigma:radius * scale];
  CGImageRef    piece   = [_blurring createCGImage:blurred fromRect:pixels];
  UIImage*      image   = [UIImage imageWithCGImage:piece scale:scale orientation:UIImageOrientationUp];
  CGImageRelease(piece);
  return image;
}

- (UIGraphicsImageRendererFormat*)format {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.opaque         = YES;
  format.preferredRange = UIGraphicsImageRendererFormatRangeStandard;
  return format;
}

- (UIImage*)cover:(const PageSize&)size with:(UIImage*)screenshot {
  const CGRect place = PageGeometry::cgRectOf(PageRect(PagePoint(0, 0), size));
  const CGRect frame = PageGeometry::cgRectOf(CoveringPicture::frameIn(size, PageGeometry::sizeOf(screenshot.size)));
  return [[[UIGraphicsImageRenderer alloc] initWithSize:place.size format:[self format]] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    CGContextSetInterpolationQuality(context.CGContext, kCGInterpolationHigh);
    [screenshot drawInRect:frame];
  }];
}

@end
