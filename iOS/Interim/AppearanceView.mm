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
static const CGFloat    WIRING_GAP   = 12;

static NSString* const WIRING        = @"Cable and devices";
static NSString* const WIRING_DETAIL = @"The Ethernet and what is plugged into each Alto";

@implementation AppearanceView {
  UILabel* _wiringLabel;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _altosOnlyButton = [UIButton buttonWithConfiguration:[self altosOnlyConfiguration] primaryAction:nil];
    _background      = [[LookChoiceSwatches alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _border          = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    _wiringSwitch    = [[UISwitch alloc] initWithFrame:CGRectZero];
    _wiringLabel     = [[UILabel alloc] initWithFrame:CGRectZero];
    [_border chooseAt:BLACK_BORDER];
    _wiringSwitch.accessibilityLabel = WIRING;
    _wiringSwitch.accessibilityHint  = WIRING_DETAIL;
    _wiringSwitch.onTintColor        = RoomPalette.accent;
    _wiringLabel.numberOfLines       = 2;
    _wiringLabel.attributedText      = [self wiringText];
    _wiringLabel.isAccessibilityElement = NO;
    self.offersWiring                = NO;
    _altosOnlyButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    [PressedLook follow:_altosOnlyButton];
    for (UIView* piece in @[_altosOnlyButton, _wiringLabel, _wiringSwitch, _background, _border]) {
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

- (NSAttributedString*)wiringText {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:WIRING attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:NAME_SIZE], NSForegroundColorAttributeName : RoomPalette.text }];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:[@"\n" stringByAppendingString:WIRING_DETAIL] attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE], NSForegroundColorAttributeName : RoomPalette.secondaryText }]];
  return text;
}

- (void)setOffersWiring:(BOOL)offersWiring {
  _offersWiring        = offersWiring;
  _wiringLabel.hidden  = !offersWiring;
  _wiringSwitch.hidden = !offersWiring;
  [self setNeedsLayout];
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, AppearanceLayout(size.width, _offersWiring).height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout(self.bounds.size.width, _offersWiring);
  _altosOnlyButton.frame = PageGeometry::cgRectOf(layout.altosOnlyFrame());
  [self placeTheWiringIn:PageGeometry::cgRectOf(layout.wiringFrame())];
  _background.frame      = PageGeometry::cgRectOf(layout.lookFrame(0));
  _border.frame          = PageGeometry::cgRectOf(layout.lookFrame(1));
}

- (void)placeTheWiringIn:(CGRect)row {
  const CGSize size = [_wiringSwitch sizeThatFits:row.size];
  _wiringSwitch.frame = CGRectMake(CGRectGetMaxX(row) - size.width, CGRectGetMidY(row) - size.height / 2, size.width, size.height);
  _wiringLabel.frame  = CGRectMake(CGRectGetMinX(row), CGRectGetMinY(row), row.size.width - size.width - WIRING_GAP, row.size.height);
}

@end
