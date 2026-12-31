#import "HelpPlacesView.h"

#import "PageGeometry.hpp"

@implementation HelpPlacesView {
  std::vector<HelpPlace> _places;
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

- (void)placeHelp:(const std::vector<HelpPlace>&)places {
  if (places == _places) {
    return;
  }
  _places = places;
  [_buttons makeObjectsPerformSelector:@selector(removeFromSuperview)];
  NSMutableArray<UIButton*>* buttons = [NSMutableArray array];
  for (const HelpPlace& place : places) {
    [buttons addObject:[self buttonOf:place]];
  }
  _buttons = [buttons copy];
}

- (UIButton*)buttonOf:(const HelpPlace&)place {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeCustom];
  button.frame                     = PageGeometry::cgRectOf(place.button());
  button.accessibilityLabel        = @(place.label().c_str());
  button.pointerInteractionEnabled = YES;
  [button addTarget:self action:@selector(placeTapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
  [self addSubview:button];
  return button;
}

- (void)placeTapped:(UIButton*)button {
  if (self.helpListener != nil) {
    self.helpListener(@(_places[[_buttons indexOfObject:button]].section().c_str()));
  }
}

@end
