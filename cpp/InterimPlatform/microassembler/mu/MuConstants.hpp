#ifndef MuConstants_hpp
#define MuConstants_hpp

#include <map>
#include <vector>


class MuConstants {
private:
  static const int BUS_SOURCES = 8;
  static const int FIRST_MASK  = 4;

  std::map<int, unsigned short> _memory;

  int firstFreeOrHolding(int constant, int start, int step);

public:
  static constexpr int COUNT = 256;
  static constexpr int ZERO  = 0;

  MuConstants();

  int addressOf(int constant);

  int addressOfMask(int constant, int busSource);

  int count() const;

  const std::map<int, unsigned short>& places() const;

  std::vector<unsigned short> memory() const;

};


#endif
