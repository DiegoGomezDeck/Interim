#import "RightPanelView.h"

#import "AppearanceView.h"
#import "CloseButton.h"
#import "FloppyIcon.h"
#import "HelpView.h"
#import "InfoView.h"
#import "PageGeometry.hpp"
#import "PanelButtonView.h"
#import "PanelPartView.h"
#import "PartsMotion.h"
#import "RoomPalette.h"
#import "TileButton.h"

#include "panels/PanelPart.hpp"
#include "panels/PanelPartsLayout.hpp"
#include "panels/RightPanelLayout.hpp"

static const CGFloat NAME_SIZE = 17;

@interface RightPanelView () <PanelPartViewDelegate>
@end

@implementation RightPanelView {
  UIScrollView* _pieces;
  UIView*       _header;
  InfoView*     _infoView;
  HelpView*     _helpView;
  HelpView*     _usingInterimView;
  CGFloat       _buttonReach;
  BOOL          _showsRoundButton;
}

- (instancetype)initWithInfoView:(InfoView*)infoView {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _pieces                  = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _header                  = [[UIView alloc] initWithFrame:CGRectZero];
    _infoView                = infoView;
    _closeButton             = [CloseButton onDark];
    _roundButton             = [PanelButtonView litButton];
    _nameLabel               = [[UILabel alloc] initWithFrame:CGRectZero];
    _lobbyButton             = [TileButton tileTitled:@"Lobby" symbol:@"square.grid.2x2"];
    _overviewButton          = [TileButton tileTitled:@"Overview" symbol:@"rectangle.split.2x1"];
    _pauseButton             = [TileButton tileTitled:@"Pause" symbol:@"pause.fill"];
    _snapshotButton          = [TileButton tileTitled:@"Snapshot" image:[FloppyIcon image]];
    _storyButton             = [TileButton tileTitled:@"Its story" symbol:@"book"];
    _keyboardButton          = [TileButton tileTitled:@"Keyboard" symbol:@"keyboard"];
    _keysetButton            = [TileButton tileTitled:@"Keyset" symbol:@"pianokeys"];
    _appearanceView          = [[AppearanceView alloc] initWithFrame:CGRectZero];
    _infoPart                = [[PanelPartView alloc] initWithTitle:@"Info" symbol:@"info.circle" body:infoView];
    _helpPart                = [[PanelPartView alloc] initWithTitle:@"Help" symbol:@"list.bullet" body:nil];
    _usingInterimPart        = [[PanelPartView alloc] initWithTitle:@"Using Interim" symbol:@"keyboard" body:nil];
    _appearancePart          = [[PanelPartView alloc] initWithTitle:@"Appearance" symbol:@"slider.horizontal.3" body:_appearanceView];
    _overviewButton.hidden   = YES;
    _storyButton.hidden      = YES;
    _usingInterimPart.folded = YES;
    [self styleThePanel];
    [self addThePieces];
    [self followTheHeightOfTheAppearance];
  }
  return self;
}

- (void)styleThePanel {
  _header.backgroundColor                = RoomPalette.header;
  _nameLabel.font                        = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
  _nameLabel.textColor                   = UIColor.whiteColor;
  _pieces.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
}

- (void)addThePieces {
  [self addSubview:_pieces];
  for (UIView* piece in @[_header, _closeButton, _nameLabel, _lobbyButton, _overviewButton, _pauseButton, _snapshotButton, _storyButton, _keyboardButton, _keysetButton]) {
    [self addSubview:piece];
  }
  for (PanelPartView* part in self.parts) {
    part.delegate = self;
    [_pieces addSubview:part];
  }
  [self addSubview:_roundButton];
}

- (void)followTheHeightOfTheAppearance {
  __weak RightPanelView* weakSelf = self;
  _appearanceView.heightListener = ^{
    [weakSelf setNeedsLayout];
  };
}

- (NSArray<PanelPartView*>*)parts {
  return @[_appearancePart, _infoPart, _helpPart, _usingInterimPart];
}

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView {
  _helpView         = helpView;
  _usingInterimView = usingInterimView;
  [self show:helpView in:_helpPart];
  [self show:usingInterimView in:_usingInterimPart];
  [self setNeedsLayout];
}

- (void)show:(HelpView*)page in:(PanelPartView*)part {
  __weak RightPanelView* weakSelf = self;
  page.heightListener = ^{
    [weakSelf setNeedsLayout];
  };
  part.body = page;
}

