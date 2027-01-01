#import "NamePlate.h"

#import "RoomPalette.h"

static const CGFloat CORNER      = 4;
static const CGFloat PACK_CORNER = 1;
static const CGFloat PADDING     = 5;
static const CGFloat HEIGHT      = 16;
static const CGFloat NAME_SIZE   = 12;

@implementation NamePlate

+ (void)drawName:(NSString*)name at:(CGPoint)leftMiddle {
  const CGFloat width = [name sizeWithAttributes:[self attributesOf:NAME_SIZE color:UIColor.whiteColor]].width + 2 * PADDING;
  [self drawName:name size:NAME_SIZE centredIn:CGRectMake(leftMiddle.x, leftMiddle.y - HEIGHT / 2, width, HEIGHT)];
}

+ (void)drawName:(NSString*)name size:(CGFloat)size centredIn:(CGRect)place {
  const CGFloat width = [name sizeWithAttributes:[self attributesOf:size color:UIColor.whiteColor]].width + 2 * PADDING;
  [RoomPalette.unfocusedTitle setFill];
  [[UIBezierPath bezierPathWithRoundedRect:CGRectMake(CGRectGetMidX(place) - width / 2, CGRectGetMinY(place), width, CGRectGetHeight(place)) cornerRadius:CORNER] fill];
  [self writeName:name size:size color:UIColor.whiteColor centredIn:place];
}

+ (void)drawPack:(NSString*)pack size:(CGFloat)size centredIn:(CGRect)place {
  [UIColor.whiteColor setFill];
  [[UIBezierPath bezierPathWithRoundedRect:place cornerRadius:PACK_CORNER] fill];
  [self writeName:pack size:size color:UIColor.blackColor centredIn:place];
}

+ (void)writeName:(NSString*)name size:(CGFloat)size color:(UIColor*)color centredIn:(CGRect)place {
  NSDictionary* attributes = [self attributesOf:size color:color];
  const CGSize  written    = [name sizeWithAttributes:attributes];
  [name drawAtPoint:CGPointMake(CGRectGetMidX(place) - written.width / 2, CGRectGetMidY(place) - written.height / 2) withAttributes:attributes];
}

+ (NSDictionary*)attributesOf:(CGFloat)size color:(UIColor*)color {
  return @{ NSFontAttributeName : [UIFont systemFontOfSize:size weight:UIFontWeightSemibold], NSForegroundColorAttributeName : color };
}

@end
