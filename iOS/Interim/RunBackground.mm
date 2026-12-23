#import "RunBackground.h"

#import "LobbyPalette.h"

#include "Background.hpp"
#include "BackgroundColor.hpp"
#include "Run.hpp"

static const CGFloat FULL_COMPONENT = 255;

@implementation RunBackground

+ (UIColor*)colorOf:(const Run&)run {
  return [self colorIn:run.background()];
}

+ (UIColor*)colorIn:(const Background&)background {
  const BackgroundColor color(background.color());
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

+ (UIColor*)cardColorOf:(const Background&)background {
  return background.hasColor() ? [self colorIn:background] : LobbyPalette.surface;
}

+ (UIColor*)cardTextColorOf:(const Background&)background {
  return [self isLight:background] ? LobbyPalette.background : LobbyPalette.text;
}

+ (UIColor*)cardAccentColorOf:(const Background&)background {
  return [self isLight:background] ? LobbyPalette.background : LobbyPalette.accent;
}

+ (BOOL)isLight:(const Background&)background {
  return background.hasColor() && BackgroundColor(background.color()).isLight();
}

@end
