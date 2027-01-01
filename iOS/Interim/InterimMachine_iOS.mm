#import "InterimMachine_iOS.hpp"

#import "AltoCardView.h"
#import "AltoScreenView.h"
#import "AltoTitleView.h"
#import "DeviceLightsView.h"
#import "HyTypePaperView.h"
#import "PrintTrayView.h"
#import "PrintedPageImage.hpp"

#include "activity/ActivityReport.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/PrintTray.hpp"

#include <mutex>
#include <vector>


static const int ANY_FREE_PORT = 0;

InterimMachine_iOS::InterimMachine_iOS(const InstalledPROMs& proms, const Room& room, int machine, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog* log, LogSink* sink) :
  _index(machine),
  _run(room.machine(machine).run()),
  _clock(clock),
  _log(log),
  _proms(proms.of(_run)),
  _peerCableLog(sink),
  _peerCable(peerCableFor(_run, &_peerCableLog)),
  _bonjourPeers(bonjourPeersOf(_peerCable.get())),
  _runSession(start.sessionOf(room, machine, &_proms, this)),
  _screenView([[AltoScreenView alloc] initWithScreen:_runSession.session()->screen()]),
  _titleView([[AltoTitleView alloc] initWithLabel:[NSString stringWithUTF8String:room.machine(machine).label().c_str()]]),
  _cardView([[AltoCardView alloc] initWithLabel:[NSString stringWithUTF8String:room.machine(machine).label().c_str()] run:_run alone:room.size() == 1 fromScratch:start.isFromScratch()]),
  _lightsView([[DeviceLightsView alloc] initWithFrame:CGRectZero]),
  _paperView([[HyTypePaperView alloc] initWithFrame:CGRectZero]),
  _lights(),
  _frameOnItsWay(std::make_shared<std::atomic<bool>>(false))
{
  if (_peerCable != nullptr) {
    _runSession.session()->plugIntoCable(_peerCable.get());
  }
  provideItsScreen();
  if (_run.prints()) {
    provideItsPDF(lock);
    showPrintedPages();
  }
  if (isOff()) {
    showingPower(false)();
  }
}

void InterimMachine_iOS::provideItsScreen() {
  AltoScreenView* screen = _screenView;
  _cardView.screenProvider = ^UIImage* {
    return screen.shownFrame;
  };
}

void InterimMachine_iOS::provideItsPDF(RoomLock* lock) {
  const PrintTray* tray = &_runSession.session()->printTray();
  const Run*       run  = &_run;
  _cardView.printTrayView.pdfProvider = ^NSData* {
    const std::lock_guard<RoomLock>  locked(*lock);
    const std::vector<unsigned char> pdf = PrintedPagesPDF::encode(tray->sheetsPrintedBy(*run));
    return [NSData dataWithBytes:pdf.data() length:pdf.size()];
  };
}

std::unique_ptr<PeerCable> InterimMachine_iOS::peerCableFor(const Run& run, PeerCableLog* log) {
  if (!run.isOnUDPCable()) {
    return nullptr;
  }
  std::unique_ptr<PeerCable> cable = std::make_unique<PeerCable>(ANY_FREE_PORT);
  cable->registerObserver(log);
  cable->registerPeerObserver(log);
  return cable;
}

std::unique_ptr<BonjourPeers_iOS> InterimMachine_iOS::bonjourPeersOf(PeerCable* cable) {
  return cable != nullptr ? std::make_unique<BonjourPeers_iOS>(cable) : nullptr;
}

void InterimMachine_iOS::onTheMainThread(dispatch_block_t show) {
  if (NSThread.isMainThread) {
    show();
  } else {
    dispatch_async(dispatch_get_main_queue(), show);
  }
}

RunSession* InterimMachine_iOS::runSession() {
  return &_runSession;
}

InterimSession* InterimMachine_iOS::session() {
  return _runSession.session();
}

void InterimMachine_iOS::showPower(bool on) {
  _lights.turnOff();
  _log->powered(_index, on);
  dispatch_async(dispatch_get_main_queue(), showingPower(on));
}

bool InterimMachine_iOS::isOff() const {
  return _runSession.session()->isOff();
}

