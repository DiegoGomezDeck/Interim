#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "printing/PrintedPageRows.hpp"
#include "printing/PrintedPagesPDF.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>


static const bool WITHOUT_POPPLER = std::system("command -v pdfimages > /dev/null 2>&1") != 0;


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

TEST_CASE("PrintedPagesPDF places each sheet's image at its bits per inch from the bottom left corner, not scaled to fit Letter: 3500 by 4096 pixels at Spruce's 384 are 656.25 by 768 points, at 350 they are 720 by 842.6057 (Orbit guide 2.2; research P14)") {
  std::unique_ptr<PrintedPage>    spruce  = sheet(384);
  std::unique_ptr<PrintedPage>    typical = sheet(350);
  std::vector<const PrintedPage*> pages   = { spruce.get(), typical.get() };
  const std::string               pdf     = textOf(PrintedPagesPDF::encode(pages));
  CHECK(pdf.find("q 656.2500 0 0 768.0000 0 0 cm /Sheet Do Q") != std::string::npos);
  CHECK(pdf.find("q 720.0000 0 0 842.6057 0 0 cm /Sheet Do Q") != std::string::npos);
}

static std::vector<unsigned char> bytesOfFile(const std::filesystem::path& path) {
  std::ifstream file(path, std::ios::binary);
  return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

TEST_CASE("PrintedPagesPDF writes images that poppler's pdfimages reads back as the sheets' rows, black as 1 in its PBM, so that a PDF reader shows what the Dover printed" * doctest::skip(WITHOUT_POPPLER)) {
  const std::filesystem::path  folder   = std::filesystem::temp_directory_path() / "InterimTests-PrintedPagesPDF";
  const std::string            header   = "P4\n3500 4096\n";
  const unsigned char          lastBits = 0xF0;
  std::unique_ptr<PrintedPage> first    = sheet(384);
  std::unique_ptr<PrintedPage> second   = sheet(384);
  first->setWord(0, 0, 0100000);
  second->setWord(PrintedPage::SCANLINES - 1, PrintedPage::SCANLINE_WORDS - 1, 1);
  const std::vector<const PrintedPage*> pages = { first.get(), second.get() };
  const std::vector<unsigned char>      pdf   = PrintedPagesPDF::encode(pages);
  std::filesystem::remove_all(folder);
  std::filesystem::create_directories(folder);
  std::ofstream((folder / "sheets.pdf").string(), std::ios::binary).write((const char*) pdf.data(), (std::streamsize) pdf.size());
  REQUIRE(std::system(("pdfimages " + (folder / "sheets.pdf").string() + " " + (folder / "sheet").string()).c_str()) == 0);
  for (size_t index = 0; index < pages.size(); index++) {
    const std::vector<unsigned char> pbm  = bytesOfFile(folder / ("sheet-00" + std::to_string(index) + ".pbm"));
    const std::vector<unsigned char> rows = PrintedPageRows::of(*pages[index]);
    REQUIRE(pbm.size() == header.size() + rows.size());
    CHECK(std::string(pbm.begin(), pbm.begin() + (long) header.size()) == header);
    int differences = 0;
    for (size_t at = 0; at < rows.size(); at++) {
      const bool          lastByte = (at + 1) % PrintedPageRows::ROW_BYTES == 0;
      const unsigned char mask     = lastByte ? lastBits : 0xFF;
      differences += ((pbm[header.size() + at] ^ (unsigned char) ~rows[at]) & mask) != 0 ? 1 : 0;
    }
    CHECK(differences == 0);
  }
}
