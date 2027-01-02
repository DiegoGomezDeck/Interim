#ifndef MicrocodeRun_hpp
#define MicrocodeRun_hpp

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "display/FrameBuffer.hpp"
#include "system/Alto.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"


class MicrocodeRun {
private:
  const AltoIIXMSystem       _altoIIXM;
  const OneKRAMConfiguration _oneKRAM;
  Alto                       _alto;
  const int                  _reportAddress;
  long long                  _finishedCycle;

  void fillRegisters();

protected:
  unsigned short wordAt(int address) const;

  const FrameBuffer& frameBuffer() const;

public:
  static const int FEW_CYCLES   = 8;
  static const int FRAME_CYCLES = 2 * AltoTiming::FIELD_CYCLES;

  MicrocodeRun(const PROMImages* proms, int reportAddress);

  MicrocodeRun(const MicrocodeRun&) = delete;

  MicrocodeRun& operator=(const MicrocodeRun&) = delete;

  Alto* alto();

  void run(int cycles);

  bool isFinished() const;

  long long finishedCycle() const;

  long long ticks() const;

};


#endif
