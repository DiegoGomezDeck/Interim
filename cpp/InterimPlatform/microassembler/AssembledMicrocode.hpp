#ifndef AssembledMicrocode_hpp
#define AssembledMicrocode_hpp

#include "cpu/MicroInstruction.hpp"

#include <vector>


class AssembledMicrocode {
private:
  const std::vector<unsigned int>   _words;
  const std::vector<unsigned short> _constants;
  const int                         _instructionCount;
  const int                         _constantCount;
  const int                         _constantRoom;

public:
  static constexpr unsigned int UNUSED_WORD = ~MicroInstruction::INVERTED_BITS;

  AssembledMicrocode(const std::vector<unsigned int>& words, const std::vector<unsigned short>& constants, int instructionCount, int constantCount, int constantRoom);

  unsigned int word(int address) const;

  unsigned short constant(int address) const;

  int instructionCount() const;

  int constantCount() const;

  int constantRoom() const;

};


#endif
