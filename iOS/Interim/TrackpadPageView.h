#import "PlacedInPage.h"

#import <UIKit/UIKit.h>

#include <memory>

@class MouseButtonsView;
@class TrackpadView;

class MouseButtonListener;

@interface TrackpadPageView : UIView <PlacedInPage>

@property(nonatomic, readonly) TrackpadView*     trackpad;
@property(nonatomic, readonly) MouseButtonsView* mouseButtons;
@property(nonatomic, readonly) UIButton*         panelButton;
@property(nonatomic) BOOL                        showsMouseButtons;

- (instancetype)initWithMouseButtonListener:(std::shared_ptr<MouseButtonListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
