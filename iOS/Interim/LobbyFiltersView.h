#import <UIKit/UIKit.h>

#include "room/LobbyIcon.hpp"

#include <string>
#include <vector>

@interface LobbyFiltersView : UIScrollView

@property(nonatomic, readonly) NSArray<UIButton*>* buttons;

- (instancetype)initWithFilters:(const std::vector<LobbyIcon>&)filters onChoice:(void (^)(const std::string& filter))onChoice NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showChosen:(const std::string&)filter;

- (CGFloat)placeButtonsInWidth:(CGFloat)width wrapped:(BOOL)wrapped;

@end
