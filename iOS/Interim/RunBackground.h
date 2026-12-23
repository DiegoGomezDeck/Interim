#import <UIKit/UIKit.h>

#include <string>

class Background;
class Run;

@interface RunBackground : NSObject

+ (UIColor*)colorOf:(const Run&)run;

+ (BOOL)showsImageOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIColor*)pageColorOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIImageView*)imageViewOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIColor*)cardColorOf:(const Background&)background;

+ (UIColor*)cardTextColorOf:(const Background&)background;

+ (UIColor*)cardAccentColorOf:(const Background&)background;

@end
