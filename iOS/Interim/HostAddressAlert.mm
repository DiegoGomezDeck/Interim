#import "HostAddressAlert.h"

#include "HostAddress.hpp"

static NSString* const   TITLE  = @"Station number";
static NSString* const   ASKED  = @"This Alto's Ethernet host address on the cable, in octal from 1 to 375. Give each device its own: the other Alto reaches this one by typing it and #, as 102#.";
static NSString* const   START  = @"Start";
static NSString* const   CANCEL = @"Cancel";
static const std::string QUOTE  = "\"";

@implementation HostAddressAlert {
  __weak id<HostAddressAlertListener> _listener;
  UITextField*                        _field;
  UIAlertAction*                      _start;
}

- (instancetype)initWithProposal:(const std::string&)proposal listener:(id<HostAddressAlertListener>)listener {
  self = [super init];
  if (self) {
    _listener   = listener;
    _controller = [UIAlertController alertControllerWithTitle:TITLE message:ASKED preferredStyle:UIAlertControllerStyleAlert];
    [self addFieldProposing:[NSString stringWithUTF8String:proposal.c_str()]];
    [self addActions];
  }
  return self;
}

- (void)addFieldProposing:(NSString*)proposal {
  __weak HostAddressAlert* weakSelf = self;
  [_controller addTextFieldWithConfigurationHandler:^(UITextField* field) {
    field.text         = proposal;
    field.keyboardType = UIKeyboardTypeNumberPad;
    [field addTarget:weakSelf action:@selector(textDidChange) forControlEvents:UIControlEventEditingChanged];
  }];
  _field = _controller.textFields.firstObject;
}

- (void)addActions {
  __weak HostAddressAlert* weakSelf = self;
  _start = [UIAlertAction actionWithTitle:START style:UIAlertActionStyleDefault handler:^(UIAlertAction* action) {
    [weakSelf choose];
  }];
  [_controller addAction:[UIAlertAction actionWithTitle:CANCEL style:UIAlertActionStyleCancel handler:nil]];
  [_controller addAction:_start];
  _controller.preferredAction = _start;
}

- (void)textDidChange {
  const std::string typed = [self typed];
  _start.enabled          = HostAddress::isHostAddress(typed);
  _controller.message     = _start.enabled ? ASKED : [NSString stringWithUTF8String:HostAddress::complaintAbout(QUOTE + typed + QUOTE).c_str()];
}

- (void)choose {
  [_listener hostAddressAlert:self didChoose:HostAddress::of([self typed])];
}

- (std::string)typed {
  return _field.text.length > 0 ? _field.text.UTF8String : "";
}

@end
