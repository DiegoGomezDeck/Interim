#import "InterimMachine_iOS.hpp"

#import "AltoCardView.h"
#import "AltoScreenView.h"
#import "AltoTitleView.h"
#import "InfoView.h"
#import "PrintTrayView.h"
#import "PrintedPageImage.hpp"

#include "activity/ActivityText.hpp"
#include "panels/InfoLine.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/PrintTray.hpp"

#include <mutex>
#include <vector>


static const int ANY_FREE_PORT = 0;

InterimMachine_iOS::InterimMachine_iOS(const std::string& promFolder, const Room& room, int machine, const RoomStart& start, MillisClock* clock, RoomLock* lock) :
  _run(room.machine(machine).run()),
  _label(room.machine(machine).label()),
  _clock(clock),
  _proms(promFolder),
  _peerCable(peerCableFor(_run, &_peerCableLog)),
  _bonjourPeers(bonjourPeersOf(_peerCable.get())),
  _runSession(start.sessionOf(room, machine, &_proms, this)),
  _screenView([[AltoScreenView alloc] initWithScreen:_runSession.session()->screen()]),
  _titleView([[AltoTitleView alloc] initWithLabel:[NSString stringWithUTF8String:_label.c_str()]]),
  _cardView([[AltoCardView alloc] initWithLabel:[NSString stringWithUTF8String:_label.c_str()] run:_run]),
  _printTrayView(printTrayViewFor(_run)),
  _frameOnItsWay(std::make_shared<std::atomic<bool>>(false))
{
  if (_peerCable != nullptr) {
    _runSession.session()->plugIntoCable(_peerCable.get());
  }
  if (_run.printsOnDover()) {
    providePrintedSheets(lock);
  }
  if (isOff()) {
    showingItsPower()();
  }
}

PrintTrayView* InterimMachine_iOS::printTrayViewFor(const Run& run) {
  if (!run.printsOnDover()) {
    return nil;
  }
  NSString* name = [NSString stringWithUTF8String:run.file().c_str()];
  return [[PrintTrayView alloc] initWithPDFName:[name.stringByDeletingPathExtension stringByAppendingPathExtension:@"pdf"]];
}

void InterimMachine_iOS::providePrintedSheets(RoomLock* lock) {
  const PrintTray* tray = &_runSession.session()->printTray();
  _printTrayView.pdfProvider = ^NSData* {
    const std::lock_guard<RoomLock>  locked(*lock);
    const std::vector<unsigned char> pdf = PrintedPagesPDF::encode(tray->sheets());
    return [NSData dataWithBytes:pdf.data() length:pdf.size()];
  };
  _printTrayView.sheetProvider = ^UIImage*(NSUInteger page) {
    const std::lock_guard<RoomLock> locked(*lock);
    return PrintedPageImage::of(tray->page((int) page));
  };
}

std::unique_ptr<PeerCable> InterimMachine_iOS::peerCableFor(const Run& run, CableObserver* observer) {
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

void InterimMachine_iOS::onTheMainThread(dispatch_block_t show) {
  if (NSThread.isMainThread) {
    show();
  } else {
    dispatch_async(dispatch_get_main_queue(), show);
  }
}

void InterimMachine_iOS::step() {
  _runSession.session()->step();
}

bool InterimMachine_iOS::isHalted() const {
  return _runSession.session()->isHalted();
}

bool InterimMachine_iOS::isOff() const {
  return _runSession.session()->isOff();
}

void InterimMachine_iOS::powerOff() {
  _runSession.session()->powerOff();
  dispatch_async(dispatch_get_main_queue(), showingItsPower());
}

void InterimMachine_iOS::powerOn() {
  _runSession.session()->powerOn();
  dispatch_async(dispatch_get_main_queue(), showingItsPower());
}

dispatch_block_t InterimMachine_iOS::showingItsPower() const {
  AltoScreenView* screen = _screenView;
  AltoTitleView*  title  = _titleView;
  AltoCardView*   card   = _cardView;
  UIImage*        frame  = [screen paintFrame];
  const BOOL      on     = !isOff();
  return ^{
    [screen showPaintedFrame:frame];
    [screen showPower:on];
    [title clearSpeed];
    [card showPower:on];
  };
}

CycledMachine* InterimMachine_iOS::cycledMachine() {
  return _runSession.session();
}

const Run& InterimMachine_iOS::run() const {
  return _run;
}

const std::string& InterimMachine_iOS::label() const {
  return _label;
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

PrintTrayView* InterimMachine_iOS::printTrayView() const {
  return _printTrayView;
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

MachineSnapshot InterimMachine_iOS::snapshot() const {
  return _runSession.snapshot();
}

PacedInput* InterimMachine_iOS::input() {
  return _runSession.session()->input();
}

HostPointer* InterimMachine_iOS::pointer() {
  return _runSession.session()->pointer();
}

void InterimMachine_iOS::connectAudioSink(AudioSink* sink) {
  _runSession.session()->connectAudioSink(sink);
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
  InfoView*      view     = _cardView.infoView;
  const Speed    measured = speed;
  _roomLog.ran(_label, speed);
  onTheMainThread(^{
    [title showSpeed:measured];
    [view showSpeed:measured];
  });
}

void InterimMachine_iOS::showActivity(const AltoHardwareActivity& activity, bool halted) {
  InfoView*                   view  = _cardView.infoView;
  const std::vector<InfoLine> lines = ActivityText::of(activity, halted);
  onTheMainThread(^{
    [view showActivity:lines];
  });
}

void InterimMachine_iOS::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  InfoView*         view = _cardView.infoView;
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
