#import "SetupView.h"

#import "AppearanceView.h"
#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"
#import "SwitchRowView.h"

#include "setup/RoomSetup.hpp"
#include "setup/SetupLayout.hpp"
#include "setup/SetupOrigin.hpp"
#include "setup/SetupText.hpp"

#include <memory>
#include <string>

static const CGFloat   TITLE_SIZE     = 17;
static const CGFloat   LINE_SIZE      = 13;
static const CGFloat   BOX_TITLE_SIZE = 15;
static const CGFloat   BANNER_SIZE    = 15;
static const CGFloat   BUTTON_SIZE    = 15;
static const CGFloat   GO_SIZE        = 20;
static const CGFloat   RADIUS         = 12;
static const CGFloat   BUTTON_RADIUS  = 10;
static const CGFloat   BORDER         = 1;
static const CGFloat   SIDE           = 14;
static const CGFloat   SYMBOL_GAP     = 4;
static const CGFloat   TINT           = 0.2;
static NSString* const BACK_SYMBOL    = @"chevron.left";

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation SetupView {
  UIView*                          _header;
  UIScrollView*                    _scroll;
  UIView*                          _banner;
  UIView*                          _box;
  UILabel*                         _boxTitle;
  UIView*                          _foot;
  SwitchRowView*                   _skip;
  std::unique_ptr<const RoomSetup> _setup;
  std::unique_ptr<const SetupText> _text;
  std::unique_ptr<SetupValues>     _taken;
  std::unique_ptr<SetupValues>     _beforeTaking;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _header         = [[UIView alloc] initWithFrame:CGRectZero];
    _scroll         = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _banner         = [[UIView alloc] initWithFrame:CGRectZero];
    _box            = [[UIView alloc] initWithFrame:CGRectZero];
    _foot           = [[UIView alloc] initWithFrame:CGRectZero];
    _titleLabel     = [SetupView labelOfSize:TITLE_SIZE weight:UIFontWeightSemibold color:UIColor.whiteColor];
    _roomLabel      = [SetupView labelOfSize:LINE_SIZE weight:UIFontWeightRegular color:RoomPalette.secondaryText];
    _startLabel     = [SetupView labelOfSize:LINE_SIZE weight:UIFontWeightSemibold color:RoomPalette.accent];
    _boxTitle       = [SetupView labelOfSize:BOX_TITLE_SIZE weight:UIFontWeightSemibold color:UIColor.whiteColor];
    _originLabel    = [SetupView labelOfSize:LINE_SIZE weight:UIFontWeightRegular color:RoomPalette.secondaryText];
    _bannerLabel    = [SetupView labelOfSize:BANNER_SIZE weight:UIFontWeightRegular color:UIColor.whiteColor];
    _backButton     = [SetupView buttonWithColor:RoomPalette.button ink:UIColor.whiteColor];
    _takeButton     = [SetupView buttonWithColor:RoomPalette.button ink:UIColor.whiteColor];
    _goButton       = [SetupView buttonWithColor:RoomPalette.accent ink:RoomPalette.background];
    _appearanceView = [[AppearanceView alloc] initWithFrame:CGRectZero];
    _skip           = [[SwitchRowView alloc] initWithName:textOf(SetupText::skip()) detail:textOf(SetupText::aboutSkipping(false))];
    [self styleTheView];
    [self addThePieces];
    [self followTheControls];
    [self showRunning];
  }
  return self;
}

+ (UILabel*)labelOfSize:(CGFloat)size weight:(UIFontWeight)weight color:(UIColor*)color {
  UILabel* label  = [[UILabel alloc] initWithFrame:CGRectZero];
  label.font      = [UIFont systemFontOfSize:size weight:weight];
  label.textColor = color;
  return label;
}

+ (UIButton*)buttonWithColor:(UIColor*)color ink:(UIColor*)ink {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.baseForegroundColor        = ink;
  configuration.imagePadding               = SYMBOL_GAP;
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.titleLineBreakMode         = NSLineBreakByTruncatingTail;
  configuration.contentInsets              = NSDirectionalEdgeInsetsMake(0, SYMBOL_GAP, 0, SYMBOL_GAP);
  configuration.background.cornerRadius    = BUTTON_RADIUS;
  configuration.background.backgroundColor = color;
  configuration.background.strokeColor     = RoomPalette.buttonBorder;
  configuration.background.strokeWidth     = BORDER;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  [PressedLook follow:button];
  return button;
}

