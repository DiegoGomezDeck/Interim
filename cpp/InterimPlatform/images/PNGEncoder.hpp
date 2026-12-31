#ifndef PNGEncoder_hpp
#define PNGEncoder_hpp

#include <string>
#include <vector>


class PNGEncoder {
private:
  static const int           BITS_OF_A_GRAY     = 1;
  static const int           BITS_OF_A_COLOR    = 8;
  static const int           GRAYSCALE          = 0;
  static const int           RGB                = 2;
  static const int           RGBA               = 6;
  static const int           DEFLATE            = 0;
  static const int           ADAPTIVE_FILTERING = 0;
  static const int           NO_INTERLACE       = 0;
  static const int           NO_FILTER          = 0;
  static const int           ZLIB_DEFLATE_32K   = 0x78;
  static const int           ZLIB_NO_DICTIONARY = 0x01;
  static const int           STORED             = 0;
  static const int           FINAL_STORED       = 1;
  static const size_t        STORED_BLOCK_BYTES = 65535;
  static const unsigned char SIGNATURE[];
  static const int           SIGNATURE_BYTES    = 8;
  static const int           METRE              = 1;

  std::vector<unsigned char> _png;

  static void appendBigEndian(std::vector<unsigned char>& bytes, unsigned int value);

  static void appendLittleEndian16(std::vector<unsigned char>& bytes, size_t value);

  static void append(std::vector<unsigned char>& bytes, const std::vector<unsigned char>& more);

  static std::vector<unsigned char> header(int width, int height, int bitDepth, int colorType);

  static std::vector<unsigned char> physicalDimensions(int pixelsPerMetre);

  static std::vector<unsigned char> scanlines(size_t rowBytes, int height, const std::vector<unsigned char>& rows);

  static std::vector<unsigned char> encodeCompressed(int width, int height, int colorType, int channels, const std::vector<unsigned char>& rows);

  static std::vector<unsigned char> zlibStream(const std::vector<unsigned char>& data);

  void appendChunk(const std::string& type, const std::vector<unsigned char>& data);

  void appendImage(int width, int height, const std::vector<unsigned char>& rows);

public:
  static std::vector<unsigned char> encode(int width, int height, const std::vector<unsigned char>& rows);

  static std::vector<unsigned char> encode(int width, int height, int pixelsPerMetre, const std::vector<unsigned char>& rows);

  static std::vector<unsigned char> encodeColors(int width, int height, const std::vector<unsigned char>& rows);

  static std::vector<unsigned char> encodeTranslucentColors(int width, int height, const std::vector<unsigned char>& rows);

};


#endif
