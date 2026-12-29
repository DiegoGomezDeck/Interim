#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "fakes/ByteSinkFake.hpp"
#include "hashing/CRC32.hpp"
#include "printing/SheetsPDF.hpp"

#include <memory>
#include <string>
#include <vector>


static std::string pdfOf(const std::vector<const PrintedPage*>& sheets) {
  ByteSinkFake bytes;
  SheetsPDF::write(sheets, &bytes);
  return bytes.text();
}

TEST_CASE("SheetsPDF starts with the version and a line of bytes above 127, so that a mail or a file transfer takes the PDF as binary (PDF 1.4 reference, 3.4.1)") {
  CHECK(pdfOf({}).compare(0, 15, "%PDF-1.4\n%\xE2\xE3\xCF\xD3\n") == 0);
}

TEST_CASE("SheetsPDF places a sheet at the four decimals of its points, rounded, with the zeros they start with") {
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  sheet->setBitsPerInch(350);
  CHECK(pdfOf({ sheet.get() }).find("q 720.0000 0 0 842.6057 0 0 cm /Sheet Do Q\n") != std::string::npos);
  sheet->setBitsPerInch(383);
  CHECK(pdfOf({ sheet.get() }).find("q 657.9634 0 0 770.0052 0 0 cm /Sheet Do Q\n") != std::string::npos);
}

TEST_CASE("SheetsPDF gives no size to the image of a sheet that has no bits per inch, as the Dover's are until its video comes on") {
  const std::unique_ptr<const PrintedPage> blank(new PrintedPage());
  CHECK(pdfOf({ blank.get() }).find("q 0.0000 0 0 0.0000 0 0 cm /Sheet Do Q\n") != std::string::npos);
}

TEST_CASE("SheetsPDF writes two sheets with ink in the bytes that the port to Java checks too") {
  const std::unique_ptr<PrintedPage> first(new PrintedPage());
  const std::unique_ptr<PrintedPage> second(new PrintedPage());
  first->setBitsPerInch(384);
  first->setWord(0, 0, 0100000);
  second->setBitsPerInch(350);
  second->setWord(PrintedPage::SCANLINES - 1, PrintedPage::SCANLINE_WORDS - 1, 1);
  const std::string pdf = pdfOf({ first.get(), second.get() });
  CRC32             crc;
  crc.add(std::vector<unsigned char>(pdf.begin(), pdf.end()));
  CHECK(pdf.size() == 3589230u);
  CHECK(crc.value() == 0xA42FB1C4u);
}
