#import "AppearanceView.h"

#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/AltosOnly.hpp"
#include "panels/AppearanceLayout.hpp"

static const NSUInteger BLACK_BORDER = 1;
static const CGFloat    NAME_SIZE    = 15;
static const CGFloat    DETAIL_SIZE  = 12;

@implementation AppearanceView

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _altosOnlyButton = [UIButton buttonWithConfiguration:[self altosOnlyConfiguration] primaryAction:nil];
    _background      = [[LookChoiceSwatches alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _border          = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    [_border chooseAt:BLACK_BORDER];
    _altosOnlyButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    [PressedLook follow:_altosOnlyButton];
    for (UIView* piece in @[_altosOnlyButton, _background, _border]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (UIButtonConfiguration*)altosOnlyConfiguration {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  NSDictionary*          name          = @{ NSFontAttributeName : [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold], NSForegroundColorAttributeName : RoomPalette.accent };
  NSDictionary*          detail        = @{ NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE], NSForegroundColorAttributeName : RoomPalette.secondaryText };
  configuration.attributedTitle    = [[NSAttributedString alloc] initWithString:@(AltosOnly::name().c_str()) attributes:name];
  configuration.attributedSubtitle = [[NSAttributedString alloc] initWithString:@(AltosOnly::detail().c_str()) attributes:detail];
  configuration.contentInsets      = NSDirectionalEdgeInsetsZero;
  return configuration;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, AppearanceLayout(size.width).height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout(self.bounds.size.width);
  _altosOnlyButton.frame = PageGeometry::cgRectOf(layout.altosOnlyFrame());
  _background.frame      = PageGeometry::cgRectOf(layout.lookFrame(0));
  _border.frame          = PageGeometry::cgRectOf(layout.lookFrame(1));
}

@end
