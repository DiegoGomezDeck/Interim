#ifndef ALUOutput_hpp
#define ALUOutput_hpp


class ALUOutput {
private:
  const unsigned short _word;
  const bool           _carry;

public:
  ALUOutput(unsigned short word, bool carry);

  unsigned short word() const;

  bool carry() const;

};


#endif
