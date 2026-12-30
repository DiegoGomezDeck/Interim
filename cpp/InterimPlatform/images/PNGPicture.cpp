#include "PNGPicture.hpp"

#include "files/Inflater.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


static const int WHITE = 0xffffff;
static const int BLACK = 0x000000;

PNGPicture::PNGPicture(const std::vector<unsigned char>& png) :
  _width(0),
  _height(0),
  _bitsOfAPixel(0),
  _scanlines()
{
  std::vector<unsigned char> compressed;
  size_t                     chunk = SIGNATURE_BYTES;
  while (chunk + AROUND_THE_DATA <= png.size()) {
    const size_t      bytes = bigEndian(png, chunk);
    const size_t      data  = chunk + 8;
    const std::string type(png.begin() + (long) chunk + 4, png.begin() + (long) data);
    if (bytes > png.size() - chunk - AROUND_THE_DATA) {
      throw std::runtime_error("the PNG is cut short");
    }
    if (type == "IHDR") {
      readHeader(png, data);
    }
    if (type == "IDAT") {
      compressed.insert(compressed.end(), png.begin() + (long) data, png.begin() + (long) (data + bytes));
    }
    chunk += bytes + AROUND_THE_DATA;
  }
  _scanlines = Inflater::inflated(compressed);
  checkFilters();
}

PNGPicture PNGPicture::read(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("cannot read " + path);
  }
  return PNGPicture(std::vector<unsigned char>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()));
}

unsigned int PNGPicture::bigEndian(const std::vector<unsigned char>& bytes, size_t at) {
  return ((unsigned int) bytes[at] << 24) | ((unsigned int) bytes[at + 1] << 16) | ((unsigned int) bytes[at + 2] << 8) | bytes[at + 3];
}

void PNGPicture::readHeader(const std::vector<unsigned char>& png, size_t data) {
  const int bitDepth  = png[data + 8];
  const int colorType = png[data + 9];
  _width  = (int) bigEndian(png, data);
  _height = (int) bigEndian(png, data + 4);
  if (bitDepth == 1 && colorType == GRAYSCALE) {
    _bitsOfAPixel = 1;
  }
  else if (bitDepth == 8 && colorType == RGB) {
    _bitsOfAPixel = 24;
  }
  else {
    throw std::runtime_error("the PNG is neither black and white nor RGB");
  }
}

size_t PNGPicture::rowBytes() const {
  return ((size_t) _width * (size_t) _bitsOfAPixel + 7) / 8;
}

void PNGPicture::checkFilters() const {
  if (_scanlines.size() != (rowBytes() + 1) * (size_t) _height) {
    throw std::runtime_error("the PNG has not the rows its header says");
  }
  for (size_t row = 0; row < _scanlines.size(); row += rowBytes() + 1) {
    if (_scanlines[row] != NO_FILTER) {
      throw std::runtime_error("the PNG has filtered rows");
    }
  }
}

int PNGPicture::width() const {
  return _width;
}

int PNGPicture::height() const {
  return _height;
}

int PNGPicture::colorAt(int x, int y) const {
  const size_t row = (rowBytes() + 1) * (size_t) y + 1;
  if (_bitsOfAPixel == 1) {
    return (_scanlines[row + (size_t) x / 8] >> (7 - x % 8)) & 1 ? WHITE : BLACK;
  }
  const size_t pixel = row + (size_t) x * 3;
  return (_scanlines[pixel] << 16) | (_scanlines[pixel + 1] << 8) | _scanlines[pixel + 2];
}
