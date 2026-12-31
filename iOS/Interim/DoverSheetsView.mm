#import "DoverSheetsView.h"

#import "PageGeometry.hpp"
#import "PrintTrayView.h"
#import "RoomPalette.h"

static const int            PAPER         = 0xfffef9;
static const int            FOLDED        = 0xcfd3d9;
static const CGFloat        EDGE          = 1.2;
static const CGFloat        SHEET_EDGE    = 1;
static const NSUInteger     MOST_DIGITS   = 2;
static const CGFloat        NARROW_DIGITS = 0.7;
static const NSTimeInterval COMING_OUT    = 0.8;
static const CGFloat        FROM_RIGHT    = 1.15;
static const CGFloat        FROM_ABOVE    = 0.34;

@implementation DoverSheetsView {
  PrintTrayView*               _tray;
  NSString*                    _name;
  std::optional<PrintedSheets> _place;
  UIView*                      _box;
  CAShapeLayer*                _paper;
  CAShapeLayer*                _fold;
  UILabel*                     _count;
}

- (instancetype)initWithTray:(PrintTrayView*)tray name:(NSString*)name {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _tray                = tray;
    _name                = [name copy];
    _box                 = [[UIView alloc] initWithFrame:CGRectZero];
    _paper               = [DoverSheetsView pieceOf:PAPER];
    _fold                = [DoverSheetsView pieceOf:FOLDED];
    _count               = [[UILabel alloc] initWithFrame:CGRectZero];
    _openButton          = [UIButton buttonWithType:UIButtonTypeCustom];
    _box.clipsToBounds   = YES;
    _count.textAlignment = NSTextAlignmentCenter;
    _count.textColor     = RoomPalette.schematicInk;
    self.hidden          = YES;
    [_openButton addTarget:tray action:@selector(openPDF) forControlEvents:UIControlEventPrimaryActionTriggered];
    [self addSubview:_box];
    [self.layer addSublayer:_paper];
    [self.layer addSublayer:_fold];
    [self addSubview:_count];
    [self addSubview:_openButton];
    __weak DoverSheetsView* sheets = self;
    tray.sheetCameOut              = ^{
      [sheets sheetCameOut];
    };
  }
  return self;
}

+ (CAShapeLayer*)pieceOf:(int)color {
  CAShapeLayer* piece = [CAShapeLayer layer];
  piece.fillColor   = [RoomPalette colorOf:color].CGColor;
  piece.strokeColor = RoomPalette.schematicInk.CGColor;
  piece.lineWidth   = EDGE;
  piece.lineJoin    = kCALineJoinRound;
  return piece;
}

- (NSUInteger)piledCount {
  return _box.subviews.count;
}

- (NSString*)markText {
  return self.hidden ? nil : _count.text;
}

- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent*)event {
  return CGRectContainsPoint(_openButton.frame, point);
}

- (void)placeSheets:(const std::optional<PrintedSheets>&)place {
  if (place == _place) {
    return;
  }
  _place = place;
  [self showTheSheets];
}

- (void)sheetCameOut {
  [self showTheSheets];
  if (!UIAccessibilityIsReduceMotionEnabled()) {
    [self bringOut:_box.subviews.lastObject];
  }
}

- (void)bringOut:(UIView*)sheet {
  sheet.transform = CGAffineTransformMakeTranslation(sheet.bounds.size.width * FROM_RIGHT, -sheet.bounds.size.height * FROM_ABOVE);
  [UIView animateWithDuration:COMING_OUT delay:0 options:UIViewAnimationOptionCurveEaseOut animations:^{
    sheet.transform = CGAffineTransformIdentity;
  } completion:nil];
}

- (void)showTheSheets {
  NSArray<UIImage*>* printed = _tray.printedImages;
  self.hidden = !_place.has_value() || printed.count == 0;
  [_box.subviews makeObjectsPerformSelector:@selector(removeFromSuperview)];
  if (self.hidden) {
    return;
  }
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  [self pile:printed];
  [self markWith:printed.count];
  [CATransaction commit];
  _openButton.frame              = PageGeometry::cgRectOf(_place->button());
  _openButton.accessibilityLabel = [NSString stringWithFormat:@"Open the %@ printed by %@", printed.count == 1 ? @"sheet" : _tray.countText, _name];
}

- (void)pile:(NSArray<UIImage*>*)printed {
  const std::vector<PageRect> pile  = _place->piled((int) printed.count);
  const NSUInteger            under = printed.count - pile.size();
  _box.frame = PageGeometry::cgRectOf(_place->box());
  for (size_t index = 0; index < pile.size(); index++) {
    UIImageView* sheet = [[UIImageView alloc] initWithImage:printed[under + index]];
    sheet.frame             = CGRectOffset(PageGeometry::cgRectOf(pile[index]), -_box.frame.origin.x, -_box.frame.origin.y);
    sheet.layer.borderWidth = SHEET_EDGE;
    sheet.layer.borderColor = RoomPalette.schematicInk.CGColor;
    [_box addSubview:sheet];
  }
}

- (void)markWith:(NSUInteger)sheets {
  const CGRect  mark   = PageGeometry::cgRectOf(_place->mark());
  const CGFloat fold   = mark.size.width * PrintedSheets::FOLD;
  const CGFloat right  = CGRectGetMaxX(mark);
  const CGFloat top    = CGRectGetMinY(mark);
  UIBezierPath* paper  = [UIBezierPath bezierPath];
  UIBezierPath* folded = [UIBezierPath bezierPath];
  [paper moveToPoint:mark.origin];
  [paper addLineToPoint:CGPointMake(right - fold, top)];
  [paper addLineToPoint:CGPointMake(right, top + fold)];
  [paper addLineToPoint:CGPointMake(right, CGRectGetMaxY(mark))];
  [paper addLineToPoint:CGPointMake(CGRectGetMinX(mark), CGRectGetMaxY(mark))];
  [paper closePath];
  [folded moveToPoint:CGPointMake(right - fold, top)];
  [folded addLineToPoint:CGPointMake(right - fold, top + fold)];
  [folded addLineToPoint:CGPointMake(right, top + fold)];
  [folded closePath];
  _paper.path  = paper.CGPath;
  _fold.path   = folded.CGPath;
  _count.frame = mark;
  _count.text  = [NSString stringWithFormat:@"%lu", (unsigned long) sheets];
  _count.font  = [UIFont boldSystemFontOfSize:mark.size.width * PrintedSheets::DIGITS * (_count.text.length > MOST_DIGITS ? NARROW_DIGITS : 1)];
}

@end
