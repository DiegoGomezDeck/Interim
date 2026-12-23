#import <UIKit/UIKit.h>

#include "room/LobbyIcon.hpp"

#include <string>
#include <vector>

@interface LobbyTraitsView : UIView

- (void)showIcons:(const std::vector<LobbyIcon>&)icons details:(const std::vector<std::string>&)details;

- (CGFloat)heightForWidth:(CGFloat)width;

- (NSArray<NSString*>*)texts;

@end
