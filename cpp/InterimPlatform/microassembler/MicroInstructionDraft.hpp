#ifndef MicroInstructionDraft_hpp
#define MicroInstructionDraft_hpp

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"

#include <map>
#include <string>


class MicroInstructionDraft {
private:
  std::map<std::string, int> _fields;

  void claim(const std::string& field, int value);

  bool isFree(const std::string& field) const;

  int valueOf(const std::string& field, int unclaimed) const;

public:
  MicroInstructionDraft();

  void selectR(int rsel);

  void compute(ALUFunction aluf);

  void drive(BusSource bs);

  void perform(SpecialFunction1 f1);

  void perform(SpecialFunction2 f2);

  void loadT();

  void loadL();

  void readConstant(int address);

  bool performs(SpecialFunction1 f1) const;

  bool performs(SpecialFunction2 f2) const;

  bool readsConstant() const;

  bool selectsR(int rsel) const;

  bool readsMD() const;

  unsigned int word(int next) const;

};


#endif
