#import "KeyPressFake.h"

@interface KeyFake : UIKey
@property(nonatomic) UIKeyboardHIDUsage usage;
@end

@implementation KeyFake

- (UIKeyboardHIDUsage)keyCode {
  return self.usage;
}

@end

@implementation KeyPressFake {
  KeyFake* _key;
}

- (instancetype)initWithKeyCode:(UIKeyboardHIDUsage)keyCode {
  self = [super init];
  if (self) {
    _key       = [[KeyFake alloc] init];
    _key.usage = keyCode;
  }
  return self;
}

- (UIKey*)key {
  return _key;
}

@end
