#ifndef PNGPicture_hpp
#define PNGPicture_hpp

#include <string>
#include <vector>


class PNGPicture {
private:
  static const size_t SIGNATURE_BYTES = 8;
  static const size_t AROUND_THE_DATA = 12;
  static const int    GRAYSCALE       = 0;
  static const int    RGB             = 2;
  static const int    RGBA            = 6;
  static const int    NO_FILTER       = 0;

  int                        _width;
  int                        _height;
  int                        _bitsOfAPixel;
  std::vector<unsigned char> _scanlines;

  static unsigned int bigEndian(const std::vector<unsigned char>& bytes, size_t at);

  size_t rowBytes() const;

  size_t startOf(int x, int y) const;

  void readHeader(const std::vector<unsigned char>& png, size_t data);

  void checkFilters() const;

public:
  explicit PNGPicture(const std::vector<unsigned char>& png);

  static PNGPicture read(const std::string& path);

  int width() const;

  int height() const;

  int colorAt(int x, int y) const;

  int opacityAt(int x, int y) const;

};


#endif
