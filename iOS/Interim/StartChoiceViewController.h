#import <UIKit/UIKit.h>

#include <string>

class NamedSnapshot;
class ResourceFiles;
class Room;
class RoomSnapshot;
class UserSnapshots;

@class StartChoiceViewController;

@protocol StartChoiceDelegate <NSObject>

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice;

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot;

@end

@interface StartChoiceViewController : UITableViewController

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                  promFolder:(const std::string&)promFolder
                        user:(const UserSnapshots&)user
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (void)deleteSnapshotAt:(int)index;

- (NSURL*)fileOfSnapshotAt:(int)index;

- (instancetype)initWithStyle:(UITableViewStyle)style NS_UNAVAILABLE;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
