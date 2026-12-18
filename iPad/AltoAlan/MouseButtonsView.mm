#import "MouseButtonsView.h"

#import "FingerButton.h"
#import "InputDevices_iPad.hpp"

static const CGFloat SPACING = 8;

@implementation MouseButtonsView {
  InputDevices_iPad* _input;
}

- (instancetype)initWithInput:(InputDevices_iPad*)input {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _input            = input;
    self.distribution = UIStackViewDistributionFillEqually;
    self.spacing      = SPACING;
    [self addButton:MouseButton::RED title:@"RED" color:UIColor.systemRedColor];
    [self addButton:MouseButton::YELLOW title:@"YELLOW" color:UIColor.systemYellowColor];
    [self addButton:MouseButton::BLUE title:@"BLUE" color:UIColor.systemBlueColor];
  }
  return self;
}

- (void)addButton:(MouseButton)mouseButton title:(NSString*)title color:(UIColor*)color {
  InputDevices_iPad*     input         = _input;
  UIButtonConfiguration* configuration = [UIButtonConfiguration tintedButtonConfiguration];
  configuration.title               = title;
  configuration.baseForegroundColor = color;
  configuration.baseBackgroundColor = color;
  UIButton* button  = [FingerButton buttonWithConfiguration:configuration primaryAction:nil];
  UIAction* press   = [UIAction actionWithHandler:^(UIAction* action) {
    input->mouseButtonDown(mouseButton);
  }];
  UIAction* release = [UIAction actionWithHandler:^(UIAction* action) {
    input->mouseButtonUp(mouseButton);
  }];
  [button addAction:press forControlEvents:UIControlEventTouchDown];
  [button addAction:release forControlEvents:UIControlEventTouchUpInside | UIControlEventTouchUpOutside | UIControlEventTouchCancel];
  [self addArrangedSubview:button];
}

@end