dispatch_block_t InterimMachine_iOS::showingPower(bool on) const {
  AltoScreenView*   screen = _screenView;
  AltoTitleView*    title  = _titleView;
  AltoCardView*     card   = _cardView;
  DeviceLightsView* lights = _lightsView;
  UIImage*          frame  = [screen paintFrame];
  return ^{
    [screen showPaintedFrame:frame];
    [screen showPower:on];
    [title clearSpeed];
    [card showPower:on];
    [lights showWork:AltoLights()];
  };
}

const Run& InterimMachine_iOS::run() const {
  return _run;
}

AltoScreenView* InterimMachine_iOS::screenView() const {
  return _screenView;
}

AltoTitleView* InterimMachine_iOS::titleView() const {
  return _titleView;
}

AltoCardView* InterimMachine_iOS::cardView() const {
  return _cardView;
}

DeviceLightsView* InterimMachine_iOS::lightsView() const {
  return _lightsView;
}

HyTypePaperView* InterimMachine_iOS::paperView() const {
  return _paperView;
}

const AltoScreen* InterimMachine_iOS::screen() const {
  return _runSession.session()->screen();
}

const PeerCable* InterimMachine_iOS::peerCable() const {
  return _peerCable.get();
}

long long InterimMachine_iOS::cycles() const {
  return _runSession.session()->cycles();
}

double InterimMachine_iOS::nowMillis() {
  return _clock->nowMillis();
}

void InterimMachine_iOS::showFrame() {
  if (NSThread.isMainThread) {
    [_screenView showFrame];
    return;
  }
  if (_frameOnItsWay->exchange(true)) {
    return;
  }
  AltoScreenView*                          view          = _screenView;
  UIImage*                                 frame         = [view paintFrame];
  const std::shared_ptr<std::atomic<bool>> frameOnItsWay = _frameOnItsWay;
  dispatch_async(dispatch_get_main_queue(), ^{
    [view showPaintedFrame:frame];
    frameOnItsWay->store(false);
  });
}

void InterimMachine_iOS::showSpeed(const Speed& speed) {
  AltoTitleView* title    = _titleView;
  AltoCardView*  card     = _cardView;
  const Speed    measured = speed;
  _log->ran(_index, speed);
  onTheMainThread(^{
    [title showSpeed:measured];
    [card showSpeed:measured];
  });
}

void InterimMachine_iOS::showActivity(const AltoHardwareActivity& activity, bool halted) {
  AltoCardView*        card = _cardView;
  const ActivityReport report(activity);
  onTheMainThread(^{
    [card showActivity:report];
  });
  if (_runSession.session()->typing().isAtWork()) {
    _lights.typed();
  }
  if (_runSession.session()->typing().isToShow()) {
    HyTypePaperView* paper  = _paperView;
    const HyTypeWork typing = _runSession.session()->typing();
    onTheMainThread(^{
      [paper showWork:typing];
    });
  }
  _lights.communicated(_runSession.session()->cableActivity());
  if (_lights.ran(activity)) {
    DeviceLightsView* lights = _lightsView;
    const AltoLights  work   = _lights.lights();
    onTheMainThread(^{
      [lights showWork:work];
    });
  }
}

void InterimMachine_iOS::showHalt(const std::string& reason, long long cycles) {
  _log->halted(_index, reason, cycles);
  AltoCardView*     card = _cardView;
  const std::string why  = reason;
  onTheMainThread(^{
    [card showHalt:why atCycle:cycles];
  });
}

void InterimMachine_iOS::pagePrinted(const PrintTray& tray) {
  _lights.printed();
  showPrintedPage(tray, tray.pages() - 1);
}

void InterimMachine_iOS::showPrintedPages() {
  const PrintTray& tray = _runSession.session()->printTray();
  for (int index = 0; index < tray.pages(); index++) {
    showPrintedPage(tray, index);
  }
}

void InterimMachine_iOS::showPrintedPage(const PrintTray& tray, int index) {
  PrintTrayView* view  = _cardView.printTrayView;
  UIImage*       sheet = PrintedPageImage::of(tray.page(index));
  onTheMainThread(^{
    [view addPage:sheet];
  });
}
