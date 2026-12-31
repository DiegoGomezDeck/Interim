#import "HelpPlacesView.h"

#import "PageGeometry.hpp"
#import "PrintTrayView.h"
#import "PrinterMenu.h"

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
  [self touch:_places[[_buttons indexOfObject:button]] from:button];
}

- (void)touchPrinterOf:(int)machine from:(UIView*)touched {
  for (const HelpPlace& place : _places) {
    if (place.printsFor() == machine) {
      [self touch:place from:touched];
      return;
    }
  }
}

- (void)touch:(const HelpPlace&)place from:(UIView*)touched {
  PrintTrayView* const tray    = [self trayOf:place];
  const NSUInteger     sheets  = tray.pageImages.count;
  NSString* const      section = @(place.section().c_str());
  if (sheets == 0) {
    [self askForTheHelpOf:section];
    return;
  }
  __weak HelpPlacesView* weakSelf = self;
  UIAlertController*     menu     = [PrinterMenu menuOf:sheets seeThem:^{
    [tray openPDF];
  } help:@(place.label().c_str()) openIt:^{
    [weakSelf askForTheHelpOf:section];
  }];
  [PrinterMenu show:menu from:touched];
}

- (PrintTrayView*)trayOf:(const HelpPlace&)place {
  return place.printsFor() == HelpPlace::NO_ALTO || self.trayProvider == nil ? nil : self.trayProvider(place.printsFor());
}

- (void)askForTheHelpOf:(NSString*)section {
  if (self.helpListener != nil) {
    self.helpListener(section);
  }
}

@end
