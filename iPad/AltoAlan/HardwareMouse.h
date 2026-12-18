#import <Foundation/Foundation.h>

@protocol HardwareMouseListener <NSObject>

- (void)mouseMovedByX:(double)dx y:(double)dy;

- (void)mouseLeftButtonPressed:(BOOL)pressed;

- (void)mouseMiddleButtonPressed:(BOOL)pressed;

- (void)mouseRightButtonPressed:(BOOL)pressed;

@end

@interface HardwareMouse : NSObject

- (instancetype)initWithListener:(id<HardwareMouseListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

@end
