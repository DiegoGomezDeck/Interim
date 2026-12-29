#import <UIKit/UIKit.h>

class RoomSchematic;

@interface RoomSchematicView : UIView

@property(nonatomic, readonly) NSArray<NSString*>* deviceNames;

- (void)showSchematic:(const RoomSchematic&)schematic;

@end
