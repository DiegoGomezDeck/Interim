#import "RoomPalette.h"

static const CGFloat VEIL_ALPHA          = 0.65;
static const CGFloat HEADER_ALPHA        = 0.3;
static const CGFloat BUTTON_ALPHA        = 0.45;
static const CGFloat BUTTON_BORDER_ALPHA = 0.6;
static const CGFloat LINE_ALPHA          = 0.28;

@implementation RoomPalette

+ (UIColor*)colorOf:(int)rgb {
  return [self red:rgb >> 16 green:(rgb >> 8) & 0xff blue:rgb & 0xff];
}

+ (UIColor*)faint {
  return [self red:0x6b green:0x72 blue:0x7c];
}

+ (UIColor*)unfocusedTitle {
  return [self red:0x3a green:0x3f blue:0x4a];
}

+ (UIColor*)barGround {
  return [self red:0x4a green:0x4a blue:0x4a];
}

+ (UIColor*)unlitLamp {
  return [self red:0x2b green:0x30 blue:0x38];
}

+ (UIColor*)originalGround {
  return [self red:0xa9 green:0xb8 blue:0xc9];
}

+ (UIColor*)swatchEdge {
  return [self red:0x8b green:0x93 blue:0x9e];
}

+ (UIColor*)schematicInk {
  return self.background;
}

+ (UIColor*)veil {
  return [UIColor colorWithWhite:0 alpha:VEIL_ALPHA];
}

+ (UIColor*)header {
  return [UIColor colorWithWhite:0 alpha:HEADER_ALPHA];
}

+ (UIColor*)button {
  return [UIColor colorWithWhite:0 alpha:BUTTON_ALPHA];
}

+ (UIColor*)buttonBorder {
  return [UIColor colorWithWhite:1 alpha:BUTTON_BORDER_ALPHA];
}

+ (UIColor*)warning {
  return [self red:0xff green:0xd9 blue:0xa0];
}

+ (UIColor*)line {
  return [UIColor colorWithWhite:1 alpha:LINE_ALPHA];
}

@end
