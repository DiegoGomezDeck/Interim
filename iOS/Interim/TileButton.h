#import <UIKit/UIKit.h>

@interface TileButton : UIButton

+ (instancetype)tileTitled:(NSString*)title image:(UIImage*)image;

+ (instancetype)tileTitled:(NSString*)title symbol:(NSString*)symbol;

@property(nonatomic, copy) NSString* tileTitle;

- (void)showTitle:(NSString*)title symbol:(NSString*)symbol;

@end
