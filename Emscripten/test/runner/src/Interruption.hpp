#ifndef Interruption_hpp
#define Interruption_hpp

#include <atomic>


class Interruption {
private:
  static const int NONE            = 0;
  static const int SIGNAL_STATUSES = 128;

  static std::atomic<int> _signal;

  static void remember(int signal);

public:
  static void listen();

  static bool came();

  static int exitStatus();

  static void forget();

};


#endif
