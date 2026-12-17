#include "FrameBufferPNGFile.hpp"

#include "platform/PNGEncoder.hpp"

#include <fstream>
#include <stdexcept>


std::vector<unsigned char> FrameBufferPNGFile::rowsOf(const FrameBuffer& frame) {
  std::vector<unsigned char> rows;
  for (int y = 0; y < FrameBuffer::HEIGHT; y++) {
    for (int byteX = 0; byteX < FrameBuffer::WIDTH; byteX += BYTE_PIXELS) {
      rows.push_back(byteAt(frame, byteX, y));
    }
  }
  return rows;
}

unsigned char FrameBufferPNGFile::byteAt(const FrameBuffer& frame, int byteX, int y) {
  int byte = 0;
  for (int x = byteX; x < byteX + BYTE_PIXELS; x++) {
    byte = (byte << 1) | (x < FrameBuffer::WIDTH && !frame.isBlack(x, y) ? WHITE : BLACK);
  }
  return (unsigned char) byte;
}

void FrameBufferPNGFile::write(const std::string& path, const FrameBuffer& frame) {
  const std::vector<unsigned char> png = PNGEncoder::encode(FrameBuffer::WIDTH, FrameBuffer::HEIGHT, rowsOf(frame));
  std::ofstream                    file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("cannot write " + path);
  }
  file.write((const char*) png.data(), (std::streamsize) png.size());
}
