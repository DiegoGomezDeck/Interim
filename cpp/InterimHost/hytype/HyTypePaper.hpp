#ifndef HyTypePaper_hpp
#define HyTypePaper_hpp

#include "dover/NoPageSink.hpp"
#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "hytype/HyTypeStrike.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <vector>


class HyTypePaper {
private:
  static constexpr int    DOTS_PER_INCH      = 350;
  static constexpr int    UNITS_PER_INCH     = 48;
  static constexpr int    SHEET_INCHES       = 11;
  static constexpr double SHEET_WIDTH_INCHES = 8.5;
  static constexpr int    SHEET_UNITS        = SHEET_INCHES * UNITS_PER_INCH;
  static constexpr int    LINE_UNITS         = UNITS_PER_INCH / 6;
  static constexpr int    FIRST_LINE         = UNITS_PER_INCH;
  static constexpr int    CARRIAGE_PER_INCH  = 60;
  static constexpr int    LEFT_EDGE          = CARRIAGE_PER_INCH;
  static constexpr int    WORD_BITS          = 16;
  static constexpr int    LEFTMOST_BIT       = 0100000;
  static constexpr int    ROWS               = PrintedPage::SCANLINE_WORDS * WORD_BITS;
  static constexpr int    TOP_EDGE           = (ROWS - SHEET_INCHES * DOTS_PER_INCH) / 2;
  static constexpr int    SPREAD_DOTS        = 3;

  NoPageSink         _noPageSink;
  PageSink*          _pageSink;
  PrintedPage* const _sheet;
  int                _line;

  void ejectSheet();

  void ink(int row, int column);

  static int dots(int units, int unitsPerInch);

  static int topOf(int line);

  bool hasInkAt(int top, int column) const;

  void addLettersOf(int line, std::vector<HyTypeStrike>* letters) const;

public:
  HyTypePaper();

  HyTypePaper(const HyTypePaper&) = delete;

  HyTypePaper& operator=(const HyTypePaper&) = delete;

  ~HyTypePaper();

  void connect(PageSink* pageSink);

  void feed(int displacement);

  bool isOutAfter(int displacement) const;

  double partFed() const;

  static double partAcross(int carriage);

  void strike(int character, int carriage, int spread);

  std::vector<HyTypeStrike> letters() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
