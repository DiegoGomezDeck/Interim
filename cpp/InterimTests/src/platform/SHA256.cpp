#include "SHA256.hpp"

#include <cstdio>


const unsigned int SHA256::ROUND_CONSTANTS[SCHEDULE_WORDS] = {
  0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
  0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
  0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
  0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
  0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
  0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
  0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
  0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

const unsigned int SHA256::INITIAL_HASH[HASH_WORDS] = {
  0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au, 0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
};

std::string SHA256::hexOf(const std::vector<unsigned char>& bytes) {
  unsigned int hash[HASH_WORDS];
  for (int word = 0; word < HASH_WORDS; word++) {
    hash[word] = INITIAL_HASH[word];
  }
  const std::vector<unsigned char> message = padded(bytes);
  for (size_t block = 0; block < message.size(); block += BLOCK_BYTES) {
    compress(hash, &message[block]);
  }
  std::string hex;
  for (int word = 0; word < HASH_WORDS; word++) {
    char digits[9];
    std::snprintf(digits, sizeof digits, "%08x", hash[word]);
    hex += digits;
  }
  return hex;
}

unsigned int SHA256::rotateRight(unsigned int word, int bits) {
  return (word >> bits) | (word << (32 - bits));
}

std::vector<unsigned char> SHA256::padded(const std::vector<unsigned char>& bytes) {
  std::vector<unsigned char> message(bytes);
  const unsigned long long   bits = (unsigned long long) bytes.size() * BYTE_BITS;
  message.push_back(0x80);
  while (message.size() % BLOCK_BYTES != BLOCK_BYTES - LENGTH_BYTES) {
    message.push_back(0);
  }
  for (int shift = (LENGTH_BYTES - 1) * BYTE_BITS; shift >= 0; shift -= BYTE_BITS) {
    message.push_back((unsigned char) (bits >> shift));
  }
  return message;
}

void SHA256::compress(unsigned int* hash, const unsigned char* block) {
  unsigned int schedule[SCHEDULE_WORDS];
  for (int word = 0; word < 16; word++) {
    schedule[word] = (unsigned int) block[4 * word] << 24 | (unsigned int) block[4 * word + 1] << 16 | (unsigned int) block[4 * word + 2] << 8 | block[4 * word + 3];
  }
  for (int word = 16; word < SCHEDULE_WORDS; word++) {
    const unsigned int sigma0 = rotateRight(schedule[word - 15], 7) ^ rotateRight(schedule[word - 15], 18) ^ (schedule[word - 15] >> 3);
    const unsigned int sigma1 = rotateRight(schedule[word - 2], 17) ^ rotateRight(schedule[word - 2], 19) ^ (schedule[word - 2] >> 10);
    schedule[word]            = schedule[word - 16] + sigma0 + schedule[word - 7] + sigma1;
  }
  unsigned int a = hash[0];
  unsigned int b = hash[1];
  unsigned int c = hash[2];
  unsigned int d = hash[3];
  unsigned int e = hash[4];
  unsigned int f = hash[5];
  unsigned int g = hash[6];
  unsigned int h = hash[7];
  for (int round = 0; round < SCHEDULE_WORDS; round++) {
    const unsigned int sum1   = rotateRight(e, 6) ^ rotateRight(e, 11) ^ rotateRight(e, 25);
    const unsigned int choose = (e & f) ^ (~e & g);
    const unsigned int first  = h + sum1 + choose + ROUND_CONSTANTS[round] + schedule[round];
    const unsigned int sum0   = rotateRight(a, 2) ^ rotateRight(a, 13) ^ rotateRight(a, 22);
    const unsigned int major  = (a & b) ^ (a & c) ^ (b & c);
    const unsigned int second = sum0 + major;
    h = g;
    g = f;
    f = e;
    e = d + first;
    d = c;
    c = b;
    b = a;
    a = first + second;
  }
  hash[0] += a;
  hash[1] += b;
  hash[2] += c;
  hash[3] += d;
  hash[4] += e;
  hash[5] += f;
  hash[6] += g;
  hash[7] += h;
}
