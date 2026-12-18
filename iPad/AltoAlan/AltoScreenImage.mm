#import "AltoScreenImage.hpp"


AltoScreenImage::AltoScreenImage(const AltoScreen* screen) :
  _width((size_t) screen->width()),
  _height((size_t) screen->height()),
  _rgba(screen)
{
}

UIImage* AltoScreenImage::paint() {
  _rgba.paint();
  const size_t            bytesPerRow = (size_t) _rgba.byteCount() / _height;
  const CGBitmapInfo      rgbx        = (CGBitmapInfo) kCGImageAlphaNoneSkipLast;
  const bool              interpolate = false;
  const CFDataRef         bytes       = CFDataCreate(nullptr, _rgba.bytes(), _rgba.byteCount());
  const CGDataProviderRef provider    = CGDataProviderCreateWithCFData(bytes);
  const CGColorSpaceRef   sRGB        = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  const CGImageRef        pixels      = CGImageCreate(_width, _height, BITS_PER_COMPONENT, BITS_PER_PIXEL, bytesPerRow, sRGB, rgbx, provider, nullptr, interpolate, kCGRenderingIntentDefault);
  UIImage*                image       = [UIImage imageWithCGImage:pixels];
  CGImageRelease(pixels);
  CGColorSpaceRelease(sRGB);
  CGDataProviderRelease(provider);
  CFRelease(bytes);
  return image;
}
