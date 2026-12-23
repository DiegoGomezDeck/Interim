#ifndef TaskAnswers_hpp
#define TaskAnswers_hpp

#include "cpu/MicroInstruction.hpp"


class TaskAnswers {
private:
  bool           _emulated;
  bool           _replacesLoadR;
  unsigned short _busAND;
  int            _rsel;

public:
  TaskAnswers();

  void startFor(const MicroInstruction& instruction);

  void refuse();

  void replaceLoadR();

  void andOntoTheBUS(unsigned short word);

  void selectR(int rsel);

  bool isEmulated() const;

  bool replacesLoadR() const;

  unsigned short busAND() const;

  int rsel() const;

};


#endif
