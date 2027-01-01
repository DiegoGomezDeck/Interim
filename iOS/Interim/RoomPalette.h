#import "InterimPalette.h"

@interface RoomPalette : InterimPalette

@property(class, nonatomic, readonly) UIColor* faint;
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
@property(class, nonatomic, readonly) UIColor* warning;

+ (UIColor*)colorOf:(int)rgb;

@end
