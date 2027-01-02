#include "MuAssembler.hpp"

#include "microassembler/mu/MuProgram.hpp"
#include "microassembler/mu/MuSource.hpp"


static MuProgram programOf(const std::string& path) {
  const MuSource source(path);
  MuProgram      program;
  for (const MuStatement& statement : source.statements()) {
    program.read(statement);
  }
  return program;
}

AssembledMicrocode MuAssembler::assemble(const std::string& path) {
  return programOf(path).assembled();
}

MicroBinary MuAssembler::binary(const std::string& path) {
  return programOf(path).binary();
}
