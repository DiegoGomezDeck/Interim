#import <UIKit/UIKit.h>

#include "room/LobbyIcon.hpp"

#include <string>
#include <vector>

@interface LobbyTraitsView : UIView

- (void)showBackportLabel:(const std::string&)backportLabel altoCount:(int)altoCount named:(const std::string&)altos icons:(const std::vector<LobbyIcon>&)icons details:(const std::vector<std::string>&)details;

- (CGFloat)heightForWidth:(CGFloat)width;

- (NSArray<NSString*>*)texts;

@end
