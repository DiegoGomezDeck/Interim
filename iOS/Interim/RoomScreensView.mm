#import "RoomScreensView.h"

#import "AltoCardView.h"
#import "AltoDrawingView.h"
#import "CableSignalView.h"
#import "DeviceLightsView.h"
#import "DrawnDevicesView.h"
#import "HelpPlacesView.h"
#import "HyTypePaperView.h"
#import "AltoScreenView.h"
#import "AltoSpeedView.h"
#import "AltoTitleView.h"
#import "PageGeometry.hpp"
#import "PanelButtonView.h"
#import "PrinterSheetsView.h"
#import "RoomPalette.h"
#import "RoomSchematicView.h"

#include "panels/AltoCardLayout.hpp"
#include "panels/PageAboveKeyboard.hpp"
#include "room/AltoLights.hpp"
#include "room/CableLight.hpp"
#include "room/PinchGesture.hpp"
#include "room/RoomStage.hpp"
#include "room/RoomStop.hpp"
#include "room/ScreenPlacement.hpp"

#include <optional>

static const NSTimeInterval MOVE_SECONDS = 0.3;
static const CGFloat        CARD_MARGINS = 8;

@interface RoomScreensView () <AltoCardViewDelegate, UIGestureRecognizerDelegate>
@end

@implementation RoomScreensView {
  NSArray<AltoScreenView*>*    _screenViews;
  NSArray<AltoCardView*>*      _cards;
  std::shared_ptr<RoomStage>   _stage;
  PinchGesture                 _fingers;
  std::optional<int>           _toldFocus;
  RoomSchematicView*           _schematicView;
  CableSignalView*             _signalView;
  std::unique_ptr<CableLight>  _cableLight;
  AltoDrawingView*             _drawingView;
  DrawnDevicesView*            _devicesView;
  NSArray<PrinterSheetsView*>* _sheetsViews;
}

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews titles:(NSArray<AltoTitleView*>*)titles cards:(NSArray<AltoCardView*>*)cards stage:(std::shared_ptr<RoomStage>)stage {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _screenViews         = screenViews;
    _cards               = cards;
    _stage               = stage;
    _toldFocus           = stage->focused();
    _titleViews          = titles;
    _panelButton         = [PanelButtonView button];
    _schematicView       = [[RoomSchematicView alloc] initWithFrame:CGRectZero];
    _signalView          = [[CableSignalView alloc] initWithFrame:CGRectZero];
    _cableLight          = std::make_unique<CableLight>((int) screenViews.count);
    _drawingView         = [[AltoDrawingView alloc] initWithFrame:CGRectZero];
    _devicesView         = [[DrawnDevicesView alloc] initWithFrame:CGRectZero];
    _helpPlacesView      = [[HelpPlacesView alloc] initWithFrame:CGRectZero];
    _sheetsViews         = [RoomScreensView sheetsOf:cards titles:titles];
    _aloneColor          = UIColor.blackColor;
    self.backgroundColor = UIColor.clearColor;
    _showsTitles         = YES;
    _showsRoomButton     = YES;
    _stage->showPanelButton(true);
    for (NSArray<UIView*>* views in @[@[_schematicView, _signalView, _drawingView, _devicesView, _helpPlacesView], _sheetsViews, screenViews, _titleViews, @[_panelButton], cards]) {
      for (UIView* view in views) {
        [self addSubview:view];
      }
    }
    for (AltoCardView* card in cards) {
      card.delegate = self;
      card.hidden   = YES;
    }
    [self listenToTheTitles];
    [self listenToThePrinters];
    [self listenToThePowerOnButtons];
    [self listenToThePower];
    [self listenWith:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(roomTapped:)]];
    [self listenWith:[[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(roomPinched:)]];
  }
  return self;
}

+ (NSArray<PrinterSheetsView*>*)sheetsOf:(NSArray<AltoCardView*>*)cards titles:(NSArray<AltoTitleView*>*)titles {
  NSMutableArray<PrinterSheetsView*>* sheets = [NSMutableArray array];
  for (NSUInteger machine = 0; machine < cards.count; machine++) {
    [sheets addObject:[[PrinterSheetsView alloc] initWithTray:cards[machine].printTrayView name:titles[machine].nameButton.accessibilityLabel]];
  }
  return sheets;
}

