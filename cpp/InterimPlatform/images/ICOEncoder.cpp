#include "ICOEncoder.hpp"


void ICOEncoder::add(int side, const std::vector<unsigned char>& png) {
  _sides.push_back(side);
  _pngs.push_back(png);
}

void ICOEncoder::appendLittleEndian(std::vector<unsigned char>* bytes, size_t value, int count) {
  for (int byte = 0; byte < count; byte++) {
    bytes->push_back((unsigned char) (value >> (8 * byte)));
  }
}

void ICOEncoder::appendEntry(std::vector<unsigned char>* bytes, int side, size_t size, size_t start) {
  appendLittleEndian(bytes, (size_t) side, 1);
  appendLittleEndian(bytes, (size_t) side, 1);
  appendLittleEndian(bytes, 0, 2);
  appendLittleEndian(bytes, PLANES, 2);
  appendLittleEndian(bytes, BITS, 2);
  appendLittleEndian(bytes, size, 4);
  appendLittleEndian(bytes, start, 4);
}

std::vector<unsigned char> ICOEncoder::encoded() const {
  std::vector<unsigned char> ico;
  appendLittleEndian(&ico, 0, 2);
  appendLittleEndian(&ico, ICON, 2);
  appendLittleEndian(&ico, _pngs.size(), 2);
  size_t start = HEADER_BYTES + ENTRY_BYTES * _pngs.size();
  for (size_t picture = 0; picture < _pngs.size(); picture++) {
    appendEntry(&ico, _sides[picture], _pngs[picture].size(), start);
    start += _pngs[picture].size();
  }
  for (const std::vector<unsigned char>& png : _pngs) {
    ico.insert(ico.end(), png.begin(), png.end());
  }
  return ico;
}
