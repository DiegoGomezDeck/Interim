#include "SpruceWidths.hpp"

#include <stdexcept>
#include <string>


SpruceWidths::SpruceWidths(const SpruceFonts& fonts, const std::vector<PressFont>& pressFonts) :
  _fonts(fonts),
  _pressFonts(pressFonts)
{
}

const PressFont& SpruceWidths::pressFont(int fontSet, int font) const {
  for (const PressFont& pressFont : _pressFonts) {
    if (pressFont.set == fontSet && pressFont.font == font) {
      return pressFont;
    }
  }
  throw std::out_of_range("no font " + std::to_string(font) + " in font set " + std::to_string(fontSet));
}

CharWidth SpruceWidths::charWidth(int fontSet, int font, int character) const {
  return _fonts.charWidth(pressFont(fontSet, font), character);
}

double SpruceWidths::width(int fontSet, int font, int character) const {
  return charWidth(fontSet, font, character).ws * MICAS_PER_INCH / DOTS_PER_INCH;
}
