#include "SheetsPDF.hpp"

#include "SharedConversions.hpp"
#include "printing/SheetPixels.hpp"


SheetsPDF::SheetsPDF(ByteSink* bytes) :
  _bytes(bytes),
  _size(0),
  _offsets()
{
}

void SheetsPDF::write(const std::vector<const PrintedPage*>& sheets, ByteSink* bytes) {
  SheetsPDF pdf(bytes);
  pdf.addHeader();
  pdf.addObject("<< /Type /Catalog /Pages 2 0 R >>");
  pdf.addObject(pageTree(SharedConversions::toInt(sheets.size())));
  int object = FIRST_PAGE_OBJECT;
  for (const PrintedPage* sheet : sheets) {
    pdf.addObject(page(object));
    pdf.addContents(*sheet);
    pdf.addImage(*sheet);
    object += OBJECTS_PER_PAGE;
  }
  pdf.addCrossReferenceTable();
}

std::string SheetsPDF::pageTree(int pages) {
  std::string kids;
  for (int index = 0; index < pages; index++) {
    kids += (index == 0 ? "" : " ") + std::to_string(FIRST_PAGE_OBJECT + OBJECTS_PER_PAGE * index) + " 0 R";
  }
  return "<< /Type /Pages /Kids [" + kids + "] /Count " + std::to_string(pages) + " >>";
}

std::string SheetsPDF::page(int object) {
  return "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + std::to_string(LETTER_WIDTH) + " " + std::to_string(LETTER_HEIGHT) + "]"
         " /Resources << /XObject << /Sheet " + std::to_string(object + 2) + " 0 R >> >>"
         " /Contents " + std::to_string(object + 1) + " 0 R >>";
}

std::string SheetsPDF::placing(const PrintedPage& sheet) {
  const std::string width  = points(SheetPixels::WIDTH, sheet.bitsPerInch());
  const std::string height = points(SheetPixels::HEIGHT, sheet.bitsPerInch());
  return "q " + width + " 0 0 " + height + " 0 0 cm /Sheet Do Q\n";
}

std::string SheetsPDF::points(int pixels, int bitsPerInch) {
  if (bitsPerInch == 0) {
    return "0." + padded(0, DECIMALS);
  }
  const int inPoints = pixels * POINTS_PER_INCH;
  const int decimals = (2 * TEN_THOUSANDTHS * (inPoints % bitsPerInch) + bitsPerInch) / (2 * bitsPerInch);
  const int rounded  = TEN_THOUSANDTHS * (inPoints / bitsPerInch) + decimals;
  return std::to_string(rounded / TEN_THOUSANDTHS) + "." + padded(rounded % TEN_THOUSANDTHS, DECIMALS);
}

std::string SheetsPDF::padded(int number, int digits) {
  std::string text = std::to_string(number);
  while (SharedConversions::toInt(text.size()) < digits) {
    text = "0" + text;
  }
  return text;
}

void SheetsPDF::addByte(int value) {
  _bytes->add(value);
  _size++;
}

void SheetsPDF::add(const std::string& text) {
  for (size_t index = 0; index < text.size(); index++) {
    addByte(text[index]);
  }
}

void SheetsPDF::addHeader() {
  add("%PDF-1.4\n%");
  addByte(0xE2);
  addByte(0xE3);
  addByte(0xCF);
  addByte(0xD3);
  add("\n");
}

void SheetsPDF::beginObject() {
  _offsets.push_back(_size);
  add(std::to_string(_offsets.size()) + " 0 obj\n");
}

void SheetsPDF::endObject() {
  add("\nendobj\n");
}

void SheetsPDF::addObject(const std::string& body) {
  beginObject();
  add(body);
  endObject();
}

void SheetsPDF::beginStream(const std::string& dictionary, int length) {
  beginObject();
  add(dictionary + " /Length " + std::to_string(length) + " >>\nstream\n");
}

void SheetsPDF::endStream() {
  add("\nendstream");
  endObject();
}

void SheetsPDF::addContents(const PrintedPage& sheet) {
  const std::string contents = placing(sheet);
  beginStream("<<", SharedConversions::toInt(contents.size()));
  add(contents);
  endStream();
}

void SheetsPDF::addImage(const PrintedPage& sheet) {
  beginStream("<< /Type /XObject /Subtype /Image /Width " + std::to_string(SheetPixels::WIDTH) +
              " /Height " + std::to_string(SheetPixels::HEIGHT) + " /ColorSpace /DeviceGray /BitsPerComponent 1",
              SheetPixels::ROW_BYTES * SheetPixels::HEIGHT);
  for (int row = 0; row < SheetPixels::HEIGHT; row++) {
    for (int rowByte = 0; rowByte < SheetPixels::ROW_BYTES; rowByte++) {
      addByte(SheetPixels::byteAt(sheet, row, rowByte));
    }
  }
  endStream();
}

void SheetsPDF::addCrossReferenceTable() {
  const int         xref = _size;
  const std::string size = std::to_string(_offsets.size() + 1);
  add("xref\n0 " + size + "\n0000000000 65535 f \n");
  for (int offset : _offsets) {
    add(padded(offset, OFFSET_DIGITS) + " 00000 n \n");
  }
  add("trailer\n<< /Size " + size + " /Root 1 0 R >>\nstartxref\n" + std::to_string(xref) + "\n%%EOF\n");
}
