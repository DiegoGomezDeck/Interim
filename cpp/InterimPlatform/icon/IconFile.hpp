#ifndef IconFile_hpp
#define IconFile_hpp

#include "icon/IconDrawing.hpp"

#include <string>
#include <vector>


class IconFile {
private:
  std::string _path;
  int         _pixels;
  bool        _isRounded;

  static std::vector<unsigned char> withRoundCorners(const std::vector<unsigned char>& colors, int pixels);

public:
  IconFile(const std::string& path, int pixels, bool isRounded);

  const std::string& path() const;

  int pixels() const;

  bool isRounded() const;

  std::vector<unsigned char> png(const IconDrawing& drawing) const;

};


#endif
