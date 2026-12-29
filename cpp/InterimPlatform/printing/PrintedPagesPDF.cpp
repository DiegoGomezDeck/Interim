#include "PrintedPagesPDF.hpp"

#include "printing/ByteList.hpp"
#include "printing/SheetsPDF.hpp"


std::vector<unsigned char> PrintedPagesPDF::encode(const std::vector<const PrintedPage*>& pages) {
  ByteList bytes;
  SheetsPDF::write(pages, &bytes);
  return bytes.bytes();
}
