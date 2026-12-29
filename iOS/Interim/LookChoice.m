#import "LookChoice.h"

#import "DesktopDither.h"
#import "RoomPalette.h"

static const CGFloat MIDDLE_GRAY  = 0x80 / 255.0;
static const CGRect  SWATCH       = { { 0, 0 }, { 32, 28 } };
static const CGFloat RADIUS       = 7;
static const CGFloat EDGE         = 1;
static const CGFloat SHOWN_BORDER = 4;
static const CGFloat SLASH        = 2;

@implementation LookChoice

+ (NSArray<LookChoice*>*)backgroundsAtScale:(CGFloat)scale {
  return @[
    [self choiceNamed:@"Original" color:nil swatch:[self swatchOfTheOriginal]],
    [self backgroundNamed:@"Black" color:UIColor.blackColor],
    [self backgroundNamed:@"Gray" color:self.middleGray],
    [self backgroundNamed:@"White" color:UIColor.whiteColor],
    [self backgroundNamed:@"Beige" color:RoomPalette.beige],
    [self backgroundNamed:@"Dither" color:[DesktopDither colorAtScale:scale]]
  ];
}

+ (NSArray<LookChoice*>*)borders {
  return @[
    [self choiceNamed:@"None" color:nil swatch:[self swatchOfNoBorder]],
    [self borderNamed:@"Black" color:UIColor.blackColor],
    [self borderNamed:@"White" color:UIColor.whiteColor]
  ];
}

+ (NSArray<LookChoice*>*)altos {
  return @[
    [self altoNamed:@"Screen" housings:@[] paper:CGRectMake(9, 4, 14, 19)],
    [self altoNamed:@"With keyboard" housings:@[[NSValue valueWithCGRect:CGRectMake(10, 2, 12, 15)], [NSValue valueWithCGRect:CGRectMake(6, 18, 17, 6)], [NSValue valueWithCGRect:CGRectMake(25, 20, 3, 4)]] paper:CGRectMake(12, 4, 8, 10.5)],
    [self altoNamed:@"Whole Alto" housings:@[[NSValue valueWithCGRect:CGRectMake(11, 1, 9, 11)], [NSValue valueWithCGRect:CGRectMake(9, 13, 13, 3)], [NSValue valueWithCGRect:CGRectMake(8, 17, 15, 9.5)], [NSValue valueWithCGRect:CGRectMake(24, 13.5, 2.5, 3)]] paper:CGRectMake(12.5, 2.5, 6, 7.5)]
  ];
}

+ (instancetype)altoNamed:(NSString*)name housings:(NSArray<NSValue*>*)housings paper:(CGRect)paper {
  return [self choiceNamed:name color:nil swatch:[self swatchPainted:^{
    [self fill:SWATCH with:self.middleGray];
    for (NSValue* housing in housings) {
      [self fillAndEdge:housing.CGRectValue with:RoomPalette.beige];
    }
    [self fillAndEdge:paper with:UIColor.whiteColor];
  }]];
}

+ (UIColor*)middleGray {
  return [UIColor colorWithRed:MIDDLE_GRAY green:MIDDLE_GRAY blue:MIDDLE_GRAY alpha:1];
}

+ (instancetype)backgroundNamed:(NSString*)name color:(UIColor*)color {
  return [self choiceNamed:name color:color swatch:[self swatchPainted:^{
    [self fill:SWATCH with:color];
  }]];
}

+ (instancetype)borderNamed:(NSString*)name color:(UIColor*)color {
  return [self choiceNamed:name color:color swatch:[self swatchPainted:^{
    [self fill:SWATCH with:color];
    [self fill:CGRectInset(SWATCH, SHOWN_BORDER, SHOWN_BORDER) with:self.middleGray];
  }]];
}

+ (instancetype)choiceNamed:(NSString*)name color:(UIColor*)color swatch:(UIImage*)swatch {
  LookChoice* choice = [[self alloc] init];
  choice->_name   = name;
  choice->_color  = color;
  choice->_swatch = swatch;
  return choice;
}

+ (UIImage*)swatchOfTheOriginal {
  return [self swatchPainted:^{
    UIBezierPath* corner = [UIBezierPath bezierPath];
    [corner moveToPoint:CGPointMake(CGRectGetMaxX(SWATCH), 0)];
    [corner addLineToPoint:CGPointMake(CGRectGetMaxX(SWATCH), CGRectGetMaxY(SWATCH))];
    [corner addLineToPoint:CGPointMake(0, CGRectGetMaxY(SWATCH))];
    [corner closePath];
    [self fill:SWATCH with:self.middleGray];
    [RoomPalette.originalGround setFill];
    [corner fill];
  }];
}

+ (UIImage*)swatchOfNoBorder {
  return [self swatchPainted:^{
    UIBezierPath* slash = [UIBezierPath bezierPath];
    slash.lineWidth = SLASH;
    [slash moveToPoint:CGPointMake(CGRectGetMaxX(SWATCH), 0)];
    [slash addLineToPoint:CGPointMake(0, CGRectGetMaxY(SWATCH))];
    [RoomPalette.text setStroke];
    [slash stroke];
  }];
}

+ (UIImage*)swatchPainted:(void (^)(void))paint {
  UIImage* painted = [[[UIGraphicsImageRenderer alloc] initWithSize:SWATCH.size] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    UIBezierPath* edge = [UIBezierPath bezierPathWithRoundedRect:CGRectInset(SWATCH, EDGE / 2, EDGE / 2) cornerRadius:RADIUS];
    edge.lineWidth = EDGE;
    [edge addClip];
    paint();
    [RoomPalette.swatchEdge setStroke];
    [edge stroke];
  }];
  return [painted imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
}

+ (void)fillAndEdge:(CGRect)rect with:(UIColor*)color {
  [self fill:rect with:RoomPalette.schematicInk];
  [self fill:CGRectInset(rect, EDGE, EDGE) with:color];
}

+ (void)fill:(CGRect)rect with:(UIColor*)color {
  [color setFill];
  UIRectFill(rect);
}

@end