- (void)title:(UIButton*)button as:(NSString*)title size:(CGFloat)size symbol:(NSString*)symbol {
  UIButtonConfiguration* configuration = button.configuration;
  configuration.attributedTitle = [[NSAttributedString alloc] initWithString:title attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:size weight:UIFontWeightSemibold] }];
  configuration.image           = symbol == nil ? nil : [UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithPointSize:size]];
  button.configuration          = configuration;
  button.accessibilityLabel     = title;
}

- (void)styleTheView {
  _header.backgroundColor                = RoomPalette.header;
  _foot.backgroundColor                  = RoomPalette.header;
  _scroll.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
  _titleLabel.text                       = textOf(SetupText::title());
  _titleLabel.accessibilityTraits        = UIAccessibilityTraitHeader;
  _boxTitle.text                         = textOf(SetupText::lookAndSound());
  _originLabel.textAlignment             = NSTextAlignmentRight;
  _bannerLabel.numberOfLines             = 0;
  _banner.clipsToBounds                  = YES;
  _banner.backgroundColor                = [RoomPalette.accent colorWithAlphaComponent:TINT];
  _banner.layer.cornerRadius             = RADIUS;
  _banner.layer.borderWidth              = BORDER;
  _banner.layer.borderColor              = RoomPalette.accent.CGColor;
  _box.clipsToBounds                     = YES;
  _box.layer.cornerRadius                = RADIUS;
  _box.layer.borderWidth                 = BORDER;
  _box.layer.borderColor                 = RoomPalette.line.CGColor;
}

- (void)addThePieces {
  for (UIView* piece in @[ _header, _foot, _scroll, _backButton, _titleLabel, _roomLabel, _startLabel, _skip, _goButton ]) {
    [self addSubview:piece];
  }
  for (UIView* piece in @[ _banner, _box ]) {
    [_scroll addSubview:piece];
  }
  for (UIView* piece in @[ _bannerLabel, _takeButton ]) {
    [_banner addSubview:piece];
  }
  for (UIView* piece in @[ _boxTitle, _originLabel, _appearanceView ]) {
    [_box addSubview:piece];
  }
}

- (void)followTheControls {
  __weak SetupView* weakSelf = self;
  _appearanceView.heightListener = ^{
    [weakSelf setNeedsLayout];
  };
  _appearanceView.changeListener = ^{
    [weakSelf changed];
  };
  [_skip.control addTarget:self action:@selector(changed) forControlEvents:UIControlEventValueChanged];
  [_takeButton addTarget:self action:@selector(takeOrGiveBack) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_goButton addTarget:self action:@selector(askToGo) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_backButton addTarget:self action:@selector(askToGoBack) forControlEvents:UIControlEventPrimaryActionTriggered];
}

- (UISwitch*)skipSwitch {
  return _skip.control;
}

- (void)showValues:(const SetupValues&)values skips:(BOOL)skips choosesAStart:(BOOL)choosesAStart {
  [_appearanceView showValues:values];
  _skip.control.on = skips;
  [_skip showDetail:textOf(SetupText::aboutSkipping(choosesAStart))];
}

- (void)proposeStartWith:(const RoomSetup&)setup text:(const SetupText&)text start:(NSString*)start back:(NSString*)back {
  _setup                      = std::make_unique<const RoomSetup>(setup);
  _text                       = std::make_unique<const SetupText>(text);
  _taken                      = nullptr;
  _beforeTaking               = nullptr;
  _startLabel.text            = start;
  _bannerLabel.attributedText = [self whatItComesWith];
  [self title:_backButton as:back size:BUTTON_SIZE symbol:BACK_SYMBOL];
  [self title:_goButton as:textOf(SetupText::start()) size:GO_SIZE symbol:nil];
  [_appearanceView markWhatDiffersIn:setup text:text];
  [self showTheOriginAndTheOffer];
}

- (void)showRunning {
  _setup           = nullptr;
  _text            = nullptr;
  _taken           = nullptr;
  _beforeTaking    = nullptr;
  _startLabel.text = nil;
  [self title:_goButton as:textOf(SetupText::done()) size:GO_SIZE symbol:nil];
  [_appearanceView withdrawTheMarks];
  [self showTheOriginAndTheOffer];
}

- (BOOL)hasBanner {
  return _setup != nullptr && _setup->differences() > 0;
}

