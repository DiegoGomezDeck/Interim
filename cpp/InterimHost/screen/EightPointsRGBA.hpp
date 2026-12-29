#ifndef EightPointsRGBA_hpp
#define EightPointsRGBA_hpp

#include <vector>


class EightPointsRGBA {
public:
  static constexpr int POINTS     = 8;
  static constexpr int RGBA_BYTES = 4;

private:
  static constexpr int           BYTE_VALUES  = 256;
  static constexpr int           LEFTMOST_BIT = 0200;
  static constexpr unsigned char BLACK        = 0;
  static constexpr unsigned char WHITE        = 255;
  static constexpr unsigned char OPAQUE       = 255;

  std::vector<unsigned char> _bytes;

  void addPoints(int bits);

  void addPoint(unsigned char shade);

public:
  EightPointsRGBA();

  const unsigned char* of(int bits) const;

};


#endif
