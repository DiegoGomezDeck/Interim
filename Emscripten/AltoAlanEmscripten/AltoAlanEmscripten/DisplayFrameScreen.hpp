#ifndef DisplayFrameScreen_hpp
#define DisplayFrameScreen_hpp

#include "AltoScreen.hpp"
#include "display/DisplayFrame.hpp"


class DisplayFrameScreen : public AltoScreen {
private:
  const DisplayFrame* const _frame;

public:
  explicit DisplayFrameScreen(const DisplayFrame* frame);

  int width() const override;

  int height() const override;

  int scanlineWords() const override;

  unsigned short word(int scanline, int word) const override;

};


#endif
