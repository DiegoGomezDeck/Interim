#include "DoverEngine.hpp"

#include "words/Word16.hpp"


DoverEngine::DoverEngine() :
  _idle(),
  _coldStart(),
  _innerLoop(),
  _runout(),
  _noPageSink(),
  _pageSink(&_noPageSink),
  _page(new PrintedPage()),
  _state(&_idle),
  _externalCommand1(0),
  _printMode(false),
  _scanLine(0),
  _sheetRequested(false),
  _countH(false),
  _runoutCycles(0)
{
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
  if (_scanLine >= COUNT_H_LINE && _state->feedsSheet()) {
    _countH = true;
  }
  _scanLine++;
  if (_scanLine == CYCLE_SCAN_LINES) {
    _scanLine = 0;
    _countH   = false;
    if (_state->feedsSheet()) {
      _pageSink->pagePrinted(*_page);
    }
    _page->clear();
    _state->endOfCycle(this);
    _sheetRequested = false;
  }
  return _scanLine == 0;
}

void DoverEngine::video(int scanLine, int word, unsigned short data) {
  _page->setWord(scanLine, word, data);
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
