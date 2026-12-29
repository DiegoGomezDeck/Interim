#import "AltoTitleView.h"

#import "AltoSpeedView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/AloneText.hpp"
#include "panels/AltoTitleLayout.hpp"

static const CGFloat   BORDER_WIDTH   = 2;
static const CGFloat   NAME_SIZE      = 15;
static const CGFloat   SHORT_SIZE     = 12;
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
  BOOL      _isShort;
  BOOL      _isAThumbnail;
}

- (instancetype)initWithLabel:(NSString*)label {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _label                                 = [label copy];
    _borderView                            = [[UIView alloc] initWithFrame:CGRectZero];
    _nameButton                            = [UIButton buttonWithConfiguration:[UIButtonConfiguration plainButtonConfiguration] primaryAction:nil];
    _shortNameLabel                        = [[UILabel alloc] initWithFrame:CGRectZero];
    _shortNameLabel.font                   = [UIFont systemFontOfSize:SHORT_SIZE weight:UIFontWeightBold];
    _shortNameLabel.text                   = label;
    _shortNameLabel.hidden                 = YES;
    _speedView                             = [[AltoSpeedView alloc] init];
    _aloneButton                           = [UIButton buttonWithType:UIButtonTypeCustom];
    _borderView.userInteractionEnabled     = NO;
    _nameButton.accessibilityLabel         = label;
    _nameButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    for (UIControl* button in @[ _nameButton, _speedView, _aloneButton ]) {
      [PressedLook follow:button];
    }
    [_nameButton addSubview:_shortNameLabel];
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
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.baseForegroundColor = [self ink];
  configuration.contentInsets       = NSDirectionalEdgeInsetsZero;
  if (!_isShort) {
    [self showTheWholeNameIn:configuration];
  }
  if (!_isAThumbnail) {
    configuration.image                                = [UIImage systemImageNamed:CARD_ICON];
    configuration.imagePadding                         = CHEVRON_GAP;
    configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE weight:UIImageSymbolWeightBold];
  }
  _nameButton.configuration = configuration;
  _shortNameLabel.hidden    = !_isShort;
  _shortNameLabel.textColor = [self ink];
}

- (void)showTheWholeNameIn:(UIButtonConfiguration*)configuration {
  configuration.attributedTitle    = [self name:_label in:[UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightBold]];
  configuration.titleLineBreakMode = NSLineBreakByTruncatingTail;
  if (_snapshotName.length > 0) {
    configuration.attributedSubtitle    = [self name:_snapshotName in:[UIFont systemFontOfSize:SNAPSHOT_SIZE]];
    configuration.subtitleLineBreakMode = NSLineBreakByTruncatingTail;
    configuration.titlePadding          = 0;
    configuration.titleAlignment        = UIButtonConfigurationTitleAlignmentLeading;
  }
}

- (NSAttributedString*)name:(NSString*)name in:(UIFont*)font {
  return [[NSAttributedString alloc] initWithString:name attributes:@{ NSFontAttributeName : font, NSForegroundColorAttributeName : [self ink] }];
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

- (void)showWhatFitsIn:(const AltoTitleLayout&)layout {
  const BOOL isShort      = layout.nameLines() > 1;
  const BOOL isAThumbnail = !layout.showsTheIcons();
  if (_isShort != isShort || _isAThumbnail != isAThumbnail) {
    _isShort                      = isShort;
    _isAThumbnail                 = isAThumbnail;
    _shortNameLabel.numberOfLines = layout.nameLines();
    [self showTheName];
  }
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PageSize size = PageGeometry::sizeOf(self.bounds.size);
  [self showWhatFitsIn:AltoTitleLayout(size, 0)];
  const AltoTitleLayout layout(size, [self lengthOfTheName]);
  _borderView.frame     = PageGeometry::cgRectOf(layout.borderFrame(BORDER_WIDTH));
  _nameButton.frame     = PageGeometry::cgRectOf(layout.nameFrame());
  _shortNameLabel.frame = PageGeometry::cgRectOf(layout.linesFrame());
  _speedView.frame      = PageGeometry::cgRectOf(layout.speedFrame());
  _aloneButton.frame    = PageGeometry::cgRectOf(layout.aloneFrame());
  _speedView.hidden     = !layout.showsTheSpeed();
  _aloneButton.hidden   = !layout.showsTheIcons();
  [_speedView placeBarsIn:PageGeometry::cgRectOf(layout.barsFrame()) figureIn:PageGeometry::cgRectOf(layout.figureFrame())];
}

@end
