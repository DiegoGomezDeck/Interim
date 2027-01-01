#include "DoverEngine.hpp"

#include "words/Word16.hpp"

#include <stddef.h>
#include <stdexcept>
#include <string>


DoverEngine::DoverEngine() :
  _idle(),
  _coldStart(),
  _innerLoop(),
  _runout(),
  _noPageSink(),
  _pageSink(&_noPageSink),
  _page(NULL),
  _state(&_idle),
  _externalCommand1(0),
  _printMode(false),
  _scanLine(0),
  _sheetRequested(false),
  _countH(false),
  _runoutCycles(0),
  _videoOn(false),
  _cycleEnded(false),
  _cycleFedSheet(false)
{
  _states[0] = &_idle;
  _states[1] = &_coldStart;
  _states[2] = &_innerLoop;
  _states[3] = &_runout;
}

DoverEngine::~DoverEngine() {
  delete _page;
}

void DoverEngine::connect(PageSink* pageSink) {
  _pageSink = pageSink;
}

void DoverEngine::externalCommand1(int value) {
  if ((_externalCommand1 & PRINT_REQUEST) == 0 && (value & PRINT_REQUEST) != 0) {
    _state->printRequest(this);
  }
  _externalCommand1 = value;
}

bool DoverEngine::printMode() const {
  return _printMode;
}

void DoverEngine::coldStart() {
  holdPage();
  _printMode = true;
  _scanLine  = -BEFORE_CS5;
  _state     = &_coldStart;
}

void DoverEngine::requestSheet() {
  _sheetRequested = true;
}

bool DoverEngine::sheetRequested() const {
  return _sheetRequested;
}

void DoverEngine::innerLoop() {
  _state = &_innerLoop;
}

void DoverEngine::runout() {
  _state        = &_runout;
  _runoutCycles = 0;
}

void DoverEngine::gratuitousCycle() {
  _runoutCycles++;
  if (_runoutCycles == RUNOUT_CYCLES) {
    _printMode = false;
    _state     = &_idle;
  }
}

bool DoverEngine::scanLine() {
  if (!_printMode) {
    return false;
  }
  if (_scanLine >= COUNT_H_LINE && _state->feedsSheet()) {
    _countH = true;
  }
  _scanLine++;
  if (_scanLine == CYCLE_SCAN_LINES) {
    _scanLine      = 0;
    _countH        = false;
    _cycleEnded    = true;
    _cycleFedSheet = _state->feedsSheet();
    if (!_videoOn) {
      endSheet();
    }
    _state->endOfCycle(this);
    _sheetRequested = false;
  }
  return _scanLine == 0;
}

bool DoverEngine::feedsSheet() const {
  return _state->feedsSheet();
}

void DoverEngine::videoOn(int bitClock) {
  if (_printMode) {
    _videoOn = true;
    _page->setBitsPerInch(bitsPerInch(bitClock));
  }
}

int DoverEngine::bitsPerInch(int bitClock) const {
  const int bitsInTenths = BITS_PER_CLOCK * (CLOCK_BASE - bitClock) * TENTHS;
  return (2 * bitsInTenths + SCAN_TENTHS) / (2 * SCAN_TENTHS);
}

void DoverEngine::video(int scanLine, int word, unsigned short data) {
  if (_printMode) {
    _page->setWord(scanLine, word, data);
  }
}

void DoverEngine::videoOff() {
  _videoOn = false;
  if (_cycleEnded) {
    endSheet();
  }
}

void DoverEngine::endSheet() {
  if (_cycleFedSheet) {
    _pageSink->pagePrinted(*_page);
  }
  _page->clear();
  _cycleEnded = false;
}

unsigned short DoverEngine::statusWord(int word) const {
  if (word == SPECIAL_0_TO_15) {
    return Word16::fromInt((_countH ? COUNT_H : 0) | LS4 | LASER_ON | READY_TEMP);
  }
  if (word == SPECIAL_16_TO_31) {
    return Word16::fromInt(AC_MONITOR | LS24_AND_LS31);
  }
  return 0;
}

bool DoverEngine::holdsPage() const {
  return _page != NULL;
}

void DoverEngine::holdPage() {
  if (_page == NULL) {
    _page = new PrintedPage();
  }
}

void DoverEngine::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("state", stateNumber());
  writer->writeInt("externalCommand1", _externalCommand1);
  writer->writeBool("printMode", _printMode);
  writer->writeInt("scanLine", _scanLine);
  writer->writeBool("sheetRequested", _sheetRequested);
  writer->writeBool("countH", _countH);
  writer->writeInt("runoutCycles", _runoutCycles);
  writer->writeBool("videoOn", _videoOn);
  writer->writeBool("cycleEnded", _cycleEnded);
  writer->writeBool("cycleFedSheet", _cycleFedSheet);
  savePageTo(writer);
}

void DoverEngine::restoreFrom(SnapshotReader* reader) {
  _state            = stateNumbered(reader->readInt("state", stateNumber()));
  _externalCommand1 = reader->readInt("externalCommand1", _externalCommand1);
  _printMode        = reader->readBool("printMode", _printMode);
  _scanLine         = reader->readInt("scanLine", _scanLine);
  _sheetRequested   = reader->readBool("sheetRequested", _sheetRequested);
  _countH           = reader->readBool("countH", _countH);
  _runoutCycles     = reader->readInt("runoutCycles", _runoutCycles);
  _videoOn          = reader->readBool("videoOn", _videoOn);
  _cycleEnded       = reader->readBool("cycleEnded", _cycleEnded);
  _cycleFedSheet    = reader->readBool("cycleFedSheet", _cycleFedSheet);
  restorePageFrom(reader);
}

int DoverEngine::stateNumber() const {
  int number = 0;
  while (_states[number] != _state) {
    number++;
  }
  return number;
}

DoverEngineState* DoverEngine::stateNumbered(int number) const {
  if (number < 0 || number >= STATES) {
    throw std::logic_error("the snapshot has no state " + std::to_string(number) + " of a DoverEngine");
  }
  return _states[number];
}

void DoverEngine::savePageTo(SnapshotWriter* writer) const {
  writer->writeBool("holdsPage", holdsPage());
  if (holdsPage()) {
    writer->openSection("page");
    _page->saveTo(writer);
    writer->closeSection();
  }
}

void DoverEngine::restorePageFrom(SnapshotReader* reader) {
  if (reader->readBool("holdsPage", holdsPage())) {
    holdPage();
    reader->openSection("page");
    _page->restoreFrom(reader);
    reader->closeSection();
  } else {
    delete _page;
    _page = NULL;
  }
}
