#include "doctest.h"

#include "display/FrameBuffer.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "platform/PNGEncoder.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>


static const int ROW_BYTES = 76;

TEST_CASE("FrameBufferPNGFile turns the 606x808 screen into 1-bit rows of 76 bytes, 1 white, the 2 bits past the right edge 0") {
  const unsigned short white    = 0;
  const int            lastWord = FrameBuffer::SCANLINE_WORDS - 1;
  FrameBuffer          frame;
  frame.drawWord(1, 0, white);
  frame.drawWord(1, lastWord, white);
  const std::vector<unsigned char> rows = FrameBufferPNGFile::rowsOf(frame);
  CHECK(rows.size() == (size_t) (ROW_BYTES * FrameBuffer::HEIGHT));
  CHECK(rows[0] == 0);
  CHECK(rows[ROW_BYTES] == 0xFF);
  CHECK(rows[ROW_BYTES + 1] == 0xFF);
  CHECK(rows[ROW_BYTES + 2] == 0);
  CHECK(rows[2 * ROW_BYTES - 1] == 0xFC);
}

TEST_CASE("FrameBufferPNGFile writes the screen as a PNG file") {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "AltoAlanTests-FrameBufferPNGFile";
  const std::filesystem::path path   = folder / "screen.png";
  const FrameBuffer           frame;
  std::filesystem::create_directories(folder);
  FrameBufferPNGFile::write(path.string(), frame);
  std::ifstream                    file(path, std::ios::binary);
  const std::vector<unsigned char> written((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  CHECK(written == PNGEncoder::encode(FrameBuffer::WIDTH, FrameBuffer::HEIGHT, FrameBufferPNGFile::rowsOf(frame)));
}
