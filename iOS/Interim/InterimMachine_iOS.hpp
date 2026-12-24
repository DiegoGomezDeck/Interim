#ifndef InterimMachine_iOS_hpp
#define InterimMachine_iOS_hpp

#include "BonjourPeers_iOS.hpp"
#include "PeerCableLog_iOS.hpp"
#include "Room.hpp"
#include "RoomLog_iOS.hpp"
#include "Run.hpp"
#include "audio/AudioSink.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "network/PeerCable.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/RoomLock.hpp"
#include "room/SteppedMachine.hpp"
#include "running/RoomStart.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <atomic>
#include <dispatch/dispatch.h>
#include <memory>
#include <string>

@class AltoCardView;
@class AltoScreenView;
@class AltoTitleView;
@class PrintTrayView;


class InterimMachine_iOS : public InterimSessionHost, public FocusableMachine, public SteppedMachine {
private:
  const Run                                _run;
  const std::string                        _label;
  MillisClock* const                       _clock;
  RoomLog_iOS                              _roomLog;
  const PROMImageFiles                     _proms;
  PeerCableLog_iOS                         _peerCableLog;
  const std::unique_ptr<PeerCable>         _peerCable;
  const std::unique_ptr<BonjourPeers_iOS>  _bonjourPeers;
  RunSession                               _runSession;
  AltoScreenView* const                    _screenView;
  AltoTitleView* const                     _titleView;
  AltoCardView* const                      _cardView;
  PrintTrayView* const                     _printTrayView;
  const std::shared_ptr<std::atomic<bool>> _frameOnItsWay;

  static PrintTrayView* printTrayViewFor(const Run& run);

  void providePrintedSheets(RoomLock* lock);

  static std::unique_ptr<PeerCable> peerCableFor(const Run& run, CableObserver* observer);

  static std::unique_ptr<BonjourPeers_iOS> bonjourPeersOf(PeerCable* cable);

  dispatch_block_t showingItsPower() const;

  static void onTheMainThread(dispatch_block_t show);

public:
  InterimMachine_iOS(const std::string& promFolder, const Room& room, int machine, const RoomStart& start, MillisClock* clock, RoomLock* lock);

  InterimMachine_iOS(const InterimMachine_iOS&) = delete;

  InterimMachine_iOS& operator=(const InterimMachine_iOS&) = delete;

  void step() override;

  bool isHalted() const override;

  bool isOff() const;

  void powerOff();

  void powerOn();

  CycledMachine* cycledMachine();

  const Run& run() const;

  const std::string& label() const;

  AltoScreenView* screenView() const;

  AltoTitleView* titleView() const;

  AltoCardView* cardView() const;

  PrintTrayView* printTrayView() const;

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  MachineSnapshot snapshot() const;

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
