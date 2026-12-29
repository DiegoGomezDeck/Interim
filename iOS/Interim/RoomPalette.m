#import "RoomPalette.h"

static const CGFloat FULL_COMPONENT      = 255;
static const CGFloat VEIL_ALPHA          = 0.65;
static const CGFloat HEADER_ALPHA        = 0.3;
static const CGFloat BUTTON_ALPHA        = 0.45;
static const CGFloat BUTTON_BORDER_ALPHA = 0.6;
static const CGFloat LINE_ALPHA          = 0.28;

@implementation RoomPalette

+ (UIColor*)red:(int)red green:(int)green blue:(int)blue {
  return [UIColor colorWithRed:red / FULL_COMPONENT green:green / FULL_COMPONENT blue:blue / FULL_COMPONENT alpha:1];
}

+ (UIColor*)colorOf:(int)rgb {
  return [self red:rgb >> 16 green:(rgb >> 8) & 0xff blue:rgb & 0xff];
}

+ (UIColor*)background {
  return [self red:0x12 green:0x14 blue:0x17];
}

+ (UIColor*)surface {
  return [self red:0x1b green:0x1e blue:0x23];
}

+ (UIColor*)highSurface {
  return [self red:0x23 green:0x27 blue:0x2e];
}

+ (UIColor*)edge {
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

+ (UIColor*)faint {
  return [self red:0x6b green:0x72 blue:0x7c];
}

+ (UIColor*)accent {
  return [self red:0x8a green:0xb4 blue:0xff];
}

+ (UIColor*)danger {
  return [self red:0xff green:0x66 blue:0x66];
}

+ (UIColor*)beige {
  return [self red:0xe6 green:0xdb blue:0xc0];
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

+ (UIColor*)line {
  return [UIColor colorWithWhite:1 alpha:LINE_ALPHA];
}

@end
