#import <UIKit/UIKit.h>

class LobbyCardShape;

@interface LobbyThumbnails : NSObject

- (UIImage*)thumbnailOf:(NSString*)path shape:(const LobbyCardShape&)shape;

@end
