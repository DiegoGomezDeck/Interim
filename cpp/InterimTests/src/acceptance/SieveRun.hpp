#ifndef SieveRun_hpp
#define SieveRun_hpp

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "system/Alto.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <vector>


class SieveRun {
private:
  const AltoIIXMSystem       _altoIIXM;
  const OneKRAMConfiguration _oneKRAM;
  Alto                       _alto;
  long long                  _finishedCycle;

  unsigned short wordAt(int address) const;

  void fillRegisters();

  void run(int cycles);

  static bool isWithin(const std::vector<unsigned short>& some, const std::vector<unsigned short>& others);

public:
  static const int NUMBERS      = 1000000;
  static const int SIEVE_WORDS  = 31250;
  static const int SCREEN_WORDS = 30704;

  explicit SieveRun(const PROMImages* proms);

  SieveRun(const SieveRun&) = delete;

  SieveRun& operator=(const SieveRun&) = delete;

  Alto* alto();

  void runUntilPassCount(int passes);

  bool drawsWhatTheSieveHoldsInAFrame();

  int passCount() const;

  bool isFinished() const;

  long long finishedCycle() const;

  long long ticks() const;

  std::vector<unsigned short> sieve() const;

  std::vector<unsigned short> screen() const;

  static std::vector<unsigned short> referenceSieve();

  static int primesIn(const std::vector<unsigned short>& sieve);

};


#endif
