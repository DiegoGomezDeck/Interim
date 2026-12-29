#import <UIKit/UIKit.h>

#include <string>

@class HostAddressAlert;
@class QuestionViewController;

@protocol HostAddressAlertListener <NSObject>

- (void)hostAddressAlert:(HostAddressAlert*)alert didChoose:(int)hostAddress;

@end

@interface HostAddressAlert : NSObject

@property(nonatomic, readonly) QuestionViewController* controller;

- (instancetype)initWithProposal:(const std::string&)proposal listener:(id<HostAddressAlertListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)textDidChange;

- (void)choose;

@end
