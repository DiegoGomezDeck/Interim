#import <Foundation/Foundation.h>

@protocol MonitorSource <NSObject>

@property(nonatomic, readonly) BOOL isAvailable;
@property(nonatomic) BOOL           isTaken;

@end
