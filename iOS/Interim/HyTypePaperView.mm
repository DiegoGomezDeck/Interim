#import "HyTypePaperView.h"

#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "room/DrawingColors.hpp"

#include <algorithm>
#include <vector>

static const int     PAPER   = 0xfffef9;
static const int     INK     = 0x33363b;
static const CGFloat LINES   = 66;
static const CGFloat COLUMNS = 85;
static const CGFloat LETTER  = 0.7;
static const CGFloat EDGE    = 1;

@implementation HyTypePaperView {
  std::optional<TypingPlace> _place;
  std::vector<HyTypeStrike>  _strikes;
  CGMutablePathRef           _letters;
  double                     _across;
  double                     _down;
  BOOL                       _hasTyped;
  CALayer*                   _opening;
  CALayer*                   _sheet;
  CAShapeLayer*              _ink;
  CALayer*                   _slot;
  CALayer*                   _carriage;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _letters                    = CGPathCreateMutable();
    _opening                    = [CALayer layer];
    _sheet                      = [HyTypePaperView pieceOf:PAPER];
    _ink                        = [CAShapeLayer layer];
    _slot                       = [HyTypePaperView pieceOf:DrawingColors::CHARCOAL];
    _carriage                   = [HyTypePaperView pieceOf:DrawingColors::PACK];
    _opening.masksToBounds      = YES;
    _ink.fillColor              = [RoomPalette colorOf:INK].CGColor;
    self.hidden                 = YES;
    self.userInteractionEnabled = NO;
    [_opening addSublayer:_sheet];
    [_opening addSublayer:_ink];
    [self.layer addSublayer:_opening];
    [self.layer addSublayer:_slot];
    [self.layer addSublayer:_carriage];
  }
  return self;
}

- (void)dealloc {
  CGPathRelease(_letters);
}

+ (CALayer*)pieceOf:(int)color {
  CALayer* piece = [CALayer layer];
  piece.backgroundColor = [RoomPalette colorOf:color].CGColor;
  piece.borderColor     = RoomPalette.schematicInk.CGColor;
  piece.borderWidth     = EDGE;
  return piece;
}

- (NSUInteger)strikeCount {
  return _strikes.size();
}

- (CGRect)sheetFrame {
  return CGRectOffset(_sheet.frame, _opening.frame.origin.x, _opening.frame.origin.y);
}

- (CGRect)carriageFrame {
  return _carriage.frame;
}

- (void)placeAt:(const std::optional<TypingPlace>&)place {
  if (place == _place) {
    return;
  }
  _place = place;
  [self blank];
  [self strike:_strikes];
  [self show];
}

- (void)showWork:(const HyTypeWork&)work {
  if (work.hasNewSheet()) {
    _strikes.clear();
    [self blank];
  }
  _strikes.insert(_strikes.end(), work.strikes().begin(), work.strikes().end());
  _across   = work.across();
  _down     = work.down();
  _hasTyped = YES;
  [self strike:work.strikes()];
  [self show];
}

- (void)blank {
  CGPathRelease(_letters);
  _letters = CGPathCreateMutable();
}

- (void)strike:(const std::vector<HyTypeStrike>&)strikes {
  if (!_place.has_value()) {
    return;
  }
  const PageRect inked  = _place->inked();
  const CGFloat  line   = inked.height() / LINES;
  const CGFloat  column = inked.width() / COLUMNS;
  for (const HyTypeStrike& letter : strikes) {
    CGPathAddRect(_letters, NULL, CGRectMake(letter.across() * inked.width(), letter.down() * inked.height() - line * LETTER, column * LETTER, line * LETTER * LETTER));
  }
}

- (void)show {
  self.hidden = !_place.has_value() || !_hasTyped;
  if (self.hidden) {
    return;
  }
  const CGRect  opening = PageGeometry::cgRectOf(_place->opening());
  const CGFloat fed     = _down * _place->inked().height();
  const CGFloat along   = std::clamp(_across, 0.0, 1.0) * _place->travel();
  CGPathRef     inked   = CGPathCreateCopy(_letters);
  [CATransaction begin];
  [CATransaction setDisableActions:YES];
  _opening.frame  = opening;
  _sheet.frame    = CGRectOffset(PageGeometry::cgRectOf(_place->sheet()), -opening.origin.x, -opening.origin.y - fed);
  _ink.frame      = CGRectOffset(PageGeometry::cgRectOf(_place->inked()), -opening.origin.x, -opening.origin.y - fed);
  _ink.path       = inked;
  _slot.frame     = PageGeometry::cgRectOf(_place->slot());
  _carriage.frame = CGRectOffset(PageGeometry::cgRectOf(_place->carriage()), along, 0);
  [CATransaction commit];
  CGPathRelease(inked);
}

@end
