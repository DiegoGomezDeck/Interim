#include "MuAssembler.hpp"

#include "microassembler/mu/MuSource.hpp"


MuProgram MuAssembler::read(const std::string& path) {
  const MuSource source(path);
  MuProgram      program;
  for (const MuStatement& statement : source.statements()) {
    program.read(statement);
  }
  return program;
}

AssembledMicrocode MuAssembler::assemble(const std::string& path) {
  return read(path).assembled();
}
