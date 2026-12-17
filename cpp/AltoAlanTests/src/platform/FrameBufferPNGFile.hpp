#ifndef FrameBufferPNGFile_hpp
#define FrameBufferPNGFile_hpp

#include "display/FrameBuffer.hpp"

#include <string>
#include <vector>


class FrameBufferPNGFile {
private:
  static const int BYTE_PIXELS = 8;
  static const int WHITE       = 1;
  static const int BLACK       = 0;

  static unsigned char byteAt(const FrameBuffer& frame, int byteX, int y);

public:
  static std::vector<unsigned char> rowsOf(const FrameBuffer& frame);

  static void write(const std::string& path, const FrameBuffer& frame);

};


#endif
