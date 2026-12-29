#ifndef ALUOutput_hpp
#define ALUOutput_hpp


class ALUOutput {
private:
  unsigned short _word;
  bool           _carry;

public:
  ALUOutput();

  void hold(unsigned short word, bool carry);

  unsigned short word() const;

  bool carry() const;

};


#endif
