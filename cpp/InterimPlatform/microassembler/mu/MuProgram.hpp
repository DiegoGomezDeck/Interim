#ifndef MuProgram_hpp
#define MuProgram_hpp

#include "microassembler/AssembledMicrocode.hpp"
#include "microassembler/MicroBinary.hpp"
#include "microassembler/mu/MuAddresses.hpp"
#include "microassembler/mu/MuFlowRules.hpp"
#include "microassembler/mu/MuMicroInstruction.hpp"
#include "microassembler/mu/MuNames.hpp"
#include "microassembler/mu/MuStatement.hpp"
#include "microassembler/mu/MuSymbols.hpp"

#include <map>
#include <string>
#include <vector>


class MuProgram {
private:
  struct PlacedInstruction {
    std::string           place;
    int                   address;
    MicroInstructionDraft draft;
    std::string           target;
  };

  MuSymbols                      _symbols;
  MuAddresses                    _addresses;
  MuNames                        _names;
  std::vector<PlacedInstruction> _instructions;

  void readStatement(const MuStatement& statement);

  void readInstruction(const MuStatement& statement);

  int next(size_t instruction) const;

  int addressOf(const std::string& target) const;

  std::map<int, MuFlowRules::Step> stepsByAddress() const;

  void writeName(const std::string& name, MicroBinary* binary) const;

public:
  MuProgram();

  void read(const MuStatement& statement);

  AssembledMicrocode assembled() const;

  MicroBinary binary() const;

  std::vector<std::string> warnings() const;

};


#endif
