#import <UIKit/UIKit.h>

@interface RoomPalette : NSObject

@property(class, nonatomic, readonly) UIColor* background;
@property(class, nonatomic, readonly) UIColor* surface;
@property(class, nonatomic, readonly) UIColor* highSurface;
@property(class, nonatomic, readonly) UIColor* edge;
@property(class, nonatomic, readonly) UIColor* text;
@property(class, nonatomic, readonly) UIColor* secondaryText;
@property(class, nonatomic, readonly) UIColor* muted;
@property(class, nonatomic, readonly) UIColor* faint;
@property(class, nonatomic, readonly) UIColor* accent;
@property(class, nonatomic, readonly) UIColor* danger;
@property(class, nonatomic, readonly) UIColor* beige;
@property(class, nonatomic, readonly) UIColor* unfocusedTitle;
@property(class, nonatomic, readonly) UIColor* barGround;
@property(class, nonatomic, readonly) UIColor* unlitLamp;
@property(class, nonatomic, readonly) UIColor* originalGround;
@property(class, nonatomic, readonly) UIColor* swatchEdge;
@property(class, nonatomic, readonly) UIColor* schematicInk;
@property(class, nonatomic, readonly) UIColor* veil;
@property(class, nonatomic, readonly) UIColor* header;
@property(class, nonatomic, readonly) UIColor* button;
@property(class, nonatomic, readonly) UIColor* buttonBorder;
@property(class, nonatomic, readonly) UIColor* line;

+ (UIColor*)colorOf:(int)rgb;

@end
