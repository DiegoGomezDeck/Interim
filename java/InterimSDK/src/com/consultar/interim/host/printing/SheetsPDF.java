package com.consultar.interim.host.printing;

import com.consultar.interim.dover.PrintedPage;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class SheetsPDF {

   private static final int FIRST_PAGE_OBJECT = 3;
   private static final int OBJECTS_PER_PAGE  = 3;
   private static final int POINTS_PER_INCH   = 72;
   private static final int DECIMALS          = 4;
   private static final int TEN_THOUSANDTHS   = 10000;
   private static final int OFFSET_DIGITS     = 10;
   private static final int LETTER_WIDTH      = 612;
   private static final int LETTER_HEIGHT     = 792;

   private final ByteSink     _bytes;
   private int                _size;
   private ArrayList<Integer> _offsets;

   private SheetsPDF(ByteSink bytes) {
      _bytes   = bytes;
      _size    = 0;
      _offsets = new ArrayList<>();
   }

   private static String pageTree(int pages) {
      String kids = "";
      for (int index = 0; index < pages; index++) {
         kids += (index == 0 ? "" : " ") + String.valueOf(SheetsPDF.FIRST_PAGE_OBJECT + SheetsPDF.OBJECTS_PER_PAGE * index) + " 0 R";
      }
      return "<< /Type /Pages /Kids [" + kids + "] /Count " + String.valueOf(pages) + " >>";
   }

   private static String page(int object) {
      return "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + String.valueOf(SheetsPDF.LETTER_WIDTH) + " " + String.valueOf(SheetsPDF.LETTER_HEIGHT)
            + "] /Resources << /XObject << /Sheet " + String.valueOf(object + 2) + " 0 R >> >> /Contents " + String.valueOf(object + 1) + " 0 R >>";
   }

   private static String placing(final PrintedPage sheet) {
      final String width  = SheetsPDF.points(SheetPixels.WIDTH, sheet.bitsPerInch());
      final String height = SheetsPDF.points(SheetPixels.HEIGHT, sheet.bitsPerInch());
      return "q " + width + " 0 0 " + height + " 0 0 cm /Sheet Do Q\n";
   }

   private static String points(int pixels, int bitsPerInch) {
      if (bitsPerInch == 0) {
         return "0." + SheetsPDF.padded(0, SheetsPDF.DECIMALS);
      }
      final int inPoints = pixels * SheetsPDF.POINTS_PER_INCH;
      final int decimals = (2 * SheetsPDF.TEN_THOUSANDTHS * (inPoints % bitsPerInch) + bitsPerInch) / (2 * bitsPerInch);
      final int rounded  = SheetsPDF.TEN_THOUSANDTHS * (inPoints / bitsPerInch) + decimals;
      return String.valueOf(rounded / SheetsPDF.TEN_THOUSANDTHS) + "." + SheetsPDF.padded(rounded % SheetsPDF.TEN_THOUSANDTHS, SheetsPDF.DECIMALS);
   }

   private static String padded(int number, int digits) {
      String text = String.valueOf(number);
      while (SharedConversions.toInt(text.length()) < digits) {
         text = "0" + text;
      }
      return text;
   }

   private void addByte(int value) {
      _bytes.add(value);
      _size++;
   }

   private void add(final String text) {
      for (int index = 0; index < text.length(); index++) {
         addByte(text.charAt(index));
      }
   }

   private void addHeader() {
      add("%PDF-1.4\n%");
      addByte(0xE2);
      addByte(0xE3);
      addByte(0xCF);
      addByte(0xD3);
      add("\n");
   }

   private void beginObject() {
      _offsets.add(_size);
      add(String.valueOf(_offsets.size()) + " 0 obj\n");
   }

   private void endObject() {
      add("\nendobj\n");
   }

   private void addObject(final String body) {
      beginObject();
      add(body);
      endObject();
   }

   private void beginStream(final String dictionary, int length) {
      beginObject();
      add(dictionary + " /Length " + String.valueOf(length) + " >>\nstream\n");
   }

   private void endStream() {
      add("\nendstream");
      endObject();
   }

   private void addContents(final PrintedPage sheet) {
      final String contents = SheetsPDF.placing(sheet);
      beginStream("<<", SharedConversions.toInt(contents.length()));
      add(contents);
      endStream();
   }

   private void addImage(final PrintedPage sheet) {
      beginStream("<< /Type /XObject /Subtype /Image /Width " + String.valueOf(SheetPixels.WIDTH) + " /Height " + String.valueOf(SheetPixels.HEIGHT)
            + " /ColorSpace /DeviceGray /BitsPerComponent 1", SheetPixels.ROW_BYTES * SheetPixels.HEIGHT);
      for (int row = 0; row < SheetPixels.HEIGHT; row++) {
         for (int rowByte = 0; rowByte < SheetPixels.ROW_BYTES; rowByte++) {
            addByte(SheetPixels.byteAt(sheet, row, rowByte));
         }
      }
      endStream();
   }

   private void addCrossReferenceTable() {
      final int    xref = _size;
      final String size = String.valueOf(_offsets.size() + 1);
      add("xref\n0 " + size + "\n0000000000 65535 f \n");
      for (int offset : _offsets) {
         add(SheetsPDF.padded(offset, SheetsPDF.OFFSET_DIGITS) + " 00000 n \n");
      }
      add("trailer\n<< /Size " + size + " /Root 1 0 R >>\nstartxref\n" + String.valueOf(xref) + "\n%%EOF\n");
   }

   public static void write(final List<PrintedPage> sheets, ByteSink bytes) {
      SheetsPDF pdf = new SheetsPDF(bytes);
      pdf.addHeader();
      pdf.addObject("<< /Type /Catalog /Pages 2 0 R >>");
      pdf.addObject(SheetsPDF.pageTree(SharedConversions.toInt(sheets.size())));
      int object = SheetsPDF.FIRST_PAGE_OBJECT;
      for (PrintedPage sheet : sheets) {
         pdf.addObject(SheetsPDF.page(object));
         pdf.addContents(sheet);
         pdf.addImage(sheet);
         object += SheetsPDF.OBJECTS_PER_PAGE;
      }
      pdf.addCrossReferenceTable();
   }

   public void dispose() {
   }

}
