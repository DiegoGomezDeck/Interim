#include "DiskController.hpp"

#include "disk/DiskAddress.hpp"
#include "words/Word16.hpp"

#include <stdexcept>
#include <stdlib.h>


const Word16Field DiskController::A_4_TO_12 = Word16Field( 3, 9);
const Word16Field DiskController::A_13      = Word16Field( 2, 1);
const Word16Field DiskController::A_14      = Word16Field( 1, 1);
const Word16Field DiskController::A_15      = Word16Field( 0, 1);
const Word16Field DiskController::C_8_TO_9  = Word16Field( 6, 2);
const Word16Field DiskController::C_14      = Word16Field( 1, 1);
const Word16Field DiskController::XFEROFF   = Word16Field(14, 1);
const Word16Field DiskController::WDINHIB   = Word16Field(13, 1);
const Word16Field DiskController::BCLKSRC   = Word16Field(12, 1);
const Word16Field DiskController::WFFO      = Word16Field(11, 1);
const Word16Field DiskController::SENDADR   = Word16Field(10, 1);

DiskController::DiskController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _sectorPulse(),
  _wordTime(),
  _seclateTime(),
  _seekStep(),
  _drive0(),
  _drive1(),
  _selectedDrive(&_drive0),
  _sector(0),
  _sectorWordTime(0),
  _kstat(0),
  _seclate(false),
  _seclateEnabled(false),
  _xferoff(true),
  _wdinhib(true),
  _bclksrc(false),
  _wffo(false),
  _sendadr(false),
  _bitCounterEnabled(false),
  _wdinit(false),
  _kdataLoaded(false),
  _syncWordWritten(false),
  _inputData(0),
  _kdata(0),
  _kadr(0),
  _record(0),
  _dataTransfer(false),
  _seeking(false),
  _restore(false),
  _destinationCylinder(0),
  _seekStepNanoseconds(0)
{
}

void DiskController::loadPack(DiskUnit unit, DiskPack* pack) {
  drive(unit)->loadPack(pack);
}

void DiskController::reset() {
  _sectorPulse.connect(this);
  _wordTime.connect(this);
  _seclateTime.connect(this);
  _seekStep.connect(this);
  setSTSKENA();
  _scheduler->schedule(&_sectorPulse, 0);
}

unsigned short DiskController::kstat() const {
  return Word16::fromInt(_kstat | S_4_TO_7);
}

unsigned short DiskController::kdata() const {
  return _inputData;
}

void DiskController::loadKDATA(unsigned short bus) {
  _kdata       = bus;
  _kdataLoaded = true;
}

void DiskController::loadKADR(unsigned short bus) {
  _kadr            = Word16::fromInt(bus & BUS_8_TO_14);
  _record          = 0;
  _syncWordWritten = false;
  _dataTransfer    = !C_14.isSetIn(_kadr);
  _selectedDrive   = drive(A_14.isSetIn(_kdata) ? DiskUnit::DP1 : DiskUnit::DP0);
  _selectedDrive->selectHead(A_13.extractFrom(_kdata));
  if (A_15.isSetIn(_kdata)) {
    _restore = true;
  }
}

void DiskController::loadKCOMM(unsigned short bus) {
  _xferoff           = XFEROFF.isSetIn(bus);
  _wdinhib           = WDINHIB.isSetIn(bus);
  _bclksrc           = BCLKSRC.isSetIn(bus);
  _wffo              = WFFO.isSetIn(bus);
  _sendadr           = SENDADR.isSetIn(bus);
  _bitCounterEnabled = _wffo;
  if (_wdinhib) {
    _wdinit = true;
  }
  if (_sendadr && A_14.isSetIn(_kdata)) {
    _seeking = false;
  }
}

void DiskController::clrstat() {
  clearKSTAT(ERROR_LATCHES);
  _seclate = false;
}

void DiskController::loadKSTAT(unsigned short bus) {
  const int busBits = (bus & S_12_14_15) | (~bus & CHSM);
  _kstat = Word16::fromInt((_kstat & ~S_12_14_15) | busBits);
}

bool DiskController::wdinit() const {
  return _wdinit;
}

void DiskController::blockKSEC() {
  _wakeups->removeWakeup(Task::KSEC);
}

void DiskController::blockKWD() {
  _wakeups->removeWakeup(Task::KWD);
  _wdinit = false;
}

bool DiskController::xfrdat() const {
  return _dataTransfer;
}

int DiskController::rwc() const {
  const int action = C_8_TO_9.extractFrom(_kadr);
  if (action == READ_ACTION) {
    return RWC_READ;
  }
  return action == CHECK_ACTION ? RWC_CHECK : RWC_WRITE;
}

int DiskController::recno() const {
  switch (_record) {
    case 0:
      return 0;
    case 1:
      return 2;
    case 2:
      return 3;
    default:
      return 1;
  }
}

void DiskController::increcno() {
  if (_record == LAST_RECORD) {
    throw std::logic_error("INCRECNO past the last record");
  }
  _kadr = Word16::shiftLeft(_kadr, RECORD_SHIFT);
  _record++;
  _syncWordWritten = false;
}

bool DiskController::swrnrdy() const {
  return !isReady();
}

bool DiskController::nfer() const {
  return (_kstat & FATAL_ERRORS) == 0 && isReady();
}

