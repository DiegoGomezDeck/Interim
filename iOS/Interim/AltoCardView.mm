#import "AltoCardView.h"

#import "ActivityView.h"
#import "CloseButton.h"
#import "DrivesView.h"
#import "HelpView.h"
#import "InfoView.h"
#import "PageGeometry.hpp"
#import "PanelPartView.h"
#import "PartsMotion.h"
#import "PrintTrayView.h"
#import "RoomPalette.h"
#import "ShareSheet.h"
#import "ThisAltoView.h"
#import "TileButton.h"

#include "Run.hpp"
#include "activity/ActivityReport.hpp"
#include "panels/AltoCardLayout.hpp"
#include "panels/AltoStatus.hpp"
#include "panels/InfoText.hpp"
#include "panels/PanelPart.hpp"
#include "panels/PartsStack.hpp"
#include "panels/SizeText.hpp"

#include <vector>

static const CGFloat RADIUS      = 12;
static const CGFloat BORDER      = 1;
static const CGFloat NAME_SIZE   = 17;
static const CGFloat STATUS_SIZE = 13;

static NSString* const LARGER_ICON  = @"arrow.up.left.and.arrow.down.right";
static NSString* const SMALLER_ICON = @"arrow.down.right.and.arrow.up.left";

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface AltoCardView () <PanelPartViewDelegate, ActivityViewDelegate, PrintTrayViewDelegate>
@end

