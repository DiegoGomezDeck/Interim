#import "LookChoiceSwatches.h"

#import "LookChoice.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/AppearanceLayout.hpp"

static const CGFloat LINE_WIDTH  = 1;
static const CGFloat NAME_SIZE   = 14;
static const CGFloat CHOSEN_SIZE = 12;
static const CGFloat RING_WIDTH  = 2;
static const CGFloat RING_GAP    = 2;
static const CGFloat RING_RADIUS = 11;

@implementation LookChoiceSwatches {
  NSString*             _title;
  NSArray<LookChoice*>* _choices;
  UIView*               _line;
  UILabel*              _name;
  UIView*               _ring;
}

- (instancetype)initWithTitle:(NSString*)title choices:(NSArray<LookChoice*>*)choices {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _title       = [title copy];
    _choices     = choices;
    _line        = [[UIView alloc] initWithFrame:CGRectZero];
    _name        = [[UILabel alloc] initWithFrame:CGRectZero];
    _chosenLabel = [[UILabel alloc] initWithFrame:CGRectZero];
    _ring        = [[UIView alloc] initWithFrame:CGRectZero];
    _swatches    = [self swatchesOfTheChoices];
    [self styleTheRow];
    for (UIView* piece in [@[_line, _name, _chosenLabel, _ring] arrayByAddingObjectsFromArray:_swatches]) {
      [self addSubview:piece];
    }
    [self chooseAt:0];
  }
  return self;
}

- (void)styleTheRow {
  _line.backgroundColor        = RoomPalette.line;
  _name.text                   = _title;
  _name.font                   = [UIFont systemFontOfSize:NAME_SIZE];
  _name.textColor              = UIColor.whiteColor;
  _chosenLabel.font            = [UIFont systemFontOfSize:CHOSEN_SIZE];
  _chosenLabel.textColor       = RoomPalette.secondaryText;
  _ring.layer.borderWidth      = RING_WIDTH;
  _ring.layer.borderColor      = RoomPalette.accent.CGColor;
  _ring.layer.cornerRadius     = RING_RADIUS;
  _ring.userInteractionEnabled = NO;
}

- (NSArray<UIButton*>*)swatchesOfTheChoices {
  NSMutableArray<UIButton*>* swatches = [NSMutableArray array];
  for (LookChoice* choice in _choices) {
    UIButton* swatch = [UIButton buttonWithType:UIButtonTypeCustom];
    swatch.tag                = (NSInteger) swatches.count;
    swatch.accessibilityLabel = [NSString stringWithFormat:@"%@: %@", _title, choice.name];
    [swatch setImage:choice.swatch forState:UIControlStateNormal];
    [swatch addTarget:self action:@selector(swatchTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
    [PressedLook follow:swatch];
    [swatches addObject:swatch];
  }
  return swatches;
}

- (void)swatchTapped:(UIButton*)swatch {
  [self chooseAt:(NSUInteger) swatch.tag];
}

- (void)chooseAt:(NSUInteger)index {
  _chosen           = _choices[index];
  _chosenLabel.text = _chosen.name;
  for (UIButton* swatch in _swatches) {
    swatch.selected = swatch == _swatches[index];
  }
  [self setNeedsLayout];
  [self sendActionsForControlEvents:UIControlEventValueChanged];
}

- (NSUInteger)chosenIndex {
  return [_choices indexOfObject:_chosen];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout(self.bounds.size.width);
  const CGRect           names  = PageGeometry::cgRectOf(layout.lookNameFrame());
  const CGFloat          middle = CGRectGetMidY(names);
  _line.frame        = CGRectMake(0, 0, self.bounds.size.width, LINE_WIDTH);
  _name.frame        = CGRectMake(names.origin.x, names.origin.y, names.size.width, middle - names.origin.y);
  _chosenLabel.frame = CGRectMake(names.origin.x, middle, names.size.width, CGRectGetMaxY(names) - middle);
  for (UIButton* swatch in _swatches) {
    swatch.frame = PageGeometry::cgRectOf(layout.swatchFrame((int) swatch.tag, (int) _swatches.count));
  }
  [self ringTheChosenOne];
}

- (void)ringTheChosenOne {
  const CGRect  swatch = _swatches[self.chosenIndex].frame;
  const CGSize  size   = _chosen.swatch.size;
  const CGFloat around = RING_WIDTH + RING_GAP;
  _ring.bounds = CGRectMake(0, 0, size.width + 2 * around, size.height + 2 * around);
  _ring.center = CGPointMake(CGRectGetMidX(swatch), CGRectGetMidY(swatch));
}

@end
