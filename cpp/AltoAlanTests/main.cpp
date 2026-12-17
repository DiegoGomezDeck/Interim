#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#include "progress/TestCaseProgress.hpp"


DOCTEST_REGISTER_LISTENER("progress", 0, TestCaseProgress);

int main(int argc, char** argv) {
  doctest::Context context;
  context.applyCommandLine(argc, argv);
  return context.run();
}
