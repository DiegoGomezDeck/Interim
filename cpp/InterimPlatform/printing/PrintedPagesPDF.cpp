#include "PrintedPagesPDF.hpp"

#include "printing/PrintedPageRows.hpp"

#include <cstdio>


PrintedPagesPDF::PrintedPagesPDF() :
  _pdf("%PDF-1.4\n%\xE2\xE3\xCF\xD3\n"),
  _offsets()
{
}

std::vector<unsigned char> PrintedPagesPDF::encode(const std::vector<const PrintedPage*>& pages) {
  PrintedPagesPDF pdf;
  pdf.appendObject("<< /Type /Catalog /Pages 2 0 R >>");
  pdf.appendObject(pageTree((int) pages.size()));
  for (size_t index = 0; index < pages.size(); index++) {
    pdf.appendObject(page(FIRST_PAGE_OBJECT + OBJECTS_PER_PAGE * (int) index));
    pdf.appendObject(contents(*pages[index]));
    pdf.appendObject(image(*pages[index]));
  }
  pdf.appendCrossReferenceTable();
  return std::vector<unsigned char>(pdf._pdf.begin(), pdf._pdf.end());
}

std::string PrintedPagesPDF::pageTree(int pages) {
  std::string kids;
  for (int index = 0; index < pages; index++) {
    kids += (index == 0 ? "" : " ") + std::to_string(FIRST_PAGE_OBJECT + OBJECTS_PER_PAGE * index) + " 0 R";
  }
  return "<< /Type /Pages /Kids [" + kids + "] /Count " + std::to_string(pages) + " >>";
}

std::string PrintedPagesPDF::page(int object) {
  return "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + std::to_string(LETTER_WIDTH) + " " + std::to_string(LETTER_HEIGHT) + "]"
         " /Resources << /XObject << /Sheet " + std::to_string(object + 2) + " 0 R >> >>"
         " /Contents " + std::to_string(object + 1) + " 0 R >>";
}

std::string PrintedPagesPDF::contents(const PrintedPage& page) {
  const std::string width  = points(PrintedPageRows::WIDTH, page.bitsPerInch());
  const std::string height = points(PrintedPageRows::HEIGHT, page.bitsPerInch());
  return stream("<<", "q " + width + " 0 0 " + height + " 0 0 cm /Sheet Do Q\n");
}

std::string PrintedPagesPDF::image(const PrintedPage& page) {
  const std::vector<unsigned char> rows = PrintedPageRows::of(page);
  return stream("<< /Type /XObject /Subtype /Image /Width " + std::to_string(PrintedPageRows::WIDTH) +
                " /Height " + std::to_string(PrintedPageRows::HEIGHT) + " /ColorSpace /DeviceGray /BitsPerComponent 1",
                std::string(rows.begin(), rows.end()));
}

std::string PrintedPagesPDF::stream(const std::string& dictionary, const std::string& data) {
  return dictionary + " /Length " + std::to_string(data.size()) + " >>\nstream\n" + data + "\nendstream";
}

std::string PrintedPagesPDF::points(int pixels, int bitsPerInch) {
  char text[32];
  std::snprintf(text, sizeof(text), "%.4f", (double) pixels * POINTS_PER_INCH / bitsPerInch);
  return text;
}

void PrintedPagesPDF::appendObject(const std::string& body) {
  _offsets.push_back(_pdf.size());
  _pdf += std::to_string(_offsets.size()) + " 0 obj\n" + body + "\nendobj\n";
}

void PrintedPagesPDF::appendCrossReferenceTable() {
  const size_t xref = _pdf.size();
  _pdf += "xref\n0 " + std::to_string(_offsets.size() + 1) + "\n0000000000 65535 f \n";
  for (size_t offset : _offsets) {
    char entry[32];
    std::snprintf(entry, sizeof(entry), "%0*zu 00000 n \n", OFFSET_DIGITS, offset);
    _pdf += entry;
  }
  _pdf += "trailer\n<< /Size " + std::to_string(_offsets.size() + 1) + " /Root 1 0 R >>\nstartxref\n" + std::to_string(xref) + "\n%%EOF\n";
}
