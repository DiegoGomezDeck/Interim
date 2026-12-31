#import "AltoTitleView.h"

#import "AltoSpeedView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/AltoTitleLayout.hpp"
#include "panels/SizeText.hpp"
#include "room/DrawingColors.hpp"
#include "room/NameSticker.hpp"

static const CGFloat   BORDER_WIDTH   = 2;
static const CGFloat   NAME_SIZE      = 15;
static const CGFloat   SHORT_SIZE     = 12;
static const CGFloat   SNAPSHOT_SIZE  = 11;
static const CGFloat   ICON_SIZE      = 13;
static const CGFloat   CHEVRON_SIZE   = 12;
static const CGFloat   CHEVRON_GAP    = 6;
static const CGFloat   STICKER_EDGE   = 0.7;
static const CGFloat   STICKER_CORNER = 2;
static const CGFloat   STICKER_SIDES  = 12;
static const CGFloat   CHIP_CORNER    = 0.25;
static const CGFloat   CHIP_SYMBOL    = 0.55;
static NSString* const CARD_ICON      = @"chevron.down";
static NSString* const LARGER_ICON    = @"arrow.up.left.and.arrow.down.right";
static NSString* const SMALLER_ICON   = @"arrow.down.right.and.arrow.up.left";

@implementation AltoTitleView {
  NSString*    _label;
  NSString*    _snapshotName;
  BOOL         _focused;
  BOOL         _isShort;
  BOOL         _isAThumbnail;
  BOOL         _isASticker;
  BOOL         _offersLarger;
  BOOL         _offersSmaller;
  CGRect       _monitor;
  CGRect       _stickerPlace;
  UIImageView* _enlargeChip;
  UIImageView* _reduceChip;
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
    _stickerLabel                          = [self labelOfTheSticker];
    _speedView                             = [[AltoSpeedView alloc] init];
    _enlargeButton                         = [UIButton buttonWithType:UIButtonTypeCustom];
    _reduceButton                          = [UIButton buttonWithType:UIButtonTypeCustom];
    _enlargeChip                           = [self chipOf:LARGER_ICON in:_enlargeButton];
    _reduceChip                            = [self chipOf:SMALLER_ICON in:_reduceButton];
    _borderView.userInteractionEnabled     = NO;
    _nameButton.accessibilityLabel         = label;
    _nameButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeading;
    for (UIControl* button in @[ _nameButton, _speedView, _enlargeButton, _reduceButton ]) {
      [PressedLook follow:button];
    }
    [_nameButton addSubview:_shortNameLabel];
    [_nameButton addSubview:_stickerLabel];
    [self addSubview:_borderView];
    [self addSubview:_nameButton];
    [self addSubview:_speedView];
    [self addSubview:_reduceButton];
    [self addSubview:_enlargeButton];
    [self showTheFocus];
    [self offerLarger:YES smaller:NO largest:NO alone:NO];
  }
  return self;
}

- (UIImageView*)chipOf:(NSString*)symbol in:(UIButton*)button {
  UIImageView* chip = [[UIImageView alloc] initWithImage:[UIImage systemImageNamed:symbol]];
  chip.contentMode       = UIViewContentModeCenter;
  chip.layer.borderColor = RoomPalette.schematicInk.CGColor;
  [button addSubview:chip];
  return chip;
}

- (UILabel*)labelOfTheSticker {
  UILabel* label = [[UILabel alloc] initWithFrame:CGRectZero];
  label.text               = _label;
  label.textAlignment      = NSTextAlignmentCenter;
  label.lineBreakMode      = NSLineBreakByTruncatingTail;
  label.textColor          = RoomPalette.schematicInk;
  label.layer.borderColor  = RoomPalette.schematicInk.CGColor;
  label.layer.borderWidth  = STICKER_EDGE;
  label.layer.cornerRadius = STICKER_CORNER;
  label.clipsToBounds      = YES;
  label.hidden             = YES;
  return label;
}

- (void)showTheName {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.baseForegroundColor = [self ink];
  configuration.contentInsets       = NSDirectionalEdgeInsetsZero;
  if (!_isShort && !_isASticker) {
    [self showTheWholeNameIn:configuration];
  }
  if (!_isAThumbnail && !_isASticker) {
    configuration.image                                = [UIImage systemImageNamed:CARD_ICON];
    configuration.imagePadding                         = CHEVRON_GAP;
    configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE weight:UIImageSymbolWeightBold];
  }
  _nameButton.configuration = configuration;
  _shortNameLabel.hidden    = !_isShort || _isASticker;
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

- (CGFloat)lengthOfTheNameIn:(const AltoTitleLayout&)layout {
  return _isShort ? layout.linesFrame().minX() + [self lengthOfTheShortName] : ceil([_nameButton sizeThatFits:CGSizeZero].width);
}

- (CGFloat)lengthOfTheShortName {
  return ceil([_shortNameLabel textRectForBounds:CGRectInfinite limitedToNumberOfLines:1].size.width);
}

- (void)placeIn:(CGRect)title turned:(BOOL)turned {
  [self showAsASticker:NO];
  const CGFloat thickness = turned ? title.size.width : title.size.height;
  const CGFloat length    = turned ? title.size.height : title.size.width;
  const CGFloat across    = (turned ? thickness : length) / 2;
  const CGFloat down      = (turned ? length : thickness) / 2;
  self.transform = turned ? CGAffineTransformMakeRotation(-M_PI_2) : CGAffineTransformIdentity;
  self.bounds    = CGRectMake(0, 0, length, thickness);
  self.center    = CGPointMake(title.origin.x + across, title.origin.y + down);
}

