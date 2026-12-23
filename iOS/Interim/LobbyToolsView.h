#import "LobbyFiltersView.h"

@interface LobbyToolsView : UIStackView

@property(nonatomic, readonly) UIButton*          aboutButton;
@property(nonatomic, readonly) UISearchTextField* searchField;
@property(nonatomic, readonly) LobbyFiltersView*  filtersView;

- (instancetype)initWithFiltersView:(LobbyFiltersView*)filtersView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (CGFloat)heightForWidth:(CGFloat)width compact:(BOOL)compact;

@end
