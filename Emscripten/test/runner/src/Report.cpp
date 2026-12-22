#include "Report.hpp"


Report::Report(const Write& write) :
  _write(write),
  _failures(0)
{
}

void Report::check(const std::string& name, bool ok, const std::string& got) {
  if (!ok) {
    _failures++;
  }
  _write((ok ? "PASS " : "FAIL ") + name + " (got " + got + ")");
}

void Report::log(const std::string& line) {
  _write(line);
}

int Report::failures() const {
  return _failures;
}
