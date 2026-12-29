#import <UIKit/UIKit.h>

@interface QuestionAnswer : NSObject

@property(nonatomic, readonly) NSString* title;
@property(nonatomic, readonly) UIButton* button;
@property(nonatomic, readonly) void (^chosen)(void);

- (instancetype)initWithTitle:(NSString*)title first:(BOOL)first andThen:(void (^)(void))chosen NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

@end
