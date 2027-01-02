#ifndef MuMicroInstruction_hpp
#define MuMicroInstruction_hpp

#include "cpu/BusSource.hpp"
#include "microassembler/MicroInstructionDraft.hpp"
#include "microassembler/mu/MuSymbols.hpp"

#include <map>
#include <string>
#include <vector>


class MuMicroInstruction {
private:
  enum class Field {
    RSELECT,
    ALUF,
    BS,
    F1,
    F2
  };

  const MuSymbols* const _symbols;
  std::map<Field, int>   _fields;
  std::string            _target;
  bool                   _loadsT;
  bool                   _loadsL;
  bool                   _readsConstant;
  bool                   _readsZero;

  void readClause(const std::string& clause);

  void assign(const std::vector<std::string>& destinations, const std::string& source);

  int loadDestinations(const std::vector<std::string>& destinations);

  bool readWhole(const std::string& source, int needs);

  bool readOperandAndFunction(const std::string& source, int needs);

  const MuSymbol* sourceNamed(const std::string& name) const;

  void apply(const MuMeaning& meaning);

  void drive(BusSource bs, int rselect);

  void readConstant(int address);

  void set(Field field, int value);

  bool isSet(Field field) const;

  bool has(Field field, int value) const;

  int valueOf(Field field) const;

  void readDeferredZero();

  void refuseShiftsToS() const;

public:
  MuMicroInstruction(const std::string& clauses, const MuSymbols* symbols);

  MicroInstructionDraft draft() const;

  const std::string& target() const;

};


#endif
