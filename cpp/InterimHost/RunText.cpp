#include "RunText.hpp"


const std::string RunText::SEPARATOR = " · ";

std::string RunText::details(const Run& run) {
  const std::string drive1 = run.hasDrive1() ? SEPARATOR + pack(1, run.drive1()) : "";
  return run.systemName() + SEPARATOR + run.controlRAM() + " control RAM" + SEPARATOR + pack(0, run.drive0()) + drive1;
}

std::string RunText::pack(int unit, const std::string& path) {
  const std::string file = path.empty() ? "none" : path.substr(path.rfind('/') + 1);
  return "drive " + std::to_string(unit) + ": " + file;
}
