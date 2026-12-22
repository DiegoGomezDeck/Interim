#import "RunBackground.h"

#include "BackgroundColor.hpp"
#include "Run.hpp"

static const CGFloat FULL_COMPONENT = 255;

@implementation RunBackground

+ (UIColor*)colorOf:(const Run&)run {
  const BackgroundColor color(run.backgroundColor());
  return [UIColor colorWithRed:color.red() / FULL_COMPONENT green:color.green() / FULL_COMPONENT blue:color.blue() / FULL_COMPONENT alpha:1];
}

+ (UIBackgroundConfiguration*)rowConfigurationOf:(const Run&)run {
  UIBackgroundConfiguration* configuration = [UIBackgroundConfiguration listGroupedCellConfiguration];
  if (run.hasBackgroundColor()) {
    configuration.backgroundColor = [self colorOf:run];
  }
  return configuration;
}

+ (UIUserInterfaceStyle)rowStyleOf:(const Run&)run {
  if (!run.hasBackgroundColor()) {
    return UIUserInterfaceStyleUnspecified;
  }
  return BackgroundColor(run.backgroundColor()).isLight() ? UIUserInterfaceStyleLight : UIUserInterfaceStyleDark;
}

@end
