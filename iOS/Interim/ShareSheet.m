#import "ShareSheet.h"

@implementation ShareSheet

+ (NSURL*)write:(NSData*)data named:(NSString*)name {
  NSURL* file = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:name]];
  [data writeToURL:file atomically:YES];
  return file;
}

+ (void)share:(NSArray*)items from:(UIView*)source {
  UIActivityViewController* share = [[UIActivityViewController alloc] initWithActivityItems:items applicationActivities:nil];
  share.popoverPresentationController.sourceView = source;
  share.popoverPresentationController.sourceRect = source.bounds;
  [self present:share over:source];
}

+ (void)present:(UIViewController*)presented over:(UIView*)view {
  UIViewController* presenter = view.window.rootViewController;
  while (presenter.presentedViewController != nil) {
    presenter = presenter.presentedViewController;
  }
  [presenter presentViewController:presented animated:YES completion:nil];
}

@end
