#import "SoundEngine.h"

#import <UIKit/UIKit.h>

typedef id<SoundEngine> (^SoundEngineMaker)(void);

@interface SceneDelegate : UIResponder <UIWindowSceneDelegate>

@property(nonatomic, copy) SoundEngineMaker soundEngineMaker;
@property(nonatomic) NSUserDefaults*        setupDefaults;

@end
