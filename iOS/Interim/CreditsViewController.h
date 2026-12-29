#import "LobbyTableViewController.h"

#import <UIKit/UIKit.h>

typedef void (^LinkOpener)(NSURL* link);

@interface CreditsViewController : LobbyTableViewController

- (instancetype)initWithLinkOpener:(LinkOpener)linkOpener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTitle:(NSString*)title NS_UNAVAILABLE;

@end
