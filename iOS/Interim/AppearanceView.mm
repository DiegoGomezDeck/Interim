#import "AppearanceView.h"

#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "PageGeometry.hpp"
#import "SwitchRowView.h"

#include "panels/AppearanceLayout.hpp"
#include "panels/RoomButton.hpp"

static const NSUInteger BLACK_BORDER = 1;

static NSString* const TITLE_BARS             = @"Title bars";
static NSString* const WIRING                 = @"Cable and devices";
static NSString* const WIRING_DETAIL          = @"The Ethernet and what is plugged into each Alto";
static NSString* const HARDWARE_SOUND         = @"Sound of the hardware";
static NSString* const HARDWARE_SOUND_DETAIL  = @"The fans, the disks and the HyType of each Alto";
static NSString* const FANS_AND_MOTORS        = @"Fans and motors";
static NSString* const FANS_AND_MOTORS_DETAIL = @"The steady noise behind the rest";

@implementation AppearanceView {
  SwitchRowView* _titleBars;
  SwitchRowView* _wiring;
  SwitchRowView* _hardwareSound;
  SwitchRowView* _fansAndMotors;
  SwitchRowView* _roomButton;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _titleBars     = [[SwitchRowView alloc] initWithName:TITLE_BARS detail:@""];
    _wiring        = [[SwitchRowView alloc] initWithName:WIRING detail:WIRING_DETAIL];
    _hardwareSound = [[SwitchRowView alloc] initWithName:HARDWARE_SOUND detail:HARDWARE_SOUND_DETAIL];
    _fansAndMotors = [[SwitchRowView alloc] initWithName:FANS_AND_MOTORS detail:FANS_AND_MOTORS_DETAIL];
    _roomButton    = [[SwitchRowView alloc] initWithName:@(RoomButton::name().c_str()) detail:@(RoomButton::detail().c_str())];
    _altos         = [[LookChoiceSwatches alloc] initWithTitle:@"Altos" choices:[LookChoice altos]];
    _background    = [[LookChoiceSwatches alloc] initWithTitle:@"Background" choices:[LookChoice backgroundsAtScale:self.traitCollection.displayScale]];
    _border        = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
    [_border chooseAt:BLACK_BORDER];
    self.titleBarsSwitch.on     = YES;
    self.hardwareSoundSwitch.on = YES;
    self.fansAndMotorsSwitch.on = YES;
    self.roomButtonSwitch.on    = YES;
    self.offersWiring           = NO;
    for (UIView* piece in @[_titleBars, _wiring, _hardwareSound, _fansAndMotors, _roomButton, _altos, _background, _border]) {
      [self addSubview:piece];
    }
  }
  return self;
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

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, AppearanceLayout(size.width, _offersWiring).height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AppearanceLayout layout(self.bounds.size.width, _offersWiring);
  _titleBars.frame     = PageGeometry::cgRectOf(layout.titleBarsFrame());
  _wiring.frame        = PageGeometry::cgRectOf(layout.wiringFrame());
  _hardwareSound.frame = PageGeometry::cgRectOf(layout.hardwareSoundFrame());
  _fansAndMotors.frame = PageGeometry::cgRectOf(layout.fansAndMotorsFrame());
  _roomButton.frame    = PageGeometry::cgRectOf(layout.roomButtonFrame());
  _altos.frame         = PageGeometry::cgRectOf(layout.lookFrame(0));
  _background.frame    = PageGeometry::cgRectOf(layout.lookFrame(1));
  _border.frame        = PageGeometry::cgRectOf(layout.lookFrame(2));
}

@end
