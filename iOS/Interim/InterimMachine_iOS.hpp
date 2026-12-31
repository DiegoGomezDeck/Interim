#ifndef InterimMachine_iOS_hpp
#define InterimMachine_iOS_hpp

#include "BonjourPeers_iOS.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "files/InstalledPROMs.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "log/LogSink.hpp"
#include "log/RoomLog.hpp"
#include "network/PeerCable.hpp"
#include "network/PeerCableLog.hpp"
#include "room/HeldLights.hpp"
#include "room/RoomLock.hpp"
#include "room/RunningMachine.hpp"
#include "running/RoomStart.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"

#include <atomic>
#include <dispatch/dispatch.h>
#include <memory>
#include <string>

@class AltoCardView;
@class AltoScreenView;
@class AltoTitleView;
@class DeviceLightsView;
@class HyTypePaperView;


class InterimMachine_iOS : public InterimSessionHost, public RunningMachine {
private:
  const int                                _index;
  const Run                                _run;
  MillisClock* const                       _clock;
  RoomLog* const                           _log;
  const ROMFolderPROMs                     _proms;
  PeerCableLog                             _peerCableLog;
  const std::unique_ptr<PeerCable>         _peerCable;
  const std::unique_ptr<BonjourPeers_iOS>  _bonjourPeers;
  RunSession                               _runSession;
  AltoScreenView* const                    _screenView;
  AltoTitleView* const                     _titleView;
  AltoCardView* const                      _cardView;
  DeviceLightsView* const                  _lightsView;
  HyTypePaperView* const                   _paperView;
  HeldLights                               _lights;
  const std::shared_ptr<std::atomic<bool>> _frameOnItsWay;

  void provideItsScreen();

  void provideItsPDF(RoomLock* lock);

  void showPrintedPages();

  void showPrintedPage(const PrintTray& tray, int index);

  static std::unique_ptr<PeerCable> peerCableFor(const Run& run, PeerCableLog* log);

  static std::unique_ptr<BonjourPeers_iOS> bonjourPeersOf(PeerCable* cable);

  dispatch_block_t showingPower(bool on) const;

  static void onTheMainThread(dispatch_block_t show);

public:
  InterimMachine_iOS(const InstalledPROMs& proms, const Room& room, int machine, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog* log, LogSink* sink);

  InterimMachine_iOS(const InterimMachine_iOS&) = delete;

  InterimMachine_iOS& operator=(const InterimMachine_iOS&) = delete;

  RunSession* runSession();

  InterimSession* session() override;

  void showPower(bool on) override;

  bool isOff() const;

  const Run& run() const;

  AltoScreenView* screenView() const;

  AltoTitleView* titleView() const;

  AltoCardView* cardView() const;

  DeviceLightsView* lightsView() const;

  HyTypePaperView* paperView() const;

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

};


#endif
