#import "PasteboardTextSource.h"

#import <UIKit/UIKit.h>

@implementation PasteboardTextSource

- (NSString*)text {
  return UIPasteboard.generalPasteboard.string;
}

@end
