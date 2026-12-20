#include "PrintedPagePNG.hpp"

#include "images/PNGEncoder.hpp"
#include "printing/PrintedPageRows.hpp"


std::vector<unsigned char> PrintedPagePNG::encode(const PrintedPage& page) {
  return PNGEncoder::encode(PrintedPageRows::WIDTH, PrintedPageRows::HEIGHT, pixelsPerMetre(page.bitsPerInch()), PrintedPageRows::of(page));
}

int PrintedPagePNG::pixelsPerMetre(int bitsPerInch) {
  return (bitsPerInch * TEN_THOUSANDTHS_OF_A_METRE + HALF_INCH_IN_TEN_THOUSANDTHS) / INCH_IN_TEN_THOUSANDTHS;
}