- (void)stickOn:(CGRect)monitor {
  const NameSticker sticker(PageGeometry::rectOf(monitor));
  const PageRect    label = sticker.label();
  const CGRect      place = PageGeometry::cgRectOf(sticker.place());
  _stickerLabel.font = [UIFont systemFontOfSize:sticker.textSize() weight:UIFontWeightSemibold];
  const CGFloat width = MIN(label.width(), ceil([_stickerLabel sizeThatFits:CGSizeZero].width) + STICKER_SIDES);
  _monitor       = monitor;
  _stickerPlace  = CGRectMake(label.midX() - width / 2 - CGRectGetMinX(place), label.minY() - CGRectGetMinY(place), width, label.height());
  self.transform = CGAffineTransformIdentity;
  self.frame     = place;
  [self showAsASticker:YES];
}

- (void)showAsASticker:(BOOL)isASticker {
  if (_isASticker != isASticker) {
    _isASticker = isASticker;
    [self showTheFocus];
  }
  _stickerLabel.hidden = !isASticker;
  [self setNeedsLayout];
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
  self.backgroundColor          = _isASticker ? UIColor.clearColor : _focused ? RoomPalette.accent : RoomPalette.unfocusedTitle;
  _stickerLabel.backgroundColor = _focused ? RoomPalette.accent : [RoomPalette colorOf:DrawingColors::KEY];
  _enlargeChip.backgroundColor  = _isASticker ? _stickerLabel.backgroundColor : UIColor.clearColor;
  _reduceChip.backgroundColor   = _enlargeChip.backgroundColor;
  _enlargeButton.tintColor      = _isASticker ? RoomPalette.schematicInk : [self ink];
  _reduceButton.tintColor       = _enlargeButton.tintColor;
  [self showTheName];
}

- (void)offerLarger:(BOOL)larger smaller:(BOOL)smaller largest:(BOOL)largest alone:(BOOL)alone {
  _offersLarger                     = larger;
  _offersSmaller                    = smaller;
  _enlargeButton.accessibilityLabel = @(SizeText::largerWhen(largest).c_str());
  _reduceButton.accessibilityLabel  = @(SizeText::smallerWhen(alone).c_str());
  [self setNeedsLayout];
}

- (void)drawTheArrowsOf:(CGFloat)size {
  UIImageSymbolConfiguration* symbol = [UIImageSymbolConfiguration configurationWithPointSize:size weight:UIImageSymbolWeightBold];
  for (UIImageView* chip in @[_enlargeChip, _reduceChip]) {
    chip.preferredSymbolConfiguration = symbol;
    chip.layer.borderWidth            = _isASticker ? STICKER_EDGE : 0;
  }
}

- (void)showSpeed:(const Speed&)speed {
  [_speedView showSpeed:speed];
}

- (void)clearSpeed {
  [_speedView clear];
}

- (void)layOutTheSticker {
  _nameButton.frame   = self.bounds;
  _stickerLabel.frame = _stickerPlace;
  _speedView.hidden   = YES;
  const NameSticker sticker(PageGeometry::rectOf(_monitor));
  [self drawTheArrowsOf:sticker.enlargeIcon().width() * CHIP_SYMBOL];
  [self place:_enlargeButton chip:_enlargeChip at:sticker.enlargePlace() icon:sticker.enlargeIcon()];
  [self place:_reduceButton chip:_reduceChip at:sticker.reducePlace() icon:sticker.reduceIcon()];
  _enlargeButton.hidden = !_offersLarger || !sticker.hasArrows();
  _reduceButton.hidden  = !_offersSmaller || !sticker.hasArrows();
}

- (void)place:(UIButton*)button chip:(UIView*)chip at:(const PageRect&)place icon:(const PageRect&)icon {
  const CGRect finger = PageGeometry::cgRectOf(place);
  const CGRect drawn  = PageGeometry::cgRectOf(icon);
  button.frame            = CGRectOffset(finger, -CGRectGetMinX(self.frame), -CGRectGetMinY(self.frame));
  chip.frame              = CGRectOffset(drawn, -CGRectGetMinX(finger), -CGRectGetMinY(finger));
  chip.layer.cornerRadius = drawn.size.width * CHIP_CORNER;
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
  _borderView.hidden = _isASticker;
  if (_isASticker) {
    [self layOutTheSticker];
    return;
  }
  const PageSize size = PageGeometry::sizeOf(self.bounds.size);
  const BOOL            hasBothArrows = _offersLarger && _offersSmaller;
  const AltoTitleLayout fitting(size, 0, hasBothArrows);
  [self showWhatFitsIn:fitting];
  const AltoTitleLayout layout(size, [self lengthOfTheNameIn:fitting], hasBothArrows);
  [self drawTheArrowsOf:ICON_SIZE];
  _borderView.frame     = PageGeometry::cgRectOf(layout.borderFrame(BORDER_WIDTH));
  _nameButton.frame     = PageGeometry::cgRectOf(layout.nameFrame());
  _shortNameLabel.frame = PageGeometry::cgRectOf(layout.linesFrame());
  _speedView.frame      = PageGeometry::cgRectOf(layout.speedFrame());
  _enlargeButton.frame  = PageGeometry::cgRectOf(layout.aloneFrame());
  _reduceButton.frame   = PageGeometry::cgRectOf(hasBothArrows ? layout.reduceFrame() : layout.aloneFrame());
  _enlargeChip.frame    = _enlargeButton.bounds;
  _reduceChip.frame     = _reduceButton.bounds;
  _speedView.hidden     = !layout.showsTheSpeed();
  _enlargeButton.hidden = !_offersLarger || !layout.showsTheIcons();
  _reduceButton.hidden  = !_offersSmaller || !layout.showsTheIcons();
  [_speedView placeBarsIn:PageGeometry::cgRectOf(layout.barsFrame()) figureIn:PageGeometry::cgRectOf(layout.figureFrame())];
}

@end
