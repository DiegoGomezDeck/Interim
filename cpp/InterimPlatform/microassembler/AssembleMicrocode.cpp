#include "AssembleMicrocode.hpp"

#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/MicroAddresses.hpp"
#include "microassembler/MicroAssembler.hpp"
#include "microassembler/MicrocodeError.hpp"
#include "microassembler/MicrocodeFile.hpp"
#include "microassembler/mu/MuAssembler.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>


static const std::string MU_SWITCH = "--mu";

int AssembleMicrocode::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  const bool   inMu   = !arguments.empty() && arguments[0] == MU_SWITCH;
  const size_t source = inMu ? 1 : 0;
  if (arguments.size() != source + 2) {
    err << "Usage: ./assemble-microcode.sh [--mu] <source.mu> <folder>\n";
    return FAILURE;
  }
  const std::string& path = arguments[source];
  try {
    write(inMu ? MuAssembler::assemble(path) : MicroAssembler::assemble(MicrocodeFile::read(path)), arguments[source + 1], out);
    return SUCCESS;
  }
  catch (const MicrocodeError& refusal) {
    err << "assemble-microcode: " << path << ", " << refusal.what() << "\n";
  }
  catch (const std::exception& exception) {
    err << "assemble-microcode: " << exception.what() << "\n";
  }
  return FAILURE;
}

void AssembleMicrocode::write(const AssembledMicrocode& microcode, const std::string& folder, std::ostream& out) {
  const AssembledPROMs proms(microcode);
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
      << microcode.constantCount() << " constants of " << microcode.constantRoom() << "\n";
}
