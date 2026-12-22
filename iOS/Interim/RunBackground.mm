#import "RunBackground.h"

#include "Background.hpp"
#include "BackgroundColor.hpp"
#include "Run.hpp"

static const CGFloat FULL_COMPONENT = 255;

@implementation RunBackground

+ (UIColor*)colorOf:(const Run&)run {
  const BackgroundColor color(run.background().color());
  return [UIColor colorWithRed:color.red() / FULL_COMPONENT green:color.green() / FULL_COMPONENT blue:color.blue() / FULL_COMPONENT alpha:1];
}

+ (UIBackgroundConfiguration*)rowConfigurationOf:(const Run&)run {
  UIBackgroundConfiguration* configuration = [UIBackgroundConfiguration listGroupedCellConfiguration];
  if (run.background().hasColor()) {
    configuration.backgroundColor = [self colorOf:run];
  }
  return configuration;
}

+ (UIUserInterfaceStyle)rowStyleOf:(const Run&)run {
  if (!run.background().hasColor()) {
    return UIUserInterfaceStyleUnspecified;
  }
  return BackgroundColor(run.background().color()).isLight() ? UIUserInterfaceStyleLight : UIUserInterfaceStyleDark;
}

@end
