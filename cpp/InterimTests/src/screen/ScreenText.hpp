#ifndef ScreenText_hpp
#define ScreenText_hpp

#include "display/FrameBuffer.hpp"
#include "screen/ALFont.hpp"
#include "screen/TextImage.hpp"

#include <string>


class ScreenText {
private:
  const FrameBuffer& _frame;
  const ALFont&      _font;

  bool showsImage(const TextImage& image, bool ink) const;

  bool matchesAt(const TextImage& image, int left, int top, bool ink) const;

  bool showsOnLine(const TextImage& image, int left, int top) const;

public:
  ScreenText(const FrameBuffer& frame, const ALFont& font);

  bool shows(const std::string& text) const;

  bool showsInverse(const std::string& text) const;

  bool showsField(const std::string& label, const std::string& value) const;

};


#endif