- (NSAttributedString*)whatItComesWith {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:textOf(_text->comesWith())];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:textOf(_text->differences(_setup->differences()))
                                                               attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:BANNER_SIZE weight:UIFontWeightBold] }]];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:[@". " stringByAppendingString:textOf(_text->yoursAreKept())]]];
  return text;
}

- (void)showTheOriginAndTheOffer {
  _banner.hidden     = !self.hasBanner;
  _backButton.hidden = _setup == nullptr;
  _originLabel.text  = textOf(SetupText::ofADemo().origin(SetupOrigin::YOURS));
  if (_setup != nullptr) {
    _originLabel.text = textOf(_text->origin([self originOfWhatShows]));
    [self title:_takeButton as:textOf(_beforeTaking == nullptr ? _text->take() : SetupText::takeYoursBack()) size:BUTTON_SIZE symbol:nil];
  }
  [self setNeedsLayout];
}

- (SetupOrigin)originOfWhatShows {
  const SetupValues shown = [_appearanceView values];
  if (_taken != nullptr && shown.areThoseOf(*_taken)) {
    return SetupOrigin::PROPOSED;
  }
  return shown.areThoseOf(_setup->values().over(SetupValues::ofInterim())) ? _setup->origin() : SetupOrigin::YOURS;
}

- (void)changed {
  [self showTheOriginAndTheOffer];
  [self.delegate setupViewDidChange:self];
}

- (void)takeOrGiveBack {
  if (_beforeTaking == nullptr) {
    _beforeTaking = std::make_unique<SetupValues>([_appearanceView values]);
    _taken        = std::make_unique<SetupValues>(_setup->taking(*_beforeTaking));
    [_appearanceView showValues:*_taken];
  }
  else {
    [_appearanceView showValues:*_beforeTaking];
    _beforeTaking = nullptr;
    _taken        = nullptr;
  }
  [self changed];
}

- (void)askToGo {
  [self.delegate setupViewDidAskToGo:self];
}

- (void)askToGoBack {
  [self.delegate setupViewDidAskToGoBack:self];
}

- (SetupLayout)layoutWithBanner:(CGFloat)banner settings:(CGFloat)settings {
  return SetupLayout(PageGeometry::sizeOf(self.bounds.size), !_backButton.hidden, _startLabel.text.length > 0, banner, settings);
}

- (CGFloat)heightOf:(UIView*)view in:(const PageRect&)frame {
  return ceil([view sizeThatFits:CGSizeMake(frame.width(), CGFLOAT_MAX)].height);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const SetupLayout widths = [self layoutWithBanner:0 settings:0];
  const CGFloat     banner = self.hasBanner ? [self heightOf:_bannerLabel in:widths.bannerTextFrame()] : 0;
  const SetupLayout layout = [self layoutWithBanner:banner settings:[self heightOf:_appearanceView in:widths.settingsFrame()]];
  _header.frame         = PageGeometry::cgRectOf(layout.headerFrame());
  _backButton.frame     = PageGeometry::cgRectOf(layout.backFrame());
  _titleLabel.frame     = PageGeometry::cgRectOf(layout.titleFrame());
  _roomLabel.frame      = PageGeometry::cgRectOf(layout.roomFrame());
  _startLabel.frame     = PageGeometry::cgRectOf(layout.startFrame());
  _scroll.frame         = PageGeometry::cgRectOf(layout.scrollFrame());
  _banner.frame         = PageGeometry::cgRectOf(layout.bannerFrame());
  _bannerLabel.frame    = PageGeometry::cgRectOf(layout.bannerTextFrame());
  _takeButton.frame     = PageGeometry::cgRectOf(layout.takeFrame());
  _box.frame            = PageGeometry::cgRectOf(layout.boxFrame());
  _boxTitle.frame       = CGRectInset(PageGeometry::cgRectOf(layout.boxTitleFrame()), SIDE, 0);
  _originLabel.frame    = _boxTitle.frame;
  _appearanceView.frame = PageGeometry::cgRectOf(layout.settingsFrame());
  _foot.frame           = PageGeometry::cgRectOf(layout.footFrame());
  _skip.frame           = PageGeometry::cgRectOf(layout.skipFrame());
  _goButton.frame       = PageGeometry::cgRectOf(layout.goFrame());
  _scroll.contentSize   = CGSizeMake(_scroll.bounds.size.width, layout.contentHeight());
}

@end
