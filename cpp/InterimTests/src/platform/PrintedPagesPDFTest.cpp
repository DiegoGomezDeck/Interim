#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "printing/PrintedPagesPDF.hpp"

#include <cstdlib>
#include <memory>
#include <string>
#include <vector>


static std::string textOf(const std::vector<unsigned char>& pdf) {
  return std::string(pdf.begin(), pdf.end());
}

static long numberAfter(const std::string& text, const std::string& label, size_t from) {
  const size_t at = text.find(label, from);
  REQUIRE(at != std::string::npos);
  return std::strtol(text.c_str() + at + label.size(), NULL, 10);
}

static std::unique_ptr<PrintedPage> sheet(int bitsPerInch) {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setBitsPerInch(bitsPerInch);
  return page;
}

TEST_CASE("PrintedPagesPDF writes N Letter pages, one 1-bit image each, with a well-formed cross-reference table: /Count 2, every xref offset points at its 'n 0 obj', trailer /Size and %%EOF (PDF 1.4 reference, 3.4)") {
  std::unique_ptr<PrintedPage>    first  = sheet(384);
  std::unique_ptr<PrintedPage>    second = sheet(384);
  std::vector<const PrintedPage*> pages  = { first.get(), second.get() };
  const std::string               pdf    = textOf(PrintedPagesPDF::encode(pages));
  CHECK(pdf.compare(0, 8, "%PDF-1.4") == 0);
  CHECK(pdf.find("/Count 2") != std::string::npos);
  CHECK(pdf.find("/MediaBox [0 0 612 792]") != std::string::npos);
  CHECK(pdf.find("/Width 3500 /Height 4096 /ColorSpace /DeviceGray /BitsPerComponent 1") != std::string::npos);
  const long xref    = numberAfter(pdf, "startxref\n", 0);
  const long objects = numberAfter(pdf, "xref\n0 ", (size_t) xref);
  REQUIRE(pdf.compare((size_t) xref, 5, "xref\n") == 0);
  CHECK(objects == 1 + 2 + 3 * 2);
  const size_t entries = pdf.find('\n', (size_t) xref + 5) + 1;
  CHECK(pdf.compare(entries, 20, "0000000000 65535 f \n") == 0);
  for (long object = 1; object < objects; object++) {
    const size_t      entry  = entries + 20 * (size_t) object;
    const long        offset = std::strtol(pdf.c_str() + entry, NULL, 10);
    const std::string header = std::to_string(object) + " 0 obj";
    CHECK(pdf.compare(entry + 10, 10, " 00000 n \n") == 0);
    CHECK(pdf.compare((size_t) offset, header.size(), header) == 0);
  }
  CHECK(numberAfter(pdf, "/Size ", 0) == objects);
  CHECK(pdf.compare(pdf.size() - 6, 6, "%%EOF\n") == 0);
}
