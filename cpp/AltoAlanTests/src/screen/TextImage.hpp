#ifndef TextImage_hpp
#define TextImage_hpp

#include <vector>


class TextImage {
private:
  static const unsigned short LEFTMOST_BIT = 0100000;

  int                            _height;
  std::vector<std::vector<bool>> _columns;

public:
  explicit TextImage(int height);

  int width() const;

  int height() const;

  bool isBlack(int x, int y) const;

  int blackPixels() const;

  void appendBlock(int width, int hd, const std::vector<unsigned short>& bitmap);

};


#endif
