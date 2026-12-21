#ifndef PressSheetCheck_hpp
#define PressSheetCheck_hpp

#include "press/PressMarks.hpp"
#include "press/PrintedSheet.hpp"
#include "press/SpruceWidths.hpp"

#include <string>
#include <vector>


class PressSheetCheck : public PressMarks {
private:
  static const int SCAN_LINE_MARGIN = 84;
  static const int BIT_MARGIN       = 16;
  static const int DOTS_PER_INCH    = 384;
  static const int MICAS_PER_INCH   = 2540;
  static const int SCAN_LINE_BITS   = 4096;
  static const int RULE_EDGE        = 1;
  static const int SPACE            = 040;

  const SpruceWidths&      _widths;
  const PrintedSheet&      _sheet;
  const int                _shift;
  int                      _inked;
  int                      _offPage;
  int                      _wrapped;
  int                      _rules;
  std::vector<std::string> _misses;

  static int dots(double micas);

  int scanLine(double x) const;

  static int bit(double y);

  void miss(const std::string& mark, double x, double y, const std::string& want, int firstScanLine, int lastScanLine, int firstBit, int lastBit);

public:
  PressSheetCheck(const SpruceWidths& widths, const PrintedSheet& sheet, int shift);

  void showCharacter(int fontSet, int font, int character, double x, double y) override;

  void showRectangle(double x, double y, double width, double height) override;

  int inked() const;

  int offPage() const;

  int wrapped() const;

  int rules() const;

  const std::vector<std::string>& misses() const;

};


#endif
