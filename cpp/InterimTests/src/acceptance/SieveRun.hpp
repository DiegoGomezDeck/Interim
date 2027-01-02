#ifndef SieveRun_hpp
#define SieveRun_hpp

#include "acceptance/MicrocodeRun.hpp"

#include <vector>


class SieveRun : public MicrocodeRun {
private:
  static bool isWithin(const std::vector<unsigned short>& some, const std::vector<unsigned short>& others);

public:
  static const int NUMBERS      = 1000000;
  static const int SIEVE_WORDS  = 31250;
  static const int SCREEN_WORDS = 30704;

  explicit SieveRun(const PROMImages* proms);

  SieveRun(const SieveRun&) = delete;

  SieveRun& operator=(const SieveRun&) = delete;

  void runUntilPassCount(int passes);

  bool drawsWhatTheSieveHoldsInAFrame();

  int passCount() const;

  std::vector<unsigned short> sieve() const;

  std::vector<unsigned short> screen() const;

  static std::vector<unsigned short> referenceSieve();

  static int primesIn(const std::vector<unsigned short>& sieve);

};


#endif
