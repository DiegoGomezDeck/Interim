#import "DeskPartsView.h"

#import "PageGeometry.hpp"

@implementation DeskPartsView {
  std::vector<DeskPart> _parts;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _buttons             = @[];
    self.backgroundColor = UIColor.clearColor;
  }
  return self;
}

- (UIView*)hitTest:(CGPoint)point withEvent:(UIEvent*)event {
  UIView* hit = [super hitTest:point withEvent:event];
  return hit == self ? nil : hit;
}

- (void)placeParts:(const std::vector<DeskPart>&)parts {
  if (parts == _parts) {
    return;
  }
  _parts = parts;
  [_buttons makeObjectsPerformSelector:@selector(removeFromSuperview)];
  NSMutableArray<UIButton*>* buttons = [NSMutableArray array];
  for (const DeskPart& part : parts) {
    [buttons addObject:[self buttonOf:part]];
  }
  _buttons = [buttons copy];
}

- (UIButton*)buttonOf:(const DeskPart&)part {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeCustom];
  button.frame                     = PageGeometry::cgRectOf(part.button());
  button.accessibilityLabel        = @(part.label().c_str());
  button.pointerInteractionEnabled = YES;
  [button addTarget:self action:@selector(partTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
  [self addSubview:button];
  return button;
}

- (void)partTapped:(UIButton*)button {
  if (self.helpListener != nil) {
    self.helpListener(@(_parts[[_buttons indexOfObject:button]].section().c_str()));
  }
}

@end