@implementation AltoCardView {
  UIView*       _header;
  UIScrollView* _parts;
  ThisAltoView* _thisAltoView;
  AltoStatus    _status;
  BOOL          _isOn;
  NSString*     _screenshotName;
  NSString*     _shownTurn;

  std::vector<InfoLine> _lines;
}

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run alone:(BOOL)alone {
  return [self initWithLabel:label run:run alone:alone fromScratch:YES];
}

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run alone:(BOOL)alone fromScratch:(BOOL)fromScratch {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _header           = [[UIView alloc] initWithFrame:CGRectZero];
    _parts            = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _nameLabel        = [[UILabel alloc] initWithFrame:CGRectZero];
    _statusLabel      = [[UILabel alloc] initWithFrame:CGRectZero];
    _closeButton      = [CloseButton onDark];
    _enlargeButton    = [TileButton tileTitled:stringOf(SizeText::larger()) symbol:LARGER_ICON];
    _reduceButton     = [TileButton tileTitled:stringOf(SizeText::smaller()) symbol:SMALLER_ICON];
    _screenshotButton = [TileButton tileTitled:@"Screenshot" symbol:@"camera"];
    _powerButton      = [TileButton tileTitled:@"Power off" symbol:@"power"];
    _screenshotName   = [stringOf(run.file()).lastPathComponent.stringByDeletingPathExtension stringByAppendingPathExtension:@"png"];
    _nameLabel.text   = label;
    [self makeThePartsOf:run alone:alone fromScratch:fromScratch];
    [self styleTheCard];
    [self listenToTheButtons];
    _powerButton.hidden = !run.hasPowerButton();
    [self showPowerButton:YES];
    [self offerLarger:YES smaller:NO largest:NO alone:NO];
    [self showStatus];
    for (UIView* piece in @[_header, _nameLabel, _statusLabel, _closeButton, _enlargeButton, _reduceButton, _screenshotButton, _powerButton, _parts]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (std::vector<InfoLine>)linesOf:(const Run&)run alone:(BOOL)alone fromScratch:(BOOL)fromScratch {
  return alone || !fromScratch ? InfoText::ofAltoWithoutItsHelp(run) : InfoText::ofAltoOfARoom(run);
}

- (void)makeThePartsOf:(const Run&)run alone:(BOOL)alone fromScratch:(BOOL)fromScratch {
  _activityView           = [[ActivityView alloc] initWithFrame:CGRectZero];
  _printTrayView          = [PrintTrayView trayOf:run];
  _lines                  = [self linesOf:run alone:alone fromScratch:fromScratch];
  _infoView               = [[InfoView alloc] initWithLines:_lines];
  _drivesView             = [[DrivesView alloc] initWithRun:run];
  _thisAltoView           = [[ThisAltoView alloc] initWithInfo:_infoView drives:_drivesView];
  _turnPart               = [[PanelPartView alloc] initWithTitle:@"" symbol:@"list.bullet" body:nil];
  _moreCommandsPart       = [[PanelPartView alloc] initWithTitle:@"More commands" symbol:@"keyboard" body:nil];
  _activityPart           = [[PanelPartView alloc] initWithTitle:@"Hardware activity" symbol:@"waveform.path.ecg" body:_activityView];
  _sheetsPart             = [[PanelPartView alloc] initWithTitle:@"Printed sheets" symbol:@"printer" body:_printTrayView];
  _altoPart               = [[PanelPartView alloc] initWithTitle:@"This Alto" symbol:@"cpu" body:_thisAltoView];
  _activityView.delegate  = self;
  _printTrayView.delegate = self;
  [self showTheCountOfSheets];
  for (PanelPartView* part in self.allParts) {
    part.delegate = self;
    part.hidden   = part.body == nil;
    [_parts addSubview:part];
  }
}

- (NSArray<PanelPartView*>*)allParts {
  return @[_turnPart, _moreCommandsPart, _activityPart, _sheetsPart, _altoPart];
}

- (NSArray<PanelPartView*>*)shownParts {
  NSMutableArray<PanelPartView*>* shown = [NSMutableArray array];
  for (PanelPartView* part in self.allParts) {
    if (!part.hidden) {
      [shown addObject:part];
    }
  }
  return shown;
}

- (void)styleTheCard {
  self.backgroundColor       = RoomPalette.veil;
  self.layer.cornerRadius    = RADIUS;
  self.layer.borderWidth     = BORDER;
  self.layer.borderColor     = RoomPalette.line.CGColor;
  self.clipsToBounds         = YES;
  _header.backgroundColor    = RoomPalette.header;
  _nameLabel.font            = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
  _nameLabel.textColor       = UIColor.whiteColor;
  _statusLabel.font          = [UIFont monospacedDigitSystemFontOfSize:STATUS_SIZE weight:UIFontWeightRegular];
  _statusLabel.numberOfLines = 0;
}

- (void)listenToTheButtons {
  [_enlargeButton addTarget:self action:@selector(askToEnlarge) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_reduceButton addTarget:self action:@selector(askToReduce) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_powerButton addTarget:self action:@selector(askForPower) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_closeButton addTarget:self action:@selector(askToClose) forControlEvents:UIControlEventPrimaryActionTriggered];
  [_screenshotButton addTarget:self action:@selector(shareTheScreenshot) forControlEvents:UIControlEventPrimaryActionTriggered];
}

- (BOOL)showsTurn:(NSString*)title {
  return [_shownTurn isEqualToString:title];
}

- (void)showTurn:(NSString*)title steps:(HelpView*)steps {
  _shownTurn = [title copy];
  [_turnPart rename:title];
  [self show:steps in:_turnPart];
}

- (void)showMoreCommands:(HelpView*)commands {
  [self show:commands in:_moreCommandsPart];
}

- (void)show:(HelpView*)page in:(PanelPartView*)part {
  __weak AltoCardView* weakSelf = self;
  page.scrolls        = NO;
  page.heightListener = ^{
    [weakSelf changeSize];
  };
  part.body   = page;
  part.hidden = page == nil;
  [self changeSize];
}

- (void)nameTheSnapshot:(NSString*)name {
  std::vector<InfoLine> lines = _lines;
  if (name.length > 0) {
    lines.push_back(InfoText::snapshot(name.UTF8String));
  }
  _infoView              = [[InfoView alloc] initWithLines:lines];
  _thisAltoView.infoView = _infoView;
  [self changeSize];
}

- (void)offerLarger:(BOOL)larger smaller:(BOOL)smaller largest:(BOOL)largest alone:(BOOL)alone {
  _enlargeButton.hidden             = !larger;
  _reduceButton.hidden              = !smaller;
  _enlargeButton.accessibilityLabel = stringOf(SizeText::largerWhen(largest));
  _reduceButton.accessibilityLabel  = stringOf(SizeText::smallerWhen(alone));
  [self setNeedsLayout];
}

- (NSArray<TileButton*>*)shownTiles {
  NSMutableArray<TileButton*>* shown = [NSMutableArray array];
  for (TileButton* tile in @[_enlargeButton, _reduceButton, _screenshotButton, _powerButton]) {
    if (!tile.hidden) {
      [shown addObject:tile];
    }
  }
  return shown;
}

- (void)showPower:(BOOL)on {
  [self showPowerButton:on];
  _status.showPower(on);
  [self showStatus];
  if (!on) {
    [_activityView showPowerOff];
  }
}

- (void)showPowerButton:(BOOL)on {
  _isOn                           = on;
  _powerButton.tileTitle          = on ? @"Power off" : @"Power on";
  _powerButton.accessibilityLabel = [NSString stringWithFormat:@"%@, %@", _powerButton.tileTitle, _nameLabel.text];
}

- (void)showSpeed:(const Speed&)speed {
  _status.showSpeed(speed);
  [self showStatus];
}

- (void)showHalt:(const std::string&)reason atCycle:(long long)cycles {
  _status.showHalt(reason, cycles);
  [self showStatus];
  [self changeSize];
  [self.delegate altoCardDidShowHalt:self];
}

- (void)showActivity:(const ActivityReport&)report {
  if (_isOn) {
    [_activityView showReport:report];
  }
}

- (void)showStatus {
  _statusLabel.text              = stringOf(_status.text());
  _statusLabel.textColor         = _status.isWarning() ? RoomPalette.danger : RoomPalette.secondaryText;
  _activityPart.detailLabel.text = stringOf(_status.state());
}

- (void)showTheCountOfSheets {
  _sheetsPart.detailLabel.text = _printTrayView.countText;
}

- (void)printTrayDidGetASheet:(PrintTrayView*)tray {
  [self showTheCountOfSheets];
}

- (void)panelPartDidAskToFoldOrUnfold:(PanelPartView*)part {
  [PartsMotion move:self.shownParts by:^{
    [part foldOrUnfold];
    [self changeSize];
    [self.superview layoutIfNeeded];
  }];
}

- (void)activityViewDidChangeHeight:(ActivityView*)activityView {
  [self changeSize];
}

- (void)changeSize {
  [self setNeedsLayout];
  [self.delegate altoCardDidChangeSize:self];
}

- (NSURL*)screenshotFile {
  UIImage* screen = self.screenProvider();
  return screen == nil ? nil : [ShareSheet write:UIImagePNGRepresentation(screen) named:_screenshotName];
}

- (void)shareTheScreenshot {
  NSURL* file = self.screenshotFile;
  if (file != nil) {
    [ShareSheet share:@[ file ] from:_screenshotButton];
  }
}

- (void)askForPower {
  [self.delegate altoCard:self didAskForPower:!_isOn];
}

- (void)askToEnlarge {
  [self.delegate altoCardDidAskToEnlarge:self];
}

- (void)askToReduce {
  [self.delegate altoCardDidAskToReduce:self];
}

- (void)askToClose {
  [self.delegate altoCardDidAskToClose:self];
}

- (AltoCardLayout)layoutIn:(CGFloat)width {
  const int     tiles  = (int) self.shownTiles.count;
  const CGFloat texts  = AltoCardLayout(width, 0, tiles).statusFrame().width();
  const CGFloat status = ceil([_statusLabel sizeThatFits:CGSizeMake(texts, CGFLOAT_MAX)].height);
  return AltoCardLayout(width, status, tiles);
}

- (PartsStack)stackIn:(CGFloat)width {
  std::vector<PanelPart> parts;
  for (PanelPartView* part in self.shownParts) {
    parts.push_back([part partWithBodyOf:[self heightOf:part.body in:width]]);
  }
  return PartsStack(width, parts);
}

- (CGFloat)heightOf:(UIView*)body in:(CGFloat)width {
  return [body isKindOfClass:HelpView.class] ? ((HelpView*) body).contentHeight : [body sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height;
}

- (CGSize)sizeThatFits:(CGSize)size {
  const AltoCardLayout layout = [self layoutIn:size.width];
  const PartsStack     stack  = [self stackIn:layout.partsFrame(size.height).width()];
  return CGSizeMake(size.width, layout.heightWith(stack.height(), size.height));
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AltoCardLayout layout = [self layoutIn:self.bounds.size.width];
  _header.frame      = PageGeometry::cgRectOf(layout.headerFrame());
  _closeButton.frame = PageGeometry::cgRectOf(layout.closeFrame());
  _nameLabel.frame   = PageGeometry::cgRectOf(layout.nameFrame());
  _statusLabel.frame = PageGeometry::cgRectOf(layout.statusFrame());
  _parts.frame       = PageGeometry::cgRectOf(layout.partsFrame(self.bounds.size.height));
  [self placeTheTilesBy:layout];
  [self placeTheParts];
}

- (void)placeTheTilesBy:(const AltoCardLayout&)layout {
  int place = 0;
  for (TileButton* tile in self.shownTiles) {
    tile.frame = PageGeometry::cgRectOf(layout.tileFrame(place));
    place++;
  }
}

- (void)placeTheParts {
  const CGFloat    width = _parts.bounds.size.width;
  const PartsStack stack = [self stackIn:width];
  size_t           place = 0;
  for (PanelPartView* part in self.shownParts) {
    part.frame = PageGeometry::cgRectOf(stack.frame(place));
    place++;
  }
  _parts.contentSize = CGSizeMake(width, stack.height());
}

@end
