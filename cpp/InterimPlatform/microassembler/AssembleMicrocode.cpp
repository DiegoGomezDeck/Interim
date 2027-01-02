#include "AssembleMicrocode.hpp"

#include "microassembler/AssembledMicrocode.hpp"
#include "microassembler/MicroAddresses.hpp"
#include "microassembler/MicroAssembler.hpp"
#include "microassembler/MicrocodeError.hpp"
#include "microassembler/MicrocodeFile.hpp"
#include "microassembler/mu/MuAssembler.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>


static const std::string MU_SWITCH = "--mu";

static bool isMicroBinary(const std::string& path) {
  const std::string extension = std::filesystem::path(path).extension().string();
  return extension == ".mb" || extension == ".MB";
}

int AssembleMicrocode::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  const bool   inMu   = !arguments.empty() && arguments[0] == MU_SWITCH;
  const size_t source = inMu ? 1 : 0;
  if (arguments.size() != source + 2 || (!inMu && isMicroBinary(arguments.back()))) {
    err << "Usage: ./assemble-microcode.sh [--mu] <source.mu> <folder>\n"
           "       ./assemble-microcode.sh --mu <source.mu> <file.mb>\n";
    return FAILURE;
  }
  const std::string& path        = arguments[source];
  const std::string& destination = arguments[source + 1];
  try {
    if (inMu) {
      assembleMu(path, destination, out, err);
    }
    else {
      const AssembledMicrocode microcode = MicroAssembler::assemble(MicrocodeFile::read(path));
      write(AssembledPROMs(microcode), destination);
      tellSize(microcode, out);
    }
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

void AssembleMicrocode::assembleMu(const std::string& path, const std::string& destination, std::ostream& out, std::ostream& err) {
  const MuProgram          program   = MuAssembler::read(path);
  const AssembledMicrocode microcode = program.assembled();
  for (const std::string& warning : program.warnings()) {
    err << "assemble-microcode: " << path << ", warning, " << warning << "\n";
  }
  if (isMicroBinary(destination)) {
    write(program.binary(), destination);
  }
  else {
    write(AssembledPROMs(microcode), destination);
  }
  tellSize(microcode, out);
}

void AssembleMicrocode::tellSize(const AssembledMicrocode& microcode, std::ostream& out) {
  out << microcode.instructionCount() << " microinstructions of " << (int) MicroAddresses::COUNT << ", "
      << microcode.constantCount() << " constants of " << microcode.constantRoom() << "\n";
}

void AssembleMicrocode::write(const AssembledPROMs& proms, const std::string& folder) {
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
}

void AssembleMicrocode::write(const MicroBinary& binary, const std::string& path) {
  const std::filesystem::path folder = std::filesystem::path(path).parent_path();
  if (!folder.empty()) {
    std::filesystem::create_directories(folder);
  }
  std::ofstream file(path, std::ios::binary);
  file << binary.bytes();
  if (!file.flush()) {
    throw std::runtime_error("cannot write " + path);
  }
}
