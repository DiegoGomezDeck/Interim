#ifndef PoweredScreen_hpp
#define PoweredScreen_hpp

#include "screen/AltoScreen.hpp"


class PoweredScreen : public AltoScreen {
private:
  const AltoScreen* _screen;

public:
  explicit PoweredScreen(const AltoScreen* screen);

  void show(const AltoScreen* screen);

  int width() const override;

  int height() const override;

  int scanlineWords() const override;

  unsigned short word(int scanline, int word) const override;

};


#endif
