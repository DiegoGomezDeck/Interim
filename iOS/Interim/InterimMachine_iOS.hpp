#ifndef InterimMachine_iOS_hpp
#define InterimMachine_iOS_hpp

#include "BonjourPeers_iOS.hpp"
#include "HostClock.hpp"
#include "PeerCableLog_iOS.hpp"
#include "Run.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFiles.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "network/PeerCable.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/RoomLock.hpp"
#include "room/SteppedMachine.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"

#include <atomic>
#include <dispatch/dispatch.h>
#include <memory>
#include <string>

@class AltoScreenView;
@class InfoView;
@class PrintTrayView;


class InterimMachine_iOS : public InterimSessionHost, public FocusableMachine, public SteppedMachine {
private:
  const Run                                _run;
  HostClock* const                         _clock;
  const PROMImageFiles                     _proms;
  const std::unique_ptr<DiskPackFile>      _pack0;
  const std::unique_ptr<DiskPackFile>      _pack1;
  const TridentPackFiles                   _tridentPacks;
  PeerCableLog_iOS                         _peerCableLog;
  const std::unique_ptr<PeerCable>         _peerCable;
  const std::unique_ptr<BonjourPeers_iOS>  _bonjourPeers;
  InterimSession                           _session;
  AltoScreenView* const                    _screenView;
  InfoView* const                          _panelInfoView;
  PrintTrayView* const                     _printTrayView;
  const std::shared_ptr<std::atomic<bool>> _frameOnItsWay;

  static PrintTrayView* printTrayViewFor(const Run& run);

  void connectDover(RoomLock* lock);

  static std::unique_ptr<DiskPackFile> packAt(const std::string& path);

  static std::unique_ptr<PeerCable> peerCableFor(const Run& run, PeerCableObserver* observer);

  static std::unique_ptr<BonjourPeers_iOS> bonjourPeersOf(PeerCable* cable);

  void load(DiskUnit unit, DiskPackFile* pack);

  void loadTridentPacks();

  static void onTheMainThread(dispatch_block_t show);

public:
  InterimMachine_iOS(const std::string& promFolder, const Run& run, const std::string& restricted, HostClock* clock, RoomLock* lock);

  InterimMachine_iOS(const InterimMachine_iOS&) = delete;

  InterimMachine_iOS& operator=(const InterimMachine_iOS&) = delete;

  void step() override;

  bool isHalted() const override;

  CycledMachine* cycledMachine();

  const Run& run() const;

  AltoScreenView* screenView() const;

  InfoView* panelInfoView() const;

  PrintTrayView* printTrayView() const;

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  PacedInput* input() override;

  HostPointer* pointer() override;

  void connectAudioSink(AudioSink* sink) override;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

};


#endif
