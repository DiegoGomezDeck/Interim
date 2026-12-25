#include "ALFont.hpp"


ALFont::ALFont(const std::vector<unsigned short>& words) :
  _words(words)
{
}

int ALFont::height() const {
  return _words[HEIGHT_WORD];
}

TextImage ALFont::imageOf(const std::string& text) const {
  TextImage image(height());
  for (const char character : text) {
    appendCharacter(image, (unsigned char) character);
  }
  return image;
}

size_t ALFont::xwOf(int code) const {
  const size_t pointer = (size_t) (FONTBASE + code);
  return (pointer + _words[pointer]) & ADDRESS_MASK;
}

void ALFont::appendCharacter(TextImage& image, int code) const {
  const size_t                      xw     = xwOf(code);
  const unsigned short              xwWord = _words[xw];
  const int                         hd     = _words[xw + 1] >> HD_SHIFT;
  const size_t                      xh     = _words[xw + 1] & XH_MASK;
  const std::vector<unsigned short> bitmap(_words.begin() + (long) (xw - xh), _words.begin() + (long) xw);
  if ((xwWord & LAST_BLOCK) != 0) {
    image.appendBlock(xwWord >> 1, hd, bitmap);
    return;
  }
  image.appendBlock(EXTENSION_WIDTH, hd, bitmap);
  appendCharacter(image, xwWord >> 1);
}
