#include "MuAssembler.hpp"

#include "microassembler/mu/MuProgram.hpp"
#include "microassembler/mu/MuSource.hpp"


AssembledMicrocode MuAssembler::assemble(const std::string& path) {
  const MuSource source(path);
  MuProgram      program;
  for (const MuStatement& statement : source.statements()) {
    program.read(statement);
  }
  return program.assembled();
}