- (void)listenWith:(UIGestureRecognizer*)recognizer {
  recognizer.delegate = self;
  [self addGestureRecognizer:recognizer];
}

- (void)listenToTheTitles {
  for (AltoTitleView* title in _titleViews) {
    const NSInteger machine = (NSInteger) [_titleViews indexOfObject:title];
    title.nameButton.tag    = machine;
    title.speedView.tag     = machine;
    title.enlargeButton.tag = machine;
    [title.nameButton addTarget:self action:@selector(titleTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
    [title.speedView addTarget:self action:@selector(titleTapped:) forControlEvents:UIControlEventTouchUpInside];
    [title.enlargeButton addTarget:self action:@selector(enlargeTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
    [title.reduceButton addTarget:self action:@selector(reduce) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)listenToThePrinters {
  NSArray<AltoCardView*>* cards = _cards;
  _helpPlacesView.trayProvider = ^(int machine) {
    return cards[(NSUInteger) machine].printTrayView;
  };
  for (PrinterSheetsView* sheets in _sheetsViews) {
    sheets.openButton.tag = (NSInteger) [_sheetsViews indexOfObject:sheets];
    [sheets.openButton addTarget:self action:@selector(sheetsTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)sheetsTapped:(UIButton*)button {
  [_helpPlacesView touchPrinterOf:(int) button.tag from:button];
}

- (void)listenToThePowerOnButtons {
  for (AltoScreenView* screen in _screenViews) {
    const NSUInteger machine = [_screenViews indexOfObject:screen];
    screen.powerOnButton.tag                = (NSInteger) machine;
    screen.powerOnButton.accessibilityLabel = [NSString stringWithFormat:@"Power on, %@", _titleViews[machine].nameButton.accessibilityLabel];
    [screen.powerOnButton addTarget:self action:@selector(powerOnTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
}

- (void)listenToThePower {
  __weak RoomScreensView* weakSelf = self;
  for (AltoScreenView* screen in _screenViews) {
    screen.powerListener = ^{
      [weakSelf setNeedsLayout];
    };
  }
}

- (void)tellThePowerToTheStage {
  for (NSUInteger machine = 0; machine < _screenViews.count; machine++) {
    _stage->showPower((int) machine, _screenViews[machine].isOn);
  }
}

- (BOOL)hasOverview {
  return _screenViews.count > 1;
}

- (BOOL)offersWiring {
  return _stage->isWired();
}

- (BOOL)showsWiring {
  [self fitTheStage];
  return _stage->isWiringShown();
}

- (void)setShowsWiring:(BOOL)showsWiring {
  _stage->showWiring(showsWiring);
  [self showTheStage];
}

- (void)setPortrait:(AltoPortrait)portrait {
  _portrait = portrait;
  _stage->drawAltosAs(portrait);
  [self showTheStage];
}

- (void)choosePortrait:(AltoPortrait)portrait {
  _portrait = portrait;
  _stage->choosePortrait(portrait);
  [self showTheStage];
}

- (void)fitTheStage {
  const PageRect page = PageGeometry::rectOf(self.bounds);
  _stage->resize(page, page, self.traitCollection.displayScale);
}

- (void)setShowsTitles:(BOOL)showsTitles {
  _showsTitles = showsTitles;
  [self showWhatIsChosen];
}

- (void)setShowsRoomButton:(BOOL)showsRoomButton {
  _showsRoomButton = showsRoomButton;
  [self showWhatIsChosen];
}

- (void)showWhatIsChosen {
  _stage->showTitleBars(_showsTitles);
  _stage->showPanelButton(_showsRoomButton);
  [self showTheStage];
}

- (void)setBorderColor:(UIColor*)borderColor {
  _borderColor = borderColor;
  [self setNeedsLayout];
}

- (void)setAloneColor:(UIColor*)aloneColor {
  _aloneColor = aloneColor;
  [self setNeedsLayout];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  [self fitTheStage];
  [self tellThePowerToTheStage];
  const ScreenPlacement placement = _stage->placement();
  self.backgroundColor = [self isAlone] ? _aloneColor : UIColor.clearColor;
  for (NSUInteger machine = 0; machine < _screenViews.count; machine++) {
    [self placeMachine:machine by:placement];
  }
  _schematicView.frame = self.bounds;
  _signalView.frame    = self.bounds;
  _drawingView.frame   = self.bounds;
  _devicesView.frame   = self.bounds;
  _helpPlacesView.frame = self.bounds;
  _panelButton.frame   = PageGeometry::cgRectOf(_stage->panelButton());
  _panelButton.alpha   = _showsRoomButton ? 1 : 0;
  [_schematicView showSchematic:_stage->schematic()];
  [_signalView placeLine:_stage->schematic().signalLine()];
  [_drawingView showBoxes:_stage->drawing()];
  [_devicesView showDevices:_stage->drawnDevices()];
  [_helpPlacesView placeHelp:_stage->helpPlaces()];
  [self placeTheLights];
  [self placeTheSheets];
  [self placeThePapers];
  [self placeTheCardBy:placement];
}

- (void)setLightsViews:(NSArray<DeviceLightsView*>*)lightsViews {
  for (DeviceLightsView* view in _lightsViews) {
    [view removeFromSuperview];
  }
  _lightsViews = [lightsViews copy];
  for (DeviceLightsView* view in _lightsViews) {
    [self insertSubview:view aboveSubview:_devicesView];
  }
  [self listenToTheTransceivers];
  [self setNeedsLayout];
}

- (void)listenToTheTransceivers {
  __weak RoomScreensView* weakSelf = self;
  for (DeviceLightsView* view in _lightsViews) {
    const int machine = (int) [_lightsViews indexOfObject:view];
    view.workListener = ^(const AltoLights& work) {
      [weakSelf showTransceiver:work.work(AltoLights::TRANSCEIVER) ofMachine:machine];
    };
  }
}

- (void)showTransceiver:(DeviceWork)work ofMachine:(int)machine {
  _cableLight->show(machine, work);
  [_signalView showLight:*_cableLight];
}

- (void)setPaperViews:(NSArray<HyTypePaperView*>*)paperViews {
  for (HyTypePaperView* view in _paperViews) {
    [view removeFromSuperview];
  }
  _paperViews = [paperViews copy];
  for (HyTypePaperView* view in _paperViews) {
    [self insertSubview:view aboveSubview:_devicesView];
  }
  [self setNeedsLayout];
}

- (void)placeThePapers {
  std::vector<std::optional<TypingPlace>> places(_paperViews.count);
  for (const TypingPlace& place : _stage->typingPlaces()) {
    if ((NSUInteger) place.machine() < _paperViews.count) {
      places[(size_t) place.machine()] = place;
    }
  }
  for (NSUInteger machine = 0; machine < _paperViews.count; machine++) {
    _paperViews[machine].frame = self.bounds;
    [_paperViews[machine] placeAt:places[machine]];
  }
}

- (void)placeTheLights {
  std::vector<std::vector<DeviceLight>> lights(_lightsViews.count);
  for (const DeviceLight& light : _stage->lights()) {
    if ((NSUInteger) light.machine() < _lightsViews.count) {
      lights[(size_t) light.machine()].push_back(light);
    }
  }
  for (NSUInteger machine = 0; machine < _lightsViews.count; machine++) {
    _lightsViews[machine].frame = self.bounds;
    [_lightsViews[machine] placeLights:lights[machine]];
  }
}

- (void)placeTheSheets {
  std::vector<std::optional<PrintedSheets>> places(_sheetsViews.count);
  for (const PrintedSheets& sheets : _stage->printedSheets()) {
    places[(size_t) sheets.machine()] = sheets;
  }
  for (NSUInteger machine = 0; machine < _sheetsViews.count; machine++) {
    _sheetsViews[machine].frame = self.bounds;
    [_sheetsViews[machine] placeSheets:places[machine]];
  }
}

- (void)showPaused:(BOOL)paused {
  for (DeviceLightsView* view in _lightsViews) {
    view.paused = paused;
  }
}

- (BOOL)isAlone {
  return _stage->stop() == RoomStop::ALONE;
}

- (void)placeMachine:(NSUInteger)machine by:(const ScreenPlacement&)placement {
  AltoScreenView* screen  = _screenViews[machine];
  AltoTitleView*  title   = _titleViews[machine];
  const BOOL      shown   = placement.shows((int) machine);
  const BOOL      focused = _stage->focused() == (int) machine;
  screen.alpha = shown ? 1 : 0;
  title.alpha  = shown && _showsTitles ? 1 : 0;
  screen.powerOnButton.alpha = _showsRoomButton ? 1 : 0;
  [screen showBorderOf:_borderColor];
  [title showBorderOf:_borderColor];
  [title showFocused:focused];
  [self offerTheSizesOf:(int) machine];
  if (shown) {
    screen.frame = PageGeometry::cgRectOf(placement.frameOf((int) machine));
    [self place:title ofMachine:(int) machine by:placement];
  }
}

- (void)offerTheSizesOf:(int)machine {
  const BOOL larger  = _stage->canEnlarge();
  const BOOL smaller = _stage->canReduce(machine);
  const BOOL largest = _stage->isTheLargest(machine);
  [_titleViews[(NSUInteger) machine] offerLarger:larger smaller:smaller largest:largest alone:[self isAlone]];
  [_cards[(NSUInteger) machine] offerLarger:larger smaller:smaller largest:largest alone:[self isAlone]];
}

- (void)place:(AltoTitleView*)title ofMachine:(int)machine by:(const ScreenPlacement&)placement {
  if (_stage->hasNamesOnTheMonitors()) {
    [title stickOn:PageGeometry::cgRectOf(placement.framesOf(machine).monitor())];
    return;
  }
  [title placeIn:PageGeometry::cgRectOf(placement.titleOf(machine)) turned:placement.hasTurnedTitle(machine)];
}

- (void)placeTheCardBy:(const ScreenPlacement&)placement {
  if (_openCard == nil) {
    return;
  }
  const int machine = (int) [_cards indexOfObject:_openCard];
  if (!placement.shows(machine)) {
    [self showCard:nil];
    return;
  }
  const CGSize available = CGSizeMake(AltoCardLayout::widthIn(self.bounds.size.width), MAX(0, self.bounds.size.height - CARD_MARGINS));
  const CGSize size      = [_openCard sizeThatFits:available];
  _openCard.frame = PageGeometry::cgRectOf(_stage->cardOf(machine, PageGeometry::sizeOf(size)));
}

- (void)showCard:(AltoCardView*)card {
  _openCard = card;
  [self tellThatTheCardOpens];
  for (AltoCardView* one in _cards) {
    one.hidden = one != card;
  }
  [self setNeedsLayout];
}

- (void)tellThatTheCardOpens {
  if (_openCard != nil) {
    [self.delegate roomScreens:self willOpenCard:_openCard ofMachine:(NSInteger) [_cards indexOfObject:_openCard]];
  }
}

- (void)openCardOfMachine:(NSInteger)machine {
  [self showCard:_cards[(NSUInteger) machine]];
}

- (void)titleTapped:(UIControl*)part {
  AltoCardView* card = _cards[(NSUInteger) part.tag];
  [self showCard:card == _openCard ? nil : card];
}

- (void)enlargeTapped:(UIButton*)enlarge {
  [self enlargeMachine:(int) enlarge.tag];
}

- (void)enlargeMachine:(int)machine {
  _stage->enlarge(machine);
  [self showTheStage];
}

- (void)reduce {
  _stage->reduce();
  [self showTheStage];
}

- (void)powerOnTapped:(UIButton*)powerOn {
  [self.delegate roomScreens:self didAskForPower:YES ofMachine:powerOn.tag];
}

- (void)altoCard:(AltoCardView*)card didAskForPower:(BOOL)on {
  [self.delegate roomScreens:self didAskForPower:on ofMachine:(NSInteger) [_cards indexOfObject:card]];
}

- (void)altoCardDidAskToClose:(AltoCardView*)card {
  [self showCard:nil];
}

- (void)altoCardDidAskToEnlarge:(AltoCardView*)card {
  [self showCard:nil];
  [self enlargeMachine:(int) [_cards indexOfObject:card]];
}

- (void)altoCardDidAskToReduce:(AltoCardView*)card {
  [self showCard:nil];
  [self reduce];
}

- (void)altoCardDidChangeSize:(AltoCardView*)card {
  if (card == _openCard) {
    [self setNeedsLayout];
  }
}

- (void)altoCardDidShowHalt:(AltoCardView*)card {
  [self showCard:card];
}

- (BOOL)gestureRecognizer:(UIGestureRecognizer*)recognizer shouldReceiveTouch:(UITouch*)touch {
  return ![touch.view isDescendantOfView:_panelButton] && ![self isOnATitleOrTheCard:touch.view] && ![self isOnAPowerOnButton:touch.view] && ![self isTap:recognizer onTheFocusedScreen:touch.view] && ![self isTap:recognizer onAHelpPlace:touch.view];
}

- (BOOL)isTap:(UIGestureRecognizer*)recognizer onTheFocusedScreen:(UIView*)view {
  return [recognizer isKindOfClass:UITapGestureRecognizer.class] && _stage->focused().has_value() && [view isDescendantOfView:_screenViews[(NSUInteger) *_stage->focused()]];
}

- (BOOL)isTap:(UIGestureRecognizer*)recognizer onAHelpPlace:(UIView*)view {
  return [recognizer isKindOfClass:UITapGestureRecognizer.class] && [view isDescendantOfView:_helpPlacesView];
}

- (BOOL)isOnATitleOrTheCard:(UIView*)view {
  for (AltoTitleView* title in _titleViews) {
    if ([view isDescendantOfView:title]) {
      return YES;
    }
  }
  return _openCard != nil && [view isDescendantOfView:_openCard];
}

- (BOOL)isOnAPowerOnButton:(UIView*)view {
  for (AltoScreenView* screen in _screenViews) {
    if ([view isDescendantOfView:screen.powerOnButton]) {
      return YES;
    }
  }
  return NO;
}

- (void)roomTapped:(UITapGestureRecognizer*)tap {
  [self tapAt:[tap locationInView:self]];
}

- (void)tapAt:(CGPoint)point {
  if (_stage->tap(PageGeometry::pointOf(point))) {
    [self showTheStage];
  }
}

- (void)roomPinched:(UIPinchGestureRecognizer*)pinch {
  if (pinch.state == UIGestureRecognizerStateBegan) {
    _fingers.began();
  }
  if (_stage->turn(_fingers.changed(pinch.scale), PageGeometry::pointOf([pinch locationInView:self]))) {
    [self showTheStage];
  }
}

- (BOOL)hasAScreenAt:(CGPoint)point {
  return _stage->placement().machineAt(PageGeometry::pointOf(point)).has_value();
}

- (void)focusMachine:(NSInteger)machine {
  if (_stage->focus((int) machine)) {
    [self showTheStage];
  }
}

- (void)showOverview {
  _stage->showOverview();
  [self showCard:nil];
  [self showTheStage];
}

- (void)closeTheCardOfTheAltoThatHadTheFocus {
  if (_toldFocus.has_value() && _openCard == _cards[(NSUInteger) *_toldFocus]) {
    [self showCard:nil];
  }
}

- (void)showTheStage {
  [self setNeedsLayout];
  [self moveToTheirPlaces];
  if (_toldFocus != _stage->focused()) {
    [self closeTheCardOfTheAltoThatHadTheFocus];
    _toldFocus = _stage->focused();
    [self showWhereTheFocusIs];
    [self.delegate roomScreensDidChangeFocus:self];
  }
}

- (void)showWhereTheFocusIs {
  if (!_showsTitles && _toldFocus.has_value()) {
    [_screenViews[(NSUInteger) *_toldFocus] flashBorderOf:RoomPalette.accent];
  }
}

- (void)moveToTheirPlaces {
  if (UIAccessibilityIsReduceMotionEnabled()) {
    return;
  }
  [UIView animateWithDuration:MOVE_SECONDS animations:^{
    [self layoutIfNeeded];
  }];
}

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free {
  return PageGeometry::cgRectOf(PageAboveKeyboard::of(PageGeometry::rectOf(page), PageGeometry::rectOf(free)));
}

@end
