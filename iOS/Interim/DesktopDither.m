#import "DesktopDither.h"

static const CGRect TILE         = {{0, 0}, {2, 2}};
static const CGRect FIRST_BLACK  = {{0, 0}, {1, 1}};
static const CGRect SECOND_BLACK = {{1, 1}, {1, 1}};

static const CGFloat GRAY_WITH_HALF_THE_LIGHT = 0xbc / 255.0;

@implementation DesktopDither

+ (UIImage*)tileAtScale:(CGFloat)scale {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.scale          = scale;
  format.opaque         = YES;
  format.preferredRange = UIGraphicsImageRendererFormatRangeStandard;
  return [[[UIGraphicsImageRenderer alloc] initWithSize:TILE.size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [UIColor.whiteColor setFill];
    [context fillRect:TILE];
    [UIColor.blackColor setFill];
    [context fillRect:FIRST_BLACK];
    [context fillRect:SECOND_BLACK];
  }];
}

+ (UIColor*)colorAtScale:(CGFloat)scale {
  return [UIColor colorWithPatternImage:[self tileAtScale:scale]];
}

+ (UIColor*)flatGray {
  return [UIColor colorWithRed:GRAY_WITH_HALF_THE_LIGHT green:GRAY_WITH_HALF_THE_LIGHT blue:GRAY_WITH_HALF_THE_LIGHT alpha:1];
}

@end
