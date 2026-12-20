#import "PrintedPageImage.hpp"

#include "printing/PrintedPageRows.hpp"

#include <vector>


static const size_t ONE_BIT = 1;

UIImage* PrintedPageImage::of(const PrintedPage& page) {
  const std::vector<unsigned char> rows     = PrintedPageRows::of(page);
  NSData*                          data     = [NSData dataWithBytes:rows.data() length:rows.size()];
  CGDataProviderRef                provider = CGDataProviderCreateWithCFData((__bridge CFDataRef) data);
  CGColorSpaceRef                  gray     = CGColorSpaceCreateDeviceGray();
  CGImageRef                       image    = CGImageCreate(PrintedPageRows::WIDTH, PrintedPageRows::HEIGHT, ONE_BIT, ONE_BIT, PrintedPageRows::ROW_BYTES, gray,
                                                            (CGBitmapInfo) kCGImageAlphaNone, provider, NULL, false, kCGRenderingIntentDefault);
  UIImage*                         sheet    = [UIImage imageWithCGImage:image];
  CGImageRelease(image);
  CGColorSpaceRelease(gray);
  CGDataProviderRelease(provider);
  return sheet;
}
