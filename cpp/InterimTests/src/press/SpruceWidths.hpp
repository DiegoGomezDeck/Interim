#ifndef SpruceWidths_hpp
#define SpruceWidths_hpp

#include "press/CharWidth.hpp"
#include "press/PressFont.hpp"
#include "press/PressWidths.hpp"
#include "press/SpruceFonts.hpp"

#include <vector>


class SpruceWidths : public PressWidths {
private:
  static const int MICAS_PER_INCH = 2540;
  static const int DOTS_PER_INCH  = 384;

  const SpruceFonts&           _fonts;
  const std::vector<PressFont> _pressFonts;

public:
  SpruceWidths(const SpruceFonts& fonts, const std::vector<PressFont>& pressFonts);

  const PressFont& pressFont(int fontSet, int font) const;

  CharWidth charWidth(int fontSet, int font, int character) const;

  double width(int fontSet, int font, int character) const override;

};


#endif
