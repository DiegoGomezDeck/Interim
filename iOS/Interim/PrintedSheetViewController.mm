#import "PrintedSheetViewController.h"

static const CGFloat BUTTON_SIZE = 44;

@interface PrintedSheetViewController () <UIScrollViewDelegate>
@end

@implementation PrintedSheetViewController {
  CGSize _fittedPage;
}

- (instancetype)initWithSheet:(UIImage*)sheet title:(NSString*)title {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _pageView    = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _sheetView   = [[UIImageView alloc] initWithImage:sheet];
    _closeButton = [UIButton buttonWithType:UIButtonTypeClose];
    _pageView.delegate                       = self;
    _pageView.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
    _sheetView.layer.minificationFilter      = kCAFilterTrilinear;
    _sheetView.isAccessibilityElement        = YES;
    _sheetView.accessibilityLabel            = title;
    self.modalPresentationStyle              = UIModalPresentationFullScreen;
    [_closeButton addTarget:self action:@selector(close) forControlEvents:UIControlEventPrimaryActionTriggered];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [_pageView addSubview:_sheetView];
  [self.view addSubview:_pageView];
  [self.view addSubview:_closeButton];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  const CGRect page  = UIEdgeInsetsInsetRect(self.view.bounds, self.view.safeAreaInsets);
  _closeButton.frame = CGRectMake(CGRectGetMaxX(page) - BUTTON_SIZE, CGRectGetMinY(page), BUTTON_SIZE, BUTTON_SIZE);
  if (!CGSizeEqualToSize(page.size, _fittedPage)) {
    _fittedPage         = page.size;
    _pageView.zoomScale = 1;
    _pageView.frame     = page;
    [self fitTheSheet];
  }
}

- (void)fitTheSheet {
  const CGSize  sheet        = _sheetView.image.size;
  const CGFloat scale        = MIN(_fittedPage.width / sheet.width, _fittedPage.height / sheet.height);
  const CGSize  fitted       = CGSizeMake(sheet.width * scale, sheet.height * scale);
  _sheetView.frame           = CGRectMake(0, 0, fitted.width, fitted.height);
  _pageView.contentSize      = fitted;
  _pageView.maximumZoomScale = MAX(1, 1 / scale);
  [self centerTheSheet];
}

- (void)centerTheSheet {
  const CGFloat side     = MAX(0, (_fittedPage.width - _pageView.contentSize.width) / 2);
  const CGFloat top      = MAX(0, (_fittedPage.height - _pageView.contentSize.height) / 2);
  _pageView.contentInset = UIEdgeInsetsMake(top, side, top, side);
}

- (UIView*)viewForZoomingInScrollView:(UIScrollView*)scrollView {
  return _sheetView;
}

- (void)scrollViewDidZoom:(UIScrollView*)scrollView {
  [self centerTheSheet];
}

- (void)close {
  [self.presentingViewController dismissViewControllerAnimated:YES completion:nil];
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
