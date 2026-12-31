#include "PNGEncoder.hpp"

#include "files/Deflater.hpp"
#include "hashing/Adler32.hpp"
#include "hashing/CRC32.hpp"


const unsigned char PNGEncoder::SIGNATURE[] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n' };

std::vector<unsigned char> PNGEncoder::encode(int width, int height, const std::vector<unsigned char>& rows) {
  PNGEncoder encoder;
  encoder._png.assign(SIGNATURE, SIGNATURE + SIGNATURE_BYTES);
  encoder.appendChunk("IHDR", header(width, height, BITS_OF_A_GRAY, GRAYSCALE));
  encoder.appendImage(width, height, rows);
  return encoder._png;
}

std::vector<unsigned char> PNGEncoder::encode(int width, int height, int pixelsPerMetre, const std::vector<unsigned char>& rows) {
  PNGEncoder encoder;
  encoder._png.assign(SIGNATURE, SIGNATURE + SIGNATURE_BYTES);
  encoder.appendChunk("IHDR", header(width, height, BITS_OF_A_GRAY, GRAYSCALE));
  encoder.appendChunk("pHYs", physicalDimensions(pixelsPerMetre));
  encoder.appendImage(width, height, rows);
  return encoder._png;
}

std::vector<unsigned char> PNGEncoder::encodeColors(int width, int height, const std::vector<unsigned char>& rows) {
  return encodeCompressed(width, height, RGB, 3, rows);
}

std::vector<unsigned char> PNGEncoder::encodeTranslucentColors(int width, int height, const std::vector<unsigned char>& rows) {
  return encodeCompressed(width, height, RGBA, 4, rows);
}

std::vector<unsigned char> PNGEncoder::encodeCompressed(int width, int height, int colorType, int channels, const std::vector<unsigned char>& rows) {
  PNGEncoder encoder;
  encoder._png.assign(SIGNATURE, SIGNATURE + SIGNATURE_BYTES);
  encoder.appendChunk("IHDR", header(width, height, BITS_OF_A_COLOR, colorType));
  encoder.appendChunk("IDAT", Deflater::compressed(scanlines((size_t) width * (size_t) channels, height, rows)));
  encoder.appendChunk("IEND", std::vector<unsigned char>());
  return encoder._png;
}

void PNGEncoder::appendImage(int width, int height, const std::vector<unsigned char>& rows) {
  appendChunk("IDAT", zlibStream(scanlines((size_t) (width + 7) / 8, height, rows)));
  appendChunk("IEND", std::vector<unsigned char>());
}

std::vector<unsigned char> PNGEncoder::header(int width, int height, int bitDepth, int colorType) {
  std::vector<unsigned char> header;
  appendBigEndian(header, (unsigned int) width);
  appendBigEndian(header, (unsigned int) height);
  header.push_back((unsigned char) bitDepth);
  header.push_back((unsigned char) colorType);
  header.push_back(DEFLATE);
  header.push_back(ADAPTIVE_FILTERING);
  header.push_back(NO_INTERLACE);
  return header;
}

std::vector<unsigned char> PNGEncoder::physicalDimensions(int pixelsPerMetre) {
  std::vector<unsigned char> dimensions;
  appendBigEndian(dimensions, (unsigned int) pixelsPerMetre);
  appendBigEndian(dimensions, (unsigned int) pixelsPerMetre);
  dimensions.push_back(METRE);
  return dimensions;
}

std::vector<unsigned char> PNGEncoder::scanlines(size_t rowBytes, int height, const std::vector<unsigned char>& rows) {
  std::vector<unsigned char> scanlines;
  for (size_t row = 0; row < (size_t) height; row++) {
    scanlines.push_back(NO_FILTER);
    scanlines.insert(scanlines.end(), rows.begin() + (long) (row * rowBytes), rows.begin() + (long) ((row + 1) * rowBytes));
  }
  return scanlines;
}

std::vector<unsigned char> PNGEncoder::zlibStream(const std::vector<unsigned char>& data) {
  std::vector<unsigned char> stream = { ZLIB_DEFLATE_32K, ZLIB_NO_DICTIONARY };
  size_t                     start  = 0;
  do {
    const size_t left  = data.size() - start;
    const size_t bytes = left < STORED_BLOCK_BYTES ? left : STORED_BLOCK_BYTES;
    const bool   last  = start + bytes == data.size();
    stream.push_back(last ? FINAL_STORED : STORED);
    appendLittleEndian16(stream, bytes);
    appendLittleEndian16(stream, ~bytes);
    stream.insert(stream.end(), data.begin() + (long) start, data.begin() + (long) (start + bytes));
    start += bytes;
  } while (start < data.size());
  Adler32 adler;
  adler.add(data);
  appendBigEndian(stream, adler.value());
  return stream;
}

void PNGEncoder::appendChunk(const std::string& type, const std::vector<unsigned char>& data) {
  std::vector<unsigned char> typeAndData(type.begin(), type.end());
  append(typeAndData, data);
  CRC32 crc;
  crc.add(typeAndData);
  appendBigEndian(_png, (unsigned int) data.size());
  append(_png, typeAndData);
  appendBigEndian(_png, crc.value());
}

void PNGEncoder::appendBigEndian(std::vector<unsigned char>& bytes, unsigned int value) {
  for (int shift = 24; shift >= 0; shift -= 8) {
    bytes.push_back((unsigned char) (value >> shift));
  }
}

void PNGEncoder::appendLittleEndian16(std::vector<unsigned char>& bytes, size_t value) {
  bytes.push_back((unsigned char) value);
  bytes.push_back((unsigned char) (value >> 8));
}

void PNGEncoder::append(std::vector<unsigned char>& bytes, const std::vector<unsigned char>& more) {
  bytes.insert(bytes.end(), more.begin(), more.end());
}
