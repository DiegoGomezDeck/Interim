#import <UIKit/UIKit.h>

#include <memory>

class AltoKeyListener;
class MouseButtonListener;

@interface KeyboardPanelView : UIView

@property(nonatomic, readonly) UIButton* closeButton;
@property(nonatomic, readonly) UIButton* pasteButton;
@property(nonatomic, readonly) UIButton* typeButton;

- (instancetype)initWithKeyListener:(std::shared_ptr<AltoKeyListener>)keyListener mouseButtonListener:(std::shared_ptr<MouseButtonListener>)mouseButtonListener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (void)offerTypeTitled:(NSString*)title detail:(NSString*)detail;

- (void)withdrawType;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
