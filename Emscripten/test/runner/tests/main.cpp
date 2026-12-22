#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#include <csignal>


int main(int argc, char** argv) {
  std::signal(SIGPIPE, SIG_IGN);
  doctest::Context context;
  context.applyCommandLine(argc, argv);
  return context.run();
}
