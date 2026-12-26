#import "LookChoice.h"

#import "DesktopDither.h"

static const CGFloat MIDDLE_GRAY = 0x80 / 255.0;
static const CGRect  SWATCH      = { { 0, 0 }, { 24, 18 } };

@implementation LookChoice

+ (NSArray<LookChoice*>*)backgroundsAtScale:(CGFloat)scale {
  return @[
    [self choiceNamed:@"Room's" color:nil],
    [self choiceNamed:@"Black" color:UIColor.blackColor],
    [self choiceNamed:@"Gray" color:[UIColor colorWithRed:MIDDLE_GRAY green:MIDDLE_GRAY blue:MIDDLE_GRAY alpha:1]],
    [self choiceNamed:@"White" color:UIColor.whiteColor],
    [self choiceNamed:@"Dither" color:[DesktopDither colorAtScale:scale]]
  ];
}

+ (NSArray<LookChoice*>*)borders {
  return @[
    [self choiceNamed:@"None" color:nil],
    [self choiceNamed:@"Black" color:UIColor.blackColor],
    [self choiceNamed:@"White" color:UIColor.whiteColor]
  ];
}

+ (instancetype)choiceNamed:(NSString*)name color:(UIColor*)color {
  LookChoice* choice = [[self alloc] init];
  choice->_name  = name;
  choice->_color = color;
  return choice;
}

- (UIImage*)swatch {
  if (_color == nil) {
    return nil;
  }
  UIImage* painted = [[[UIGraphicsImageRenderer alloc] initWithSize:SWATCH.size] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [self->_color setFill];
    [context fillRect:SWATCH];
    [UIColor.grayColor setStroke];
    [context strokeRect:SWATCH];
  }];
  return [painted imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
}

@end
