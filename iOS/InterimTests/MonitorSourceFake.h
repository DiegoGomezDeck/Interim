#import "MonitorSource.h"

@interface MonitorSourceFake : NSObject <MonitorSource>

@property(nonatomic) BOOL isAvailable;
@property(nonatomic) BOOL isTaken;

@end
