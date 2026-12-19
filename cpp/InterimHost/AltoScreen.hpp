#ifndef AltoScreen_hpp
#define AltoScreen_hpp


class AltoScreen {
public:
  virtual ~AltoScreen() {
  }

  virtual int width() const = 0;

  virtual int height() const = 0;

  virtual int scanlineWords() const = 0;

  virtual unsigned short word(int scanline, int word) const = 0;

};


#endif
