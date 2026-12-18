#import "FingerButton.h"

@implementation FingerButton

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  if (touches.anyObject.type != UITouchTypeIndirectPointer) {
    [super touchesBegan:touches withEvent:event];
  }
}

@end
