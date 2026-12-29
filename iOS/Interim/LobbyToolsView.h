#import "LobbyFiltersView.h"

class LobbyPage;

@interface LobbyToolsView : UIView

@property(nonatomic, readonly) UIButton*          aboutButton;
@property(nonatomic, readonly) UISearchTextField* searchField;
@property(nonatomic, readonly) LobbyFiltersView*  filtersView;

- (instancetype)initWithFiltersView:(LobbyFiltersView*)filtersView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (CGFloat)heightForPage:(const LobbyPage&)page width:(CGFloat)width;

@end
