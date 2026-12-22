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

+ (BOOL)showsImageOf:(const Run&)run inFolder:(const std::string&)folder {
  return [self imageOf:run inFolder:folder] != nil;
}

+ (UIColor*)pageColorOf:(const Run&)run inFolder:(const std::string&)folder {
  UIImage* image = [self isTiled:run] ? [self imageOf:run inFolder:folder] : nil;
  return image == nil ? [self colorOf:run] : [UIColor colorWithPatternImage:image];
}

+ (UIImageView*)imageViewOf:(const Run&)run inFolder:(const std::string&)folder {
  UIImage* image = [self isTiled:run] ? nil : [self imageOf:run inFolder:folder];
  if (image == nil) {
    return nil;
  }
  UIImageView* view     = [[UIImageView alloc] initWithImage:image];
  view.contentMode      = run.background().fit() == Background::FIT ? UIViewContentModeScaleAspectFit : UIViewContentModeScaleAspectFill;
  view.clipsToBounds    = YES;
  view.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
  return view;
}

+ (BOOL)isTiled:(const Run&)run {
  return run.background().fit() == Background::TILE;
}

+ (UIImage*)imageOf:(const Run&)run inFolder:(const std::string&)folder {
  if (!run.background().hasImage()) {
    return nil;
  }
  return [UIImage imageWithContentsOfFile:@((folder + "/" + run.background().image()).c_str())];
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
