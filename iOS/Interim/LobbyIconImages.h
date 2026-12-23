#import <UIKit/UIKit.h>

#include "room/LobbyIcon.hpp"

@interface LobbyIconImages : NSObject

+ (UIImage*)imageOf:(const LobbyIcon&)icon;

@end
