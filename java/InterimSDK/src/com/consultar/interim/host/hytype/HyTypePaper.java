package com.consultar.interim.host.hytype;

import com.consultar.interim.dover.NoPageSink;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.PrintedPage;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Conversions;
import java.util.ArrayList;
import java.util.List;

public class HyTypePaper {

   private static final int    DOTS_PER_INCH      = 350;
   private static final int    UNITS_PER_INCH     = 48;
   private static final int    SHEET_INCHES       = 11;
   private static final double SHEET_WIDTH_INCHES = 8.5;
   private static final int    SHEET_UNITS        = HyTypePaper.SHEET_INCHES * HyTypePaper.UNITS_PER_INCH;
   private static final int    LINE_UNITS         = HyTypePaper.UNITS_PER_INCH / 6;
   private static final int    FIRST_LINE         = HyTypePaper.UNITS_PER_INCH;
   private static final int    CARRIAGE_PER_INCH  = 60;
   private static final int    LEFT_EDGE          = HyTypePaper.CARRIAGE_PER_INCH;
   private static final int    WORD_BITS          = 16;
   private static final int    LEFTMOST_BIT       = 0100000;
   private static final int    ROWS               = PrintedPage.SCANLINE_WORDS * HyTypePaper.WORD_BITS;
   private static final int    TOP_EDGE           = (HyTypePaper.ROWS - HyTypePaper.SHEET_INCHES * HyTypePaper.DOTS_PER_INCH) / 2;
   private static final int    SPREAD_DOTS        = 3;

   private NoPageSink        _noPageSink;
   private PageSink          _pageSink;
   private final PrintedPage _sheet;
   private int               _line;

   private void ejectSheet() {
      _pageSink.pagePrinted(_sheet);
      _sheet.clear();
      _line -= HyTypePaper.SHEET_UNITS;
   }

   private void ink(int row, int column) {
      if (row < 0 || row >= HyTypePaper.ROWS || column < 0 || column >= PrintedPage.SCANLINES) {
         return;
      }
      final int bit  = HyTypePaper.ROWS - 1 - row;
      final int word = bit / HyTypePaper.WORD_BITS;
      _sheet.setWord(column, word,
                     Conversions.toUnsignedShort(_sheet.word(column, word) & 0xFFFF | (HyTypePaper.LEFTMOST_BIT >> (bit % HyTypePaper.WORD_BITS))));
   }

   private static int dots(int units, int unitsPerInch) {
      return units * HyTypePaper.DOTS_PER_INCH / unitsPerInch;
   }

   private static int topOf(int line) {
      return HyTypePaper.TOP_EDGE + HyTypePaper.dots(line, HyTypePaper.UNITS_PER_INCH) - DaisyWheel.BASELINE;
   }

   private boolean hasInkAt(int top, int column) {
      final int last = HyTypePaper.ROWS - 1 - top;
      int       bit  = last - DaisyWheel.HEIGHT + 1;
      while (bit <= last) {
         final int word = bit / HyTypePaper.WORD_BITS;
         final int ink  = _sheet.word(column, word) & 0xFFFF;
         if ((ink & (HyTypePaper.LEFTMOST_BIT >> (bit % HyTypePaper.WORD_BITS))) != 0) {
            return true;
         }
         bit = ink == 0 ? (word + 1) * HyTypePaper.WORD_BITS : bit + 1;
      }
      return false;
   }

   private void addLettersOf(int line, List<HyTypeStrike> letters) {
      final int    top   = HyTypePaper.topOf(line);
      final double width = HyTypePaper.SHEET_WIDTH_INCHES * HyTypePaper.DOTS_PER_INCH;
      int          dot   = 0;
      while (dot < width) {
         if (hasInkAt(top, dot)) {
            letters.add(new HyTypeStrike(dot / width, (double) line / HyTypePaper.SHEET_UNITS));
            dot += DaisyWheel.WIDTH;
         }
         else {
            dot++;
         }
      }
   }

   public HyTypePaper() {
      _noPageSink = new NoPageSink();
      _pageSink   = _noPageSink;
      _sheet      = new PrintedPage();
      _line       = HyTypePaper.FIRST_LINE;
      _sheet.setBitsPerInch(HyTypePaper.DOTS_PER_INCH);
   }

   // public HyTypePaper(final HyTypePaper unused1) { /* no implementation */ }

   // public final HyTypePaper operator=(final HyTypePaper unused1) { /* no implementation */ }

   public void dispose() {
      if (_sheet != null) {
         _sheet.dispose();
      }
   }

   public final void connect(PageSink pageSink) {
      _pageSink = pageSink;
   }

   public final void feed(int displacement) {
      _line = Math.max(_line + displacement, 0);
      while (_line >= HyTypePaper.SHEET_UNITS) {
         ejectSheet();
      }
   }

   public final boolean isOutAfter(int displacement) {
      return _line + displacement >= HyTypePaper.SHEET_UNITS;
   }

   public final double partFed() {
      return (double) _line / HyTypePaper.SHEET_UNITS;
   }

   public static double partAcross(int carriage) {
      return (carriage - HyTypePaper.LEFT_EDGE) / (HyTypePaper.CARRIAGE_PER_INCH * HyTypePaper.SHEET_WIDTH_INCHES);
   }

   public final void strike(int character, int carriage, int spread) {
      final int top  = HyTypePaper.topOf(_line) + spread / HyTypePaper.SPREAD_DOTS;
      final int left = HyTypePaper.dots(carriage - HyTypePaper.LEFT_EDGE, HyTypePaper.CARRIAGE_PER_INCH) + spread % HyTypePaper.SPREAD_DOTS;
      for (int row = 0; row < DaisyWheel.HEIGHT; row++) {
         for (int column = 0; column < DaisyWheel.WIDTH; column++) {
            if (DaisyWheel.hasInk(character, row, column)) {
               ink(top + row, left + column);
            }
         }
      }
   }

   public final List<HyTypeStrike> letters() {
      ArrayList<HyTypeStrike> letters = new ArrayList<>();
      for (int line = _line % HyTypePaper.LINE_UNITS; line < HyTypePaper.SHEET_UNITS; line += HyTypePaper.LINE_UNITS) {
         addLettersOf(line, letters);
      }
      return letters;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("sheet");
      _sheet.saveTo(writer);
      writer.closeSection();
      writer.writeInt("line", _line);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("sheet");
      _sheet.restoreFrom(reader);
      reader.closeSection();
      _line = reader.readInt("line", _line);
   }

}
