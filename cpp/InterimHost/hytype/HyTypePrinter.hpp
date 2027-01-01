#ifndef HyTypePrinter_hpp
#define HyTypePrinter_hpp

#include "dover/PageSink.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/NoHardwareNoiseSink.hpp"
#include "hytype/HyTypePaper.hpp"
#include "hytype/HyTypeWork.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "utilityport/UtilityPortDevice.hpp"


class HyTypePrinter : public UtilityPortDevice {
private:
  static constexpr unsigned short READY_WITHOUT_CHECK = 0061777;
  static constexpr int            PAPER_STROBE        = 0100000;
  static constexpr int            RESTORE             = 0040000;
  static constexpr int            RIBBON_UP           = 0020000;
  static constexpr int            DAISY_STROBE        = 0010000;
  static constexpr int            CARRIAGE_STROBE     = 0004000;
  static constexpr int            NEGATIVE            = 0002000;
  static constexpr int            MAGNITUDE           = 0001777;
  static constexpr int            CHARACTER           = 0000177;
  static constexpr int            BLACKEST            = 8;

  HyTypePaper         _paper;
  unsigned short      _utilout;
  int                 _carriage;
  int                 _strikes;
  HyTypeWork          _work;
  NoHardwareNoiseSink _silence;
  HardwareNoiseSink*  _noises;

  static int displacementIn(unsigned short word);

  bool isStrobed(unsigned short word, int strobe) const;

  void rest();

  void restore();

  void moveCarriage(int displacement);

  void feedPaper(int displacement);

  void print(int character);

public:
  HyTypePrinter();

  HyTypePrinter(const HyTypePrinter&) = delete;

  HyTypePrinter& operator=(const HyTypePrinter&) = delete;

  void connect(PageSink* pageSink);

  void connectNoises(HardwareNoiseSink* noises);

  void outputLatched(long long cycle, unsigned short word) override;

  unsigned short inputLines(long long cycle) const override;

  const HyTypeWork& work() const;

  void startFrame();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
