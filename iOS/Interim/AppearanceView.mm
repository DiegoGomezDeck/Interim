#import "AppearanceView.h"

#import "FoldButton.h"
#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "ProposalMark.h"
#import "RoomPalette.h"
#import "SwitchRowView.h"

#include "SetupSetting.hpp"
#include "panels/AppearanceLayout.hpp"
#include "panels/RoomButton.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"

#include <string>
#include <vector>

static const CGFloat LINE_WIDTH = 1;
static const CGFloat TITLE_SIZE = 15;
static const CGFloat DIMMED     = 0.55;

static NSString* const TITLE_BARS             = @"Title bars";
static NSString* const WIRING                 = @"Cable and devices";
static NSString* const WIRING_DETAIL          = @"The Ethernet and what is plugged into each Alto";
static NSString* const HARDWARE_SOUND         = @"Sound of the hardware";
static NSString* const HARDWARE_SOUND_DETAIL  = @"The fans, the disks and the printers of each Alto";
static NSString* const FANS_AND_MOTORS        = @"Fans and motors";
static NSString* const FANS_AND_MOTORS_DETAIL = @"The steady noise behind the rest";
static NSString* const BACKGROUND_AND_BORDER  = @"Background and border";

@implementation AppearanceView {
  SwitchRowView* _titleBars;
  SwitchRowView* _wiring;
  SwitchRowView* _hardwareSound;
  SwitchRowView* _fansAndMotors;
  SwitchRowView* _roomButton;
  UIView*        _line;

  NSMutableDictionary<NSString*, ProposalMark*>* _marks;
  BOOL                                           _isShowing;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _titleBars                 = [[SwitchRowView alloc] initWithName:TITLE_BARS detail:@""];
    _wiring                    = [[SwitchRowView alloc] initWithName:WIRING detail:WIRING_DETAIL];
    _hardwareSound             = [[SwitchRowView alloc] initWithName:HARDWARE_SOUND detail:HARDWARE_SOUND_DETAIL];
    _fansAndMotors             = [[SwitchRowView alloc] initWithName:FANS_AND_MOTORS detail:FANS_AND_MOTORS_DETAIL];
    _roomButton                = [[SwitchRowView alloc] initWithName:@(RoomButton::name().c_str()) detail:@(RoomButton::detail().c_str())];
    _altos                     = [[LookChoiceSwatches alloc] initWithTitle:@"Altos" choices:[LookChoice altos]];
    _line                      = [[UIView alloc] initWithFrame:CGRectZero];
    _backgroundAndBorderButton = [FoldButton foldButtonTitled:BACKGROUND_AND_BORDER size:TITLE_SIZE];
    _background                = [[LookChoiceSwatches alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _border                    = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    [_backgroundAndBorderButton addTarget:self action:@selector(foldOrUnfoldTheBackgroundAndTheBorder) forControlEvents:UIControlEventPrimaryActionTriggered];
    _marks                     = [NSMutableDictionary dictionary];
    _line.backgroundColor      = RoomPalette.line;
    self.offersWiring          = NO;
    [self showOrHideTheBackgroundAndTheBorder];
    [self showValues:SetupValues::ofInterim()];
    [self followTheControls];
    for (UIView* piece in @[_titleBars, _wiring, _hardwareSound, _fansAndMotors, _roomButton, _altos, _line, _backgroundAndBorderButton, _background, _border]) {
      [self addSubview:piece];
    }
  }
  return self;
}

- (void)followTheControls {
  for (UIControl* control in @[self.titleBarsSwitch, self.wiringSwitch, self.hardwareSoundSwitch, self.fansAndMotorsSwitch, self.roomButtonSwitch, _altos, _background, _border]) {
    [control addTarget:self action:@selector(changed) forControlEvents:UIControlEventValueChanged];
  }
}

- (void)changed {
  if (_isShowing) {
    return;
  }
  [self dimTheFansAndMotors];
  if (self.changeListener != nil) {
    self.changeListener();
  }
}

- (void)dimTheFansAndMotors {
  self.fansAndMotorsSwitch.enabled = self.hardwareSoundSwitch.on;
  _fansAndMotors.alpha             = self.hardwareSoundSwitch.on ? 1 : DIMMED;
}

- (SetupValues)values {
  return SetupValues()
      .withSwitch(SetupSetting::TITLE_BARS, self.titleBarsSwitch.on)
      .withSwitch(SetupSetting::CABLE_AND_DEVICES, self.wiringSwitch.on)
      .withSwitch(SetupSetting::HARDWARE_SOUND, self.hardwareSoundSwitch.on)
      .withSwitch(SetupSetting::FANS_AND_MOTORS, self.fansAndMotorsSwitch.on)
      .withSwitch(SetupSetting::ROOM_BUTTON, self.roomButtonSwitch.on)
      .with(SetupSetting::ALTOS, [self wordOf:SetupSetting::ALTOS in:_altos])
      .with(SetupSetting::BACKGROUND, [self wordOf:SetupSetting::BACKGROUND in:_background])
      .with(SetupSetting::BORDER, [self wordOf:SetupSetting::BORDER in:_border]);
}

- (std::string)wordOf:(const std::string&)setting in:(LookChoiceSwatches*)swatches {
  return SetupSetting::named(setting).words().at((size_t) swatches.chosenIndex);
}

- (void)showValues:(const SetupValues&)values {
  _isShowing                  = YES;
  self.titleBarsSwitch.on     = values.isOn(SetupSetting::TITLE_BARS);
  self.wiringSwitch.on        = values.isOn(SetupSetting::CABLE_AND_DEVICES);
  self.hardwareSoundSwitch.on = values.isOn(SetupSetting::HARDWARE_SOUND);
  self.fansAndMotorsSwitch.on = values.isOn(SetupSetting::FANS_AND_MOTORS);
  self.roomButtonSwitch.on    = values.isOn(SetupSetting::ROOM_BUTTON);
  [self choose:SetupSetting::ALTOS in:_altos of:values];
  [self choose:SetupSetting::BACKGROUND in:_background of:values];
  [self choose:SetupSetting::BORDER in:_border of:values];
  [self dimTheFansAndMotors];
  _isShowing = NO;
}

- (void)choose:(const std::string&)setting in:(LookChoiceSwatches*)swatches of:(const SetupValues&)values {
  [swatches chooseAt:(NSUInteger) SetupSetting::named(setting).indexOf(values.word(setting))];
}

- (void)markWhatDiffersIn:(const RoomSetup&)setup text:(const SetupText&)text {
  [self withdrawTheMarks];
  for (const SetupSetting& setting : SetupSetting::all()) {
    if (setup.differs(setting.name())) {
      [self mark:setting.name() with:[NSString stringWithUTF8String:text.proposed(setup, setting.name()).c_str()]];
    }
  }
  if (setup.staysOff(SetupSetting::HARDWARE_SOUND)) {
    [_hardwareSound showWarning:[NSString stringWithUTF8String:text.staysOff().c_str()]];
  }
  if (setup.staysOff(SetupSetting::FANS_AND_MOTORS)) {
    [_fansAndMotors showWarning:[NSString stringWithUTF8String:text.staysOff().c_str()]];
  }
  if (setup.differs(SetupSetting::BACKGROUND) || setup.differs(SetupSetting::BORDER)) {
    _backgroundAndBorderButton.open = YES;
  }
  [self showOrHideTheBackgroundAndTheBorder];
  [self setNeedsLayout];
}

- (void)mark:(const std::string&)setting with:(NSString*)proposal {
  ProposalMark* mark = [[ProposalMark alloc] initWithProposal:proposal];
  _marks[[NSString stringWithUTF8String:setting.c_str()]] = mark;
  [self insertSubview:mark.ground atIndex:0];
  [self addSubview:mark.label];
}

- (void)withdrawTheMarks {
  for (ProposalMark* mark in _marks.allValues) {
    [mark.ground removeFromSuperview];
    [mark.label removeFromSuperview];
  }
  [_marks removeAllObjects];
  [_hardwareSound showWarning:nil];
  [_fansAndMotors showWarning:nil];
  [self setNeedsLayout];
}

- (std::vector<std::string>)marked {
  std::vector<std::string> marked;
  for (NSString* setting in _marks) {
    marked.push_back(setting.UTF8String);
  }
  return marked;
}

- (UISwitch*)titleBarsSwitch {
  return _titleBars.control;
}

- (UISwitch*)wiringSwitch {
  return _wiring.control;
}

- (UISwitch*)hardwareSoundSwitch {
  return _hardwareSound.control;
}

- (UISwitch*)fansAndMotorsSwitch {
  return _fansAndMotors.control;
}

- (UISwitch*)roomButtonSwitch {
  return _roomButton.control;
}

- (void)setOffersWiring:(BOOL)offersWiring {
  _offersWiring  = offersWiring;
  _wiring.hidden = !offersWiring;
  [self setNeedsLayout];
}

- (void)foldOrUnfoldTheBackgroundAndTheBorder {
  _backgroundAndBorderButton.open = !_backgroundAndBorderButton.open;
  [self showOrHideTheBackgroundAndTheBorder];
  if (self.heightListener != nil) {
    self.heightListener();
  }
}

- (void)showOrHideTheBackgroundAndTheBorder {
  _background.hidden = !_backgroundAndBorderButton.open;
  _border.hidden     = !_backgroundAndBorderButton.open;
  for (const std::string& setting : { SetupSetting::BACKGROUND, SetupSetting::BORDER }) {
    ProposalMark* mark = _marks[[NSString stringWithUTF8String:setting.c_str()]];
    mark.ground.hidden = !_backgroundAndBorderButton.open;
    mark.label.hidden  = !_backgroundAndBorderButton.open;
  }
}

- (AppearanceLayout)layoutIn:(CGFloat)width {
  return AppearanceLayout(width, _offersWiring, _backgroundAndBorderButton.open, [self marked]);
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, [self layoutIn:size.width].height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout = [self layoutIn:self.bounds.size.width];
  const CGRect           title  = PageGeometry::cgRectOf(layout.backgroundAndBorderFrame());
  _titleBars.frame                 = PageGeometry::cgRectOf(layout.titleBarsFrame());
  _wiring.frame                    = PageGeometry::cgRectOf(layout.wiringFrame());
  _hardwareSound.frame             = PageGeometry::cgRectOf(layout.hardwareSoundFrame());
  _fansAndMotors.frame             = PageGeometry::cgRectOf(layout.fansAndMotorsFrame());
  _roomButton.frame                = PageGeometry::cgRectOf(layout.roomButtonFrame());
  _altos.frame                     = PageGeometry::cgRectOf(layout.altosFrame());
  _line.frame                      = CGRectMake(0, CGRectGetMinY(title), self.bounds.size.width, LINE_WIDTH);
  _backgroundAndBorderButton.frame = title;
  _background.frame                = PageGeometry::cgRectOf(layout.backgroundFrame());
  _border.frame                    = PageGeometry::cgRectOf(layout.borderFrame());
  [_marks enumerateKeysAndObjectsUsingBlock:^(NSString* setting, ProposalMark* mark, BOOL* stop) {
    [mark placeIn:PageGeometry::cgRectOf(layout.markFrame(setting.UTF8String)) ground:PageGeometry::cgRectOf(layout.groundFrame(setting.UTF8String))];
  }];
}

@end
