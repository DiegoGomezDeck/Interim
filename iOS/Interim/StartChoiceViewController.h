#import <UIKit/UIKit.h>

#include <string>

class NamedSnapshot;
class ResourceFiles;
class Room;
class RoomSnapshot;

@class StartChoiceViewController;

@protocol StartChoiceDelegate <NSObject>

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice;

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot;

@end

@interface StartChoiceViewController : UITableViewController

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithStyle:(UITableViewStyle)style NS_UNAVAILABLE;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
