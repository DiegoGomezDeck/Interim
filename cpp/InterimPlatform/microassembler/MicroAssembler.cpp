#include "MicroAssembler.hpp"

#include "cpu/MicroInstruction.hpp"
#include "microassembler/MicroAddresses.hpp"
#include "microassembler/MicroFlowRules.hpp"
#include "microassembler/RepeatedLines.hpp"

#include <sstream>


AssembledMicrocode MicroAssembler::assemble(const std::string& source) {
  const RepeatedLines repeated(linesOf(source));
  Microprogram        program;
  for (const SourceLine& line : repeated.lines()) {
    program.read(line);
  }
  MicroFlowRules::check(program);
  return AssembledMicrocode(wordsOf(program), program.constants().memory(), (int) program.steps().size(), program.constants().count());
}

std::vector<SourceLine> MicroAssembler::linesOf(const std::string& source) {
  std::vector<SourceLine> lines;
  std::istringstream      stream(source);
  int                     number = 0;
  for (std::string text; std::getline(stream, text);) {
    number++;
    const SourceLine line(number, text);
    if (!line.isEmpty()) {
      lines.push_back(line);
    }
  }
  return lines;
}

std::vector<unsigned int> MicroAssembler::wordsOf(const Microprogram& program) {
  const MicroAddresses      addresses(program);
  std::vector<unsigned int> words((size_t) MicroAddresses::COUNT, ~MicroInstruction::INVERTED_BITS);
  for (int step = 0; step < (int) program.steps().size(); step++) {
    const int next = addresses.addressOf(program.successorsOf(step)[0]);
    words[(size_t) addresses.addressOf(step)] = program.steps()[(size_t) step].draft().word(next);
  }
  return words;
}
