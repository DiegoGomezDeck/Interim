#ifndef SpruceServerRun_hpp
#define SpruceServerRun_hpp

#include "acceptance/KeySchedule.hpp"
#include "display/FrameBuffer.hpp"
#include "dover/PageSink.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/Alto.hpp"
#include "timing/CycleClock.hpp"

#include <memory>
#include <string>
#include <vector>


class SpruceServerRun {
private:
  static const int KEY_DOWN_CYCLES = 200000;
  static const int KEY_UP_CYCLES   = 200000;

  const ROMFolderPROMs                      _proms;
  DiskPackFile                              _pack1;
  DiskPackFile                              _pack2;
  Alto                                      _alto;
  MouseHand                                 _mouseHand;
  SteadyClock                               _clock;
  CycleProgress                             _progress;
  std::vector<std::unique_ptr<KeySchedule>> _schedules;
  int                                       _cycle;

  void playSchedules();

public:
  static bool present();

  explicit SpruceServerRun(int cycles);

  void connectPageSink(PageSink* pageSink);

  void jumperROSCable();

  const CycleClock* clock();

  void typeAt(int cycle, const std::vector<AltoKey>& keys);

  void runUntil(int cycle);

  int cycle() const;

  void moveMouse(int dx, int dy);

  InputDevices& devices();

  const FrameBuffer& frameBuffer() const;

  std::string writeScreen(const std::string& file) const;

  void copyPacksTo(SpruceServerRun* run) const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