bool DiskController::isReady() const {
  return _selectedDrive->isLoaded() && !_seeking;
}

void DiskController::strobe() {
  if (!_sendadr) {
    throw std::logic_error("STROBE without SENDADR");
  }
  seek(_restore ? 0 : A_4_TO_12.extractFrom(_kdata));
}

bool DiskController::isWrite() const {
  return rwc() == RWC_WRITE;
}

void DiskController::seek(int cylinder) {
  if (!canSeek(cylinder)) {
    setKSTAT(SEEKFAIL);
    _seeking = false;
    return;
  }
  clearKSTAT(SEEKFAIL);
  if (cylinder == _selectedDrive->cylinder()) {
    return;
  }
  setKSTAT(SEEK);
  _destinationCylinder = cylinder;
  _seeking             = true;
  _seekStepNanoseconds = SEEK_NANOSECONDS / (abs(cylinder - _selectedDrive->cylinder()) + 1);
  _scheduler->schedule(&_seekStep, _seekStepNanoseconds);
}

bool DiskController::canSeek(int cylinder) const {
  return _selectedDrive->isLoaded() && cylinder < _selectedDrive->cylinders();
}

bool DiskController::strobon() const {
  return (_kstat & SEEK) != 0;
}

void DiskController::seekStep(long long skew) {
  _selectedDrive->stepTowards(_destinationCylinder);
  if (_selectedDrive->cylinder() == _destinationCylinder) {
    clearKSTAT(SEEK);
    _seeking = false;
    _restore = false;
    return;
  }
  _scheduler->schedule(&_seekStep, _seekStepNanoseconds - skew);
}

void DiskController::disableSeclate() {
  _seclateEnabled = false;
}

void DiskController::sectorPulse(long long skew) {
  nextSector();
  if (strobon()) {
    _scheduler->schedule(&_sectorPulse, SECTOR_NANOSECONDS - skew);
    return;
  }
  setSTSKENA();
  _seclate        = false;
  _seclateEnabled = true;
  clearKSTAT(DATALATE);
  _scheduler->schedule(&_wordTime, WORD_NANOSECONDS);
  _scheduler->schedule(&_seclateTime, SECLATE_NANOSECONDS);
}

void DiskController::setSTSKENA() {
  _wakeups->assertWakeup(Task::KSEC);
}

void DiskController::nextSector() {
  _sector          = (_sector + 1) % DiskAddress::TRACK_SECTORS;
  _kstat           = Word16::fromInt((_kstat & ~SECTOR_BITS) | (_sector << SECTOR_SHIFT));
  _sectorWordTime  = 0;
  _syncWordWritten = false;
  _inputData       = 0;
  if (_selectedDrive->isLoaded()) {
    clearKSTAT(NOTRDY);
  } else {
    setKSTAT(NOTRDY);
  }
  _selectedDrive->selectSector(_sector);
}

void DiskController::wordTime(long long skew) {
  spinDisk();
  _sectorWordTime++;
  if (_sectorWordTime < DiabloDrive::WORD_TIMES) {
    _scheduler->schedule(&_wordTime, WORD_NANOSECONDS - skew);
  } else {
    _scheduler->schedule(&_sectorPulse, skew);
  }
}

DiabloDrive* DiskController::drive(DiskUnit unit) {
  return unit == DiskUnit::DP0 ? &_drive0 : &_drive1;
}

void DiskController::spinDisk() {
  const unsigned short word   = _selectedDrive->read(_sectorWordTime);
  bool                 wakeup = !_seclate && !_wdinhib && !_bclksrc;
  if (!_seclate && (_wffo || _bitCounterEnabled)) {
    if (!_xferoff && isWrite()) {
      writeWord();
    } else if (!_xferoff) {
      _inputData = word;
    }
    wakeup = wakeup || !_wdinhib;
  }
  if (!isWrite() && !_wffo && word == SYNC_WORD) {
    _bitCounterEnabled = true;
  } else if (isWrite() && _wffo && _kdata == SYNC_WORD && !_syncWordWritten) {
    startRecordWrite();
  }
  if (wakeup) {
    _wakeups->assertWakeup(Task::KWD);
  }
}

void DiskController::writeWord() {
  if (_kdataLoaded) {
    _inputData   = _kdata;
    _kdataLoaded = false;
  }
  if (_syncWordWritten) {
    _selectedDrive->write(_sectorWordTime, _kdata);
  }
}

void DiskController::startRecordWrite() {
  _syncWordWritten = true;
  _sectorWordTime  = recordSyncWordTime();
}

int DiskController::recordSyncWordTime() const {
  switch (_record) {
    case 0:
      return DiabloDrive::HEADER_SYNC;
    case 1:
      return DiabloDrive::LABEL_SYNC;
    case 2:
      return DiabloDrive::DATA_SYNC;
    default:
      return _sectorWordTime;
  }
}

void DiskController::seclate() {
  if (_seclateEnabled) {
    _seclate = true;
    setKSTAT(DATALATE);
  }
}

void DiskController::setKSTAT(unsigned short bits) {
  _kstat = Word16::fromInt(_kstat | bits);
}

void DiskController::clearKSTAT(unsigned short bits) {
  _kstat = Word16::fromInt(_kstat & ~bits);
}
