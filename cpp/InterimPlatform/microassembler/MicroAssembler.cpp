#include "MicroAssembler.hpp"

#include "cpu/MicroInstruction.hpp"

#include <sstream>


AssembledMicrocode MicroAssembler::assemble(const std::string& source) {
  Microprogram program;
  for (const SourceLine& line : linesOf(source)) {
    program.read(line);
  }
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
  const std::vector<MicroStep>& steps = program.steps();
  std::vector<unsigned int>     words(WORDS, ~MicroInstruction::INVERTED_BITS);
  for (size_t step = 0; step < steps.size(); step++) {
    words[step] = steps[step].draft().word(program.successorsOf((int) step)[0]);
  }
  return words;
}
