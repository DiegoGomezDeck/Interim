#import "SetupViewController.h"

#import "AppearanceView.h"
#import "RoomPalette.h"
#import "SetupView.h"

static const CGFloat MARGIN = 8;

@interface SetupViewController () <SetupViewDelegate>
@end

@implementation SetupViewController {
  SetupKeeper _keep;
}

- (instancetype)initWithRoom:(NSString*)room values:(const SetupValues&)values skips:(BOOL)skips offersWiring:(BOOL)offersWiring keep:(SetupKeeper)keep {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _keep                                  = [keep copy];
    _setupView                             = [[SetupView alloc] initWithFrame:CGRectZero];
    _setupView.roomLabel.text              = room;
    _setupView.appearanceView.offersWiring = offersWiring;
    _setupView.delegate                    = self;
    self.modalPresentationStyle            = UIModalPresentationFormSheet;
    [_setupView showValues:values skips:skips choosesAStart:YES];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = RoomPalette.background;
  self.view.clipsToBounds   = YES;
  [self.view addSubview:_setupView];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  const CGRect page = UIEdgeInsetsInsetRect(self.view.bounds, self.view.safeAreaInsets);
  _setupView.frame = CGRectMake(CGRectGetMinX(page) + MARGIN, CGRectGetMinY(page), page.size.width - MARGIN, page.size.height);
}

- (void)setupViewDidChange:(SetupView*)setupView {
  _keep([setupView.appearanceView values], setupView.skipSwitch.on);
}

- (void)setupViewDidAskToGo:(SetupView*)setupView {
  [self dismissViewControllerAnimated:YES completion:nil];
}

- (void)setupViewDidAskToGoBack:(SetupView*)setupView {
  [self dismissViewControllerAnimated:YES completion:nil];
}

@end
