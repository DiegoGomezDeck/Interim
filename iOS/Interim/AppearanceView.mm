#import "AppearanceView.h"

#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "RoomPalette.h"

#include "panels/AppearanceLayout.hpp"

static const NSUInteger BLACK_BORDER = 1;
static const CGFloat    NAME_SIZE    = 14;

@implementation AppearanceView {
  UILabel* _titleBarsLabel;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _titleBarsLabel  = [[UILabel alloc] initWithFrame:CGRectZero];
    _titleBarsSwitch = [[UISwitch alloc] initWithFrame:CGRectZero];
    _background      = [[LookChoiceSwatches alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _border          = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    [_border chooseAt:BLACK_BORDER];
    _titleBarsLabel.text                   = @"Title bars";
    _titleBarsLabel.font                   = [UIFont systemFontOfSize:NAME_SIZE];
    _titleBarsLabel.textColor              = UIColor.whiteColor;
    _titleBarsLabel.isAccessibilityElement = NO;
    _titleBarsSwitch.on                    = YES;
    _titleBarsSwitch.onTintColor           = RoomPalette.accent;
    _titleBarsSwitch.accessibilityLabel    = @"Title bars";
    for (UIView* piece in @[_titleBarsLabel, _titleBarsSwitch, _background, _border]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, AppearanceLayout(size.width).height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout(self.bounds.size.width);
  const CGRect           titleBars = PageGeometry::cgRectOf(layout.titleBarsFrame());
  _titleBarsLabel.frame   = titleBars;
  _titleBarsSwitch.center = CGPointMake(CGRectGetMaxX(titleBars) - _titleBarsSwitch.bounds.size.width / 2, CGRectGetMidY(titleBars));
  _background.frame       = PageGeometry::cgRectOf(layout.lookFrame(0));
  _border.frame           = PageGeometry::cgRectOf(layout.lookFrame(1));
}

@end
