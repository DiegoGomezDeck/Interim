#ifndef AssembledMicrocode_hpp
#define AssembledMicrocode_hpp

#include <vector>


class AssembledMicrocode {
private:
  const std::vector<unsigned int>   _words;
  const std::vector<unsigned short> _constants;
  const int                         _instructionCount;
  const int                         _constantCount;

public:
  AssembledMicrocode(const std::vector<unsigned int>& words, const std::vector<unsigned short>& constants, int instructionCount, int constantCount);

  unsigned int word(int address) const;

  unsigned short constant(int address) const;

  int instructionCount() const;

  int constantCount() const;

};


#endif
