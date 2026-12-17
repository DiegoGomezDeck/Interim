#ifndef MicroInstruction_hpp
#define MicroInstruction_hpp

#include "words/BitField.hpp"


class MicroInstruction {
private:
  static const BitField RSEL;
  static const BitField ALUF;
  static const BitField BS;
  static const BitField F1;
  static const BitField F2;
  static const BitField LOAD_T;
  static const BitField LOAD_L;
  static const BitField NEXT;

  const unsigned int _word;

public:
  explicit MicroInstruction(unsigned int word);

  int rsel() const;

  int aluFunction() const;

  int busSource() const;

  int f1() const;

  int f2() const;

  bool loadsT() const;

  bool loadsL() const;

  int next() const;

};


#endif
