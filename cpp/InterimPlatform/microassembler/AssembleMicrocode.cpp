#include "AssembleMicrocode.hpp"

#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/ConstantLayout.hpp"
#include "microassembler/MicroAddresses.hpp"
#include "microassembler/MicroAssembler.hpp"
#include "microassembler/MicrocodeError.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


int AssembleMicrocode::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() != 2) {
    err << "Usage: ./assemble-microcode.sh <source.mu> <folder>\n";
    return FAILURE;
  }
  try {
    write(read(arguments[0]), arguments[1], out);
    return SUCCESS;
  }
  catch (const MicrocodeError& refusal) {
    err << "assemble-microcode: " << arguments[0] << ", " << refusal.what() << "\n";
  }
  catch (const std::exception& exception) {
    err << "assemble-microcode: " << exception.what() << "\n";
  }
  return FAILURE;
}

std::string AssembleMicrocode::read(const std::string& source) {
  std::ifstream file(source);
  if (!file) {
    throw std::runtime_error("no microcode source " + source);
  }
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

void AssembleMicrocode::write(const std::string& text, const std::string& folder, std::ostream& out) {
  const AssembledMicrocode microcode = MicroAssembler::assemble(text);
  const AssembledPROMs     proms(microcode);
  std::filesystem::create_directories(folder);
  for (const std::string& prom : proms.names()) {
    std::ofstream file(std::filesystem::path(folder) / prom, std::ios::binary);
    for (int address = 0; address < proms.size(prom); address++) {
      file.put((char) proms.read(prom, address));
    }
    if (!file.flush()) {
      throw std::runtime_error("cannot write " + prom + " in " + folder);
    }
  }
  out << microcode.instructionCount() << " microinstructions of " << (int) MicroAddresses::COUNT << ", "
      << microcode.constantCount() << " constants of " << (int) ConstantLayout::USABLE << "\n";
}
