#ifndef PixelArt_hpp
#define PixelArt_hpp

#include "panels/PagePoint.hpp"
#include "room/DrawnBox.hpp"

#include <string>
#include <vector>


class PixelArt {
private:
  static const char BLANK = ' ';

  std::vector<std::string> _rows;

  static int colorOf(char dot);

public:
  static constexpr int DESKTOP = 0x9a9a9a;

  explicit PixelArt(const std::vector<std::string>& rows);

  std::vector<DrawnBox> boxesAt(const PagePoint& corner, double dot) const;

};


#endif
