#ifndef ScreenImages_hpp
#define ScreenImages_hpp

#include "display/FrameBuffer.hpp"
#include "screen/TextImage.hpp"


class ScreenImages {
private:
  const FrameBuffer& _frame;

public:
  explicit ScreenImages(const FrameBuffer& frame);

  bool shows(const TextImage& image, bool ink) const;

  bool showsAt(const TextImage& image, int left, int top, bool ink) const;

};


#endif
