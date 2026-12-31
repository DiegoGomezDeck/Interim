#import "PrinterMenu.h"

#import "ShareSheet.h"

#include "printing/SheetCountText.hpp"

@implementation PrinterMenu

+ (UIAlertController*)menuOf:(NSUInteger)sheets seeThem:(void (^)(void))seeThem help:(NSString*)help openIt:(void (^)(void))openIt {
  UIAlertController* menu = [UIAlertController alertControllerWithTitle:nil message:nil preferredStyle:UIAlertControllerStyleActionSheet];
  [menu addAction:[self choiceOf:@(SheetCountText::seeThem((int) sheets).c_str()) choose:seeThem]];
  [menu addAction:[self choiceOf:help choose:openIt]];
  [menu addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
  return menu;
}

+ (UIAlertAction*)choiceOf:(NSString*)title choose:(void (^)(void))choose {
  return [UIAlertAction actionWithTitle:title style:UIAlertActionStyleDefault handler:^(UIAlertAction* action) {
    choose();
  }];
}

+ (void)show:(UIAlertController*)menu from:(UIView*)touched {
  menu.popoverPresentationController.sourceView = touched;
  menu.popoverPresentationController.sourceRect = touched.bounds;
  [ShareSheet present:menu over:touched];
}

@end
