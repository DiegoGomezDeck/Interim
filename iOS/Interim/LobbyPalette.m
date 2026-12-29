#import "LobbyPalette.h"

static const CGFloat FULL_COMPONENT = 255;
static const CGFloat PANEL_ALPHA    = 0.70;

@implementation LobbyPalette

+ (UIColor*)red:(int)red green:(int)green blue:(int)blue {
  return [UIColor colorWithRed:red / FULL_COMPONENT green:green / FULL_COMPONENT blue:blue / FULL_COMPONENT alpha:1];
}

+ (UIColor*)background {
  return [self red:0x12 green:0x14 blue:0x17];
}

+ (UIColor*)beige {
  return [self red:0xe6 green:0xdb blue:0xc0];
}

+ (UIColor*)panel {
  return [self.background colorWithAlphaComponent:PANEL_ALPHA];
}

+ (UIColor*)surface {
  return [self red:0x1b green:0x1e blue:0x23];
}

+ (UIColor*)highSurface {
  return [self red:0x23 green:0x27 blue:0x2e];
}

+ (UIColor*)border {
  return [self red:0x2e green:0x33 blue:0x3b];
}

+ (UIColor*)text {
  return [self red:0xe6 green:0xe8 blue:0xeb];
}

+ (UIColor*)secondaryText {
  return [self red:0xd0 green:0xd4 blue:0xda];
}

+ (UIColor*)muted {
  return [self red:0x9a green:0xa1 blue:0xab];
}

+ (UIColor*)accent {
  return [self red:0x8a green:0xb4 blue:0xff];
}

+ (UIColor*)danger {
  return [self red:0xff green:0x66 blue:0x66];
}

@end