- (void)panelPartDidAskToFoldOrUnfold:(PanelPartView*)part {
  [PartsMotion move:self.parts by:^{
    [self foldOrUnfold:part];
    [self layoutIfNeeded];
  }];
}

- (void)foldOrUnfold:(PanelPartView*)part {
  [part foldOrUnfold];
  if (part == _helpPart && !part.folded) {
    _usingInterimPart.folded = YES;
  }
  if (part == _usingInterimPart && !part.folded) {
    _helpPart.folded = YES;
  }
  [self setNeedsLayout];
}

- (void)placeTheRoundButtonAt:(CGRect)frame shown:(BOOL)shown {
  _roundButton.frame = frame;
  _showsRoundButton  = shown;
  [self keepForTheRoundButton:CGRectGetMaxY(self.bounds) - CGRectGetMinY(frame)];
}

- (void)placeNoRoundButton {
  _showsRoundButton = NO;
  [self keepForTheRoundButton:0];
}

- (void)keepForTheRoundButton:(CGFloat)reach {
  _buttonReach = reach;
  [self setNeedsLayout];
}

- (void)foldInfo {
  _infoPart.folded = YES;
  [self setNeedsLayout];
}

- (void)showUsingInterimOn:(NSString*)section {
  [self foldInfo];
  _appearancePart.folded   = YES;
  _helpPart.folded         = YES;
  _usingInterimPart.folded = NO;
  _pieces.contentOffset    = CGPointZero;
  [_usingInterimView openSection:section];
}

- (void)offerOverview {
  _overviewButton.hidden = NO;
  [self setNeedsLayout];
}

- (void)offerStory {
  _storyButton.hidden = NO;
  [self setNeedsLayout];
}

- (void)showPaused:(BOOL)paused {
  if (paused) {
    [_pauseButton showTitle:@"Resume" symbol:@"play.fill"];
  }
  else {
    [_pauseButton showTitle:@"Pause" symbol:@"pause.fill"];
  }
}

- (NSArray<TileButton*>*)shownTiles {
  NSMutableArray<TileButton*>* shown = [NSMutableArray array];
  for (TileButton* tile in @[_lobbyButton, _overviewButton, _pauseButton, _snapshotButton, _storyButton, _keyboardButton, _keysetButton]) {
    if (!tile.hidden) {
      [shown addObject:tile];
    }
  }
  return shown;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  NSArray<TileButton*>*  tiles = [self shownTiles];
  const RightPanelLayout layout(PageGeometry::sizeOf(self.bounds.size), (int) tiles.count, _buttonReach);
  _pieces.frame      = PageGeometry::cgRectOf(layout.scrollFrame());
  _header.frame      = PageGeometry::cgRectOf(layout.headerFrame());
  _closeButton.frame = PageGeometry::cgRectOf(layout.closeFrame());
  _nameLabel.frame   = PageGeometry::cgRectOf(layout.nameFrame());
  for (NSUInteger place = 0; place < tiles.count; place++) {
    tiles[place].frame = PageGeometry::cgRectOf(layout.tileFrame((int) place));
  }
  _roundButton.hidden = !_showsRoundButton || !layout.hasPlaceForTheButton();
  [self placeThePartsIn:layout.partsArea()];
}

- (void)placeThePartsIn:(const PageRect&)area {
  const CGSize           width = CGSizeMake(area.width(), CGFLOAT_MAX);
  const PanelPartsLayout parts(area,
                               [_appearancePart partWithBodyOf:[_appearanceView sizeThatFits:width].height],
                               [_infoPart partWithBodyOf:[_infoView sizeThatFits:width].height],
                               [_helpPart partWithBodyOf:_helpView.contentHeight],
                               [_usingInterimPart partWithBodyOf:_usingInterimView.contentHeight]);
  const CGFloat below = _pieces.bounds.size.height - area.maxY();
  _appearancePart.frame     = PageGeometry::cgRectOf(parts.appearanceFrame());
  _infoPart.frame           = PageGeometry::cgRectOf(parts.infoFrame());
  _helpPart.frame           = PageGeometry::cgRectOf(parts.helpFrame());
  _usingInterimPart.frame   = PageGeometry::cgRectOf(parts.usingInterimFrame());
  _helpView.scrolls         = !parts.isLongerThanItsArea();
  _usingInterimView.scrolls = !parts.isLongerThanItsArea();
  _pieces.contentSize       = CGSizeMake(self.bounds.size.width, parts.isLongerThanItsArea() ? parts.bottom() + below : _pieces.bounds.size.height);
}

@end
