#ifndef MicroInstructionField_hpp
#define MicroInstructionField_hpp


class MicroInstructionField {
private:
  const int _offset;
  const int _mask;

public:
  MicroInstructionField(int offset, int width);

  int extractFrom(unsigned int microInstructionWord) const;

  bool isSetIn(unsigned int microInstructionWord) const;

  unsigned int wordOf(int value) const;

};


#endif
