#import "LookChoiceButton.h"

#import "LookChoice.h"

@implementation LookChoiceButton {
  NSArray<LookChoice*>* _choices;
}

- (instancetype)initWithTitle:(NSString*)title choices:(NSArray<LookChoice*>*)choices {
  self = [self initWithFrame:CGRectZero];
  if (self) {
    _choices                                  = choices;
    self.showsMenuAsPrimaryAction             = YES;
    self.titleLabel.adjustsFontSizeToFitWidth = YES;
    [self setTitle:title forState:UIControlStateNormal];
    [self setTitleColor:self.tintColor forState:UIControlStateNormal];
    [self chooseAt:0];
  }
  return self;
}

- (void)chooseAt:(NSUInteger)index {
  _chosen                 = _choices[index];
  self.menu               = [self menuOfTheChoices];
  self.accessibilityValue = _chosen.name;
  [self setImage:_chosen.swatch forState:UIControlStateNormal];
  [self sendActionsForControlEvents:UIControlEventValueChanged];
}

- (UIMenu*)menuOfTheChoices {
  __weak LookChoiceButton*   weakSelf = self;
  NSMutableArray<UIAction*>* actions  = [NSMutableArray array];
  [_choices enumerateObjectsUsingBlock:^(LookChoice* choice, NSUInteger index, BOOL* stop) {
    UIAction* action = [UIAction actionWithTitle:choice.name image:choice.swatch identifier:nil handler:^(UIAction* chosen) {
      [weakSelf chooseAt:index];
    }];
    action.state = choice == self.chosen ? UIMenuElementStateOn : UIMenuElementStateOff;
    [actions addObject:action];
  }];
  return [UIMenu menuWithChildren:actions];
}

@end
