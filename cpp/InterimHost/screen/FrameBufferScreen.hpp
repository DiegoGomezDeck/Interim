#ifndef FrameBufferScreen_hpp
#define FrameBufferScreen_hpp

#include "display/FrameBuffer.hpp"
#include "screen/AltoScreen.hpp"


class FrameBufferScreen : public AltoScreen {
private:
  const FrameBuffer* const _frame;

public:
  explicit FrameBufferScreen(const FrameBuffer* frame);

  int width() const override;

  int height() const override;

  int scanlineWords() const override;

  unsigned short word(int scanline, int word) const override;

};


#endif
