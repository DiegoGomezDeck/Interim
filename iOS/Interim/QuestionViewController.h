#import "QuestionAnswer.h"

#import <UIKit/UIKit.h>

@interface QuestionViewController : UIViewController

@property(nonatomic, copy) NSString*                      message;
@property(nonatomic, readonly) UIView*                    card;
@property(nonatomic, readonly) UILabel*                   titleLabel;
@property(nonatomic, readonly) UILabel*                   messageLabel;
@property(nonatomic, readonly) UITextField*               field;
@property(nonatomic, readonly) NSArray<QuestionAnswer*>*  answers;
@property(nonatomic, readonly) BOOL                       isAnswered;

+ (instancetype)telling:(NSString*)title because:(NSString*)reason;

+ (instancetype)asking:(NSString*)title warning:(NSString*)warning confirmation:(NSString*)confirmation andThen:(void (^)(void))confirmed;

- (instancetype)initWithTitle:(NSString*)title message:(NSString*)message NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (QuestionAnswer*)offer:(NSString*)title andThen:(void (^)(void))chosen;

- (QuestionAnswer*)offerFirst:(NSString*)title andThen:(void (^)(void))chosen;

- (UITextField*)askForTextLike:(NSString*)proposal;

- (void)answerWithReturn;

@end
