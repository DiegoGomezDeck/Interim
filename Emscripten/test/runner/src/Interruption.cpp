#include "Interruption.hpp"

#include <signal.h>


std::atomic<int> Interruption::_signal(NONE);

void Interruption::remember(int signal) {
  _signal = signal;
}

void Interruption::listen() {
  struct sigaction once = {};
  once.sa_handler = remember;
  once.sa_flags   = static_cast<int>(SA_RESTART | SA_RESETHAND);
  sigaction(SIGINT, &once, nullptr);
  sigaction(SIGTERM, &once, nullptr);
}

bool Interruption::came() {
  return _signal != NONE;
}

int Interruption::exitStatus() {
  return SIGNAL_STATUSES + _signal;
}

void Interruption::forget() {
  _signal = NONE;
}
