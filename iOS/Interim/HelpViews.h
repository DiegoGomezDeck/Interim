#import <UIKit/UIKit.h>

#include <string>

@class HelpView;

@interface HelpViews : NSObject

@property(nonatomic, readonly) HelpView* ready;

- (instancetype)initWithFolder:(const std::string&)folder NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)getOneReady;

- (HelpView*)viewOf:(const std::string&)page;

@end
