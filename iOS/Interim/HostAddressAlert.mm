#import "HostAddressAlert.h"

#import "QuestionViewController.h"

#include "HostAddress.hpp"

static NSString* const   TITLE  = @"Station number";
static NSString* const   ASKED  = @"This Alto's Ethernet host address on the cable, in octal from 1 to 375. Give each device its own: the other Alto reaches this one by typing it and #, as 102#.";
static NSString* const   START  = @"Start";
static NSString* const   CANCEL = @"Cancel";
static const std::string QUOTE  = "\"";

@implementation HostAddressAlert {
  __weak id<HostAddressAlertListener> _listener;
  UITextField*                        _field;
  QuestionAnswer*                     _start;
}

- (instancetype)initWithProposal:(const std::string&)proposal listener:(id<HostAddressAlertListener>)listener {
  self = [super init];
  if (self) {
    _listener   = listener;
    _controller = [[QuestionViewController alloc] initWithTitle:TITLE message:ASKED];
    [self addFieldProposing:[NSString stringWithUTF8String:proposal.c_str()]];
    [self addActions];
  }
  return self;
}

- (void)addFieldProposing:(NSString*)proposal {
  _field              = [_controller askForTextLike:proposal];
  _field.keyboardType = UIKeyboardTypeNumberPad;
  [_field addTarget:self action:@selector(textDidChange) forControlEvents:UIControlEventEditingChanged];
}

- (void)addActions {
  __weak HostAddressAlert* weakSelf = self;
  [_controller offer:CANCEL andThen:^{}];
  _start = [_controller offerFirst:START andThen:^{
    [weakSelf choose];
  }];
}

- (void)textDidChange {
  const std::string typed = [self typed];
  _start.button.enabled   = HostAddress::isHostAddress(typed);
  _controller.message     = _start.button.enabled ? ASKED : [NSString stringWithUTF8String:HostAddress::complaintAbout(QUOTE + typed + QUOTE).c_str()];
}

- (void)choose {
  [_listener hostAddressAlert:self didChoose:HostAddress::of([self typed])];
}

- (std::string)typed {
  return _field.text.length > 0 ? _field.text.UTF8String : "";
}

@end
