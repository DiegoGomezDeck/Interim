#import "InterimMachine_iOS.hpp"

#import "AltoScreenView.h"
#import "InfoView.h"
#import "PrintTrayView.h"
#import "PrintedPageImage.hpp"

#include "activity/ActivityText.hpp"
#include "panels/InfoLine.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/PrintTray.hpp"
#include "session/SystemName.hpp"

#include <mutex>
#include <vector>


static const int ANY_FREE_PORT = 0;

InterimMachine_iOS::InterimMachine_iOS(const std::string& promFolder, const Run& run, const std::string& restricted, HostClock* clock, RoomLock* lock) :
  _run(run),
  _clock(clock),
  _proms(promFolder),
  _pack0(packAt(run.drive0In(restricted))),
  _pack1(packAt(run.drive1In(restricted))),
  _tridentPacks(run.tridentsIn(restricted)),
  _peerCable(peerCableFor(run, &_peerCableLog)),
  _bonjourPeers(bonjourPeersOf(_peerCable.get())),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _panelInfoView([[InfoView alloc] initWithRun:run]),
  _printTrayView(printTrayViewFor(run)),
  _frameOnItsWay(std::make_shared<std::atomic<bool>>(false))
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  if (run.hasTridentBoard()) {
    connectTrident();
  }
  if (_peerCable != nullptr) {
    _session.plugIntoCable(_peerCable.get());
  }
  if (run.printsOnDover()) {
    connectDover(lock);
  }
}

PrintTrayView* InterimMachine_iOS::printTrayViewFor(const Run& run) {
  if (!run.printsOnDover()) {
    return nil;
  }
  NSString* name = [NSString stringWithUTF8String:run.file().c_str()];
  return [[PrintTrayView alloc] initWithPDFName:[name.stringByDeletingPathExtension stringByAppendingPathExtension:@"pdf"]];
}

void InterimMachine_iOS::connectDover(RoomLock* lock) {
  const PrintTray* tray = &_session.printTray();
  _session.connectDover();
  _printTrayView.pdfProvider = ^NSData* {
    const std::lock_guard<RoomLock>  locked(*lock);
    const std::vector<unsigned char> pdf = PrintedPagesPDF::encode(tray->sheets());
    return [NSData dataWithBytes:pdf.data() length:pdf.size()];
  };
}

std::unique_ptr<DiskPackFile> InterimMachine_iOS::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

std::unique_ptr<PeerCable> InterimMachine_iOS::peerCableFor(const Run& run, PeerCableObserver* observer) {
  if (!run.isOnUDPCable()) {
    return nullptr;
  }
  std::unique_ptr<PeerCable> cable = std::make_unique<PeerCable>(ANY_FREE_PORT);
  cable->registerObserver(observer);
  return cable;
}

std::unique_ptr<BonjourPeers_iOS> InterimMachine_iOS::bonjourPeersOf(PeerCable* cable) {
  return cable != nullptr ? std::make_unique<BonjourPeers_iOS>(cable) : nullptr;
}

void InterimMachine_iOS::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != nullptr) {
    _session.loadPack(unit, pack);
  }
}

void InterimMachine_iOS::connectTrident() {
  _session.connectTrident();
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != nullptr) {
      _session.loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
}

void InterimMachine_iOS::onTheMainThread(dispatch_block_t show) {
  if (NSThread.isMainThread) {
    show();
  } else {
    dispatch_async(dispatch_get_main_queue(), show);
  }
}

void InterimMachine_iOS::step() {
  _session.step();
}

bool InterimMachine_iOS::isHalted() const {
  return _session.isHalted();
}

CycledMachine* InterimMachine_iOS::cycledMachine() {
  return &_session;
}

const Run& InterimMachine_iOS::run() const {
  return _run;
}

AltoScreenView* InterimMachine_iOS::screenView() const {
  return _screenView;
}

InfoView* InterimMachine_iOS::panelInfoView() const {
  return _panelInfoView;
}

PrintTrayView* InterimMachine_iOS::printTrayView() const {
  return _printTrayView;
}

const AltoScreen* InterimMachine_iOS::screen() const {
  return _session.screen();
}

const PeerCable* InterimMachine_iOS::peerCable() const {
  return _peerCable.get();
}

long long InterimMachine_iOS::cycles() const {
  return _session.cycles();
}

PacedInput* InterimMachine_iOS::input() {
  return _session.input();
}

HostPointer* InterimMachine_iOS::pointer() {
  return _session.pointer();
}

void InterimMachine_iOS::connectAudioSink(AudioSink* sink) {
  _session.connectAudioSink(sink);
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
  InfoView*   view     = _panelInfoView;
  const Speed measured = speed;
  onTheMainThread(^{
    [view showSpeed:measured];
  });
}

void InterimMachine_iOS::showActivity(const AltoHardwareActivity& activity, bool halted) {
  InfoView*                   view  = _panelInfoView;
  const std::vector<InfoLine> lines = ActivityText::of(activity, halted);
  onTheMainThread(^{
    [view showActivity:lines];
  });
}

void InterimMachine_iOS::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  InfoView*         view = _panelInfoView;
  const std::string why  = reason;
  onTheMainThread(^{
    [view showHalt:why atCycle:cycles];
  });
}

void InterimMachine_iOS::pagePrinted(const PrintTray& tray) {
  PrintTrayView* view  = _printTrayView;
  UIImage*       sheet = PrintedPageImage::of(tray.page(tray.pages() - 1));
  onTheMainThread(^{
    [view addPage:sheet];
  });
}
