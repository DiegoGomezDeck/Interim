#import "AltoTitleView.h"

#import "AltoSpeedView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/AloneText.hpp"
#include "panels/AltoTitleLayout.hpp"

static const CGFloat   BORDER_WIDTH   = 2;
static const CGFloat   NAME_SIZE      = 15;
static const CGFloat   THUMBNAIL_SIZE = 11;
static const CGFloat   SNAPSHOT_SIZE  = 11;
static const CGFloat   ICON_SIZE      = 13;
static const CGFloat   CHEVRON_SIZE   = 12;
static const CGFloat   CHEVRON_GAP    = 6;
static NSString* const CARD_ICON      = @"chevron.down";
static NSString* const ALONE_ICON     = @"arrow.up.left.and.arrow.down.right";
static NSString* const ROOM_ICON      = @"arrow.down.right.and.arrow.up.left";

@implementation AltoTitleView {
  NSString* _label;
  NSString* _snapshotName;
  BOOL      _focused;
  BOOL      _isAThumbnail;
}

- (instancetype)initWithLabel:(NSString*)label {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _label                                 = [label copy];
    _borderView                            = [[UIView alloc] initWithFrame:CGRectZero];
    _nameButton                            = [UIButton buttonWithConfiguration:[UIButtonConfiguration plainButtonConfiguration] primaryAction:nil];
    _speedView                             = [[AltoSpeedView alloc] init];
    _aloneButton                           = [UIButton buttonWithType:UIButtonTypeCustom];
    _borderView.userInteractionEnabled     = NO;
    _nameButton.accessibilityLabel         = label;
    _nameButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    for (UIControl* button in @[ _nameButton, _speedView, _aloneButton ]) {
      [PressedLook follow:button];
    }
    [self addSubview:_borderView];
    [self addSubview:_nameButton];
    [self addSubview:_speedView];
    [self addSubview:_aloneButton];
    [self showTheFocus];
    [self showAlone:NO];
  }
  return self;
}

- (void)showTheName {
  UIFont*                font          = [UIFont systemFontOfSize:_isAThumbnail ? THUMBNAIL_SIZE : NAME_SIZE weight:UIFontWeightBold];
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.attributedTitle     = [[NSAttributedString alloc] initWithString:_label attributes:@{ NSFontAttributeName : font, NSForegroundColorAttributeName : [self ink] }];
  configuration.titleLineBreakMode  = NSLineBreakByTruncatingTail;
  configuration.baseForegroundColor = [self ink];
  configuration.contentInsets       = NSDirectionalEdgeInsetsZero;
  if (_snapshotName.length > 0 && !_isAThumbnail) {
    configuration.attributedSubtitle    = [[NSAttributedString alloc] initWithString:_snapshotName attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:SNAPSHOT_SIZE], NSForegroundColorAttributeName : [self ink] }];
    configuration.subtitleLineBreakMode = NSLineBreakByTruncatingTail;
    configuration.titlePadding          = 0;
    configuration.titleAlignment        = UIButtonConfigurationTitleAlignmentLeading;
  }
  if (!_isAThumbnail) {
    configuration.image                                = [UIImage systemImageNamed:CARD_ICON];
    configuration.imagePadding                         = CHEVRON_GAP;
    configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE weight:UIImageSymbolWeightBold];
  }
  _nameButton.configuration = configuration;
}

- (void)nameTheSnapshot:(NSString*)name {
  _snapshotName = [name copy];
  [self showTheName];
  [self setNeedsLayout];
}

- (UIColor*)ink {
  return _focused ? RoomPalette.background : UIColor.whiteColor;
}

- (CGFloat)lengthOfTheName {
  return ceil([_nameButton sizeThatFits:CGSizeZero].width);
}

- (void)placeIn:(CGRect)title turned:(BOOL)turned {
  const CGFloat thickness = turned ? title.size.width : title.size.height;
  const CGFloat length    = turned ? title.size.height : title.size.width;
  const CGFloat across    = (turned ? thickness : length) / 2;
  const CGFloat down      = (turned ? length : thickness) / 2;
  self.transform = turned ? CGAffineTransformMakeRotation(-M_PI_2) : CGAffineTransformIdentity;
  self.bounds    = CGRectMake(0, 0, length, thickness);
  self.center    = CGPointMake(title.origin.x + across, title.origin.y + down);
}

- (void)showBorderOf:(UIColor*)color {
  _borderView.layer.borderColor = color.CGColor;
  _borderView.layer.borderWidth = color == nil ? 0 : BORDER_WIDTH;
}

- (void)showFocused:(BOOL)focused {
  if (_focused != focused) {
    _focused = focused;
    [self showTheFocus];
  }
}

- (void)showTheFocus {
  self.backgroundColor   = _focused ? RoomPalette.accent : RoomPalette.unfocusedTitle;
  _aloneButton.tintColor = [self ink];
  [self showTheName];
}

- (void)showAlone:(BOOL)alone {
  UIImageSymbolConfiguration* size = [UIImageSymbolConfiguration configurationWithPointSize:ICON_SIZE weight:UIImageSymbolWeightBold];
  [_aloneButton setImage:[UIImage systemImageNamed:alone ? ROOM_ICON : ALONE_ICON withConfiguration:size] forState:UIControlStateNormal];
  _aloneButton.accessibilityLabel = [NSString stringWithUTF8String:AloneText::offeredWhen(alone).c_str()];
}

- (void)showSpeed:(const Speed&)speed {
  [_speedView showSpeed:speed];
}

- (void)clearSpeed {
  [_speedView clear];
}

- (void)showAsAThumbnail:(BOOL)isAThumbnail {
  if (_isAThumbnail != isAThumbnail) {
    _isAThumbnail = isAThumbnail;
    [self showTheName];
  }
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PageSize size = PageGeometry::sizeOf(self.bounds.size);
  [self showAsAThumbnail:!AltoTitleLayout(size, 0).showsTheIcons()];
  const AltoTitleLayout layout(size, [self lengthOfTheName]);
  _borderView.frame   = PageGeometry::cgRectOf(layout.borderFrame(BORDER_WIDTH));
  _nameButton.frame   = PageGeometry::cgRectOf(layout.nameFrame());
  _speedView.frame    = PageGeometry::cgRectOf(layout.speedFrame());
  _aloneButton.frame  = PageGeometry::cgRectOf(layout.aloneFrame());
  _speedView.hidden   = !layout.showsTheSpeed();
  _aloneButton.hidden = !layout.showsTheIcons();
  [_speedView placeBarsIn:PageGeometry::cgRectOf(layout.barsFrame()) figureIn:PageGeometry::cgRectOf(layout.figureFrame())];
}

@end
