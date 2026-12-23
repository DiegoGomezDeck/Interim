#import <UIKit/UIKit.h>

#include "room/LobbyIcon.hpp"

#include <vector>


@interface LobbyIconImages : NSObject

+ (NSAttributedString*)lineOf:(const std::vector<LobbyIcon>&)icons font:(UIFont*)font color:(UIColor*)color;

@end
