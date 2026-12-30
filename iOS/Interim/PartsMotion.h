#import <UIKit/UIKit.h>

@class PanelPartView;

@interface PartsMotion : NSObject

+ (void)move:(NSArray<PanelPartView*>*)parts by:(void (^)(void))change;

@end
