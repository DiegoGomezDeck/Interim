#ifndef SHA256_hpp
#define SHA256_hpp

#include <string>
#include <vector>


class SHA256 {
private:
  static const int BLOCK_BYTES    = 64;
  static const int SCHEDULE_WORDS = 64;
  static const int HASH_WORDS     = 8;
  static const int LENGTH_BYTES   = 8;
  static const int BYTE_BITS      = 8;

  static const unsigned int ROUND_CONSTANTS[SCHEDULE_WORDS];
  static const unsigned int INITIAL_HASH[HASH_WORDS];

  static unsigned int rotateRight(unsigned int word, int bits);

  static std::vector<unsigned char> padded(const std::vector<unsigned char>& bytes);

  static void compress(unsigned int* hash, const unsigned char* block);

public:
  static std::string hexOf(const std::vector<unsigned char>& bytes);

};


#endif
