#include "FunctionCheck.hpp"


FunctionCheck::FunctionCheck(const Run& run) :
  _run(run)
{
}

void FunctionCheck::run(Report& report) {
  _run(report);
}
