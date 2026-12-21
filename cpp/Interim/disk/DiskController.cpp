#include "DiskController.hpp"

#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"
#include "words/Conversions.hpp"
#include "words/Word16.hpp"

#include <stdlib.h>


const Word16Field DiskController::A_14     = Word16Field( 1, 1);
const Word16Field DiskController::A_15     = Word16Field( 0, 1);
const Word16Field DiskController::C_8_TO_9 = Word16Field( 6, 2);
const Word16Field DiskController::C_14     = Word16Field( 1, 1);
const Word16Field DiskController::XFEROFF  = Word16Field(14, 1);
const Word16Field DiskController::WDINHIB  = Word16Field(13, 1);
const Word16Field DiskController::WFFO     = Word16Field(11, 1);
const Word16Field DiskController::SENDADR  = Word16Field(10, 1);

DiskController::DiskController(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _sectorPulse(),
  _wordTime(),
  _carry(),
  _seclateTime(),
  _readyOneShotEnd(),
  _drive0SeekEnd(),
  _drive1SeekEnd(),
  _strobonTime(),
  _stskenaTime(),
  _wakekwdtTime(),
  _drive0(),
  _drive1(),
  _selectedDrive(&_drive0),
  _sector(0),
  _sectorWordTime(0),
  _wordTimesLeft(0),
  _kstat(0),
  _seclate(false),
  _readyOneShot(false),
  _xferoff(true),
  _wdinhib(true),
  _wffo(false),
  _sendadr(false),
  _bitCounterEnabled(false),
  _wdinit(false),
  _wddone(false),
  _kdataLoaded(false),
  _syncWordWritten(false),
  _inputData(0),
  _kdata(0),
  _kadr(0),
  _record(0),
  _dataTransfer(false),
  _strobon(false),
  _restore(false),
  _fault()
{
}

void DiskController::loadPack(DiskUnit unit, DiskPack* pack) {
  DiabloDrive* const changed = drive(unit);
  if (changed == _selectedDrive && changed->isLoaded()) {
    latchNOTRDY();
  }
  changed->loadPack(pack);
}

void DiskController::addEventsTo(ScheduledEvents* events) {
  events->add(&_sectorPulse);
  events->add(&_wordTime);
  events->add(&_carry);
  events->add(&_seclateTime);
  events->add(&_readyOneShotEnd);
  events->add(&_drive0SeekEnd);
  events->add(&_drive1SeekEnd);
  events->add(&_strobonTime);
  events->add(&_stskenaTime);
  events->add(&_wakekwdtTime);
}

void DiskController::reset() {
  _sectorPulse.connect(this);
  _wordTime.connect(this);
  _carry.connect(this);
  _seclateTime.connect(this);
  _readyOneShotEnd.connect(this);
  _drive0SeekEnd.connect(this, DiskUnit::DP0);
  _drive1SeekEnd.connect(this, DiskUnit::DP1);
  _strobonTime.connect(this);
  _stskenaTime.connect(this);
  _wakekwdtTime.connect(this);
  setSTSKENA();
  sampleREADY();
  _scheduler->schedule(&_sectorPulse, 0);
}

unsigned short DiskController::kstat() const {
  return Word16::fromInt(_kstat | S_4_TO_7 | (_selectedDrive->isSeeking() ? SEEK : 0));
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
  _selectedDrive->selectHead(DiskAddress::fromRDA(_kdata).head());
  _restore         = A_15.isSetIn(_kdata);
  sampleREADY();
}

void DiskController::loadKCOMM(unsigned short bus) {
  const bool wasInhibited = _wdinhib;

  _xferoff           = XFEROFF.isSetIn(bus);
  _wdinhib           = WDINHIB.isSetIn(bus);
  _wffo              = WFFO.isSetIn(bus);
  _sendadr           = SENDADR.isSetIn(bus);
  _bitCounterEnabled = _wffo;
  if (_wdinhib) {
    _wdinit = true;
    _wakeups->removeWakeup(Task::KWD);
  } else if (wasInhibited && _wddone) {
    _scheduler->reschedule(&_wakekwdtTime, WDALLOW_NANOSECONDS);
  }
}

void DiskController::clrstat() {
  clearKSTAT(ERROR_LATCHES);
  _seclate = false;
  triggerReadyOneShot();
  sampleREADY();
}

void DiskController::sampleREADY() {
  if (!_selectedDrive->isLoaded()) {
    latchNOTRDY();
  }
}

void DiskController::latchNOTRDY() {
  setKSTAT(NOTRDY);
  errwake();
}

void DiskController::triggerReadyOneShot() {
  _readyOneShot = !_selectedDrive->isLoaded();
  if (_readyOneShot) {
    _scheduler->reschedule(&_readyOneShotEnd, AltoTiming::clockTime(READY_NANOSECONDS));
  }
}

void DiskController::endReadyOneShot() {
  _readyOneShot = false;
  errwake();
}

void DiskController::errwake() {
  if (!_readyOneShot && (_kstat & NOTRDY) != 0) {
    setSTSKENA();
  }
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
  errwake();
}

void DiskController::blockKWD() {
  _wakeups->removeWakeup(Task::KWD);
  if (!_wdinhib) {
    _wdinit = false;
  }
}

void DiskController::stopKSYSCLK() {
  _scheduler->postpone(&_stskenaTime, AltoTiming::CYCLE_NANOSECONDS);
  _scheduler->postpone(&_wakekwdtTime, AltoTiming::CYCLE_NANOSECONDS);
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
    _fault = "INCRECNO past the last record";
    return;
  }
  _kadr = Word16::shiftLeft(_kadr, RECORD_SHIFT);
  _record++;
  _syncWordWritten = false;
}

bool DiskController::swrnrdy() const {
  return !isReady();
}

bool DiskController::nfer() const {
  return (_kstat & FATAL_ERRORS) == 0 && _selectedDrive->isLoaded();
}

bool DiskController::isReady() const {
  return _selectedDrive->isLoaded() && !_selectedDrive->isSeeking();
}

long long DiskController::wordNanoseconds() const {
  return _selectedDrive->model().wordNanoseconds();
}

long long DiskController::carryNanoseconds() const {
  return wordNanoseconds() - wordNanoseconds() / WORD_BITS;
}

void DiskController::strobe() {
  if (!_sendadr) {
    _fault = "STROBE without SENDADR";
    return;
  }
  seek(_restore ? 0 : DiskAddress::fromRDA(_kdata).cylinder());
}

bool DiskController::hasFault() const {
  return !_fault.empty();
}

const std::string& DiskController::fault() const {
  return _fault;
}

bool DiskController::isWrite() const {
  return rwc() == RWC_WRITE;
}

bool DiskController::isBitCounting() const {
  return _wffo || _bitCounterEnabled;
}

void DiskController::seek(int cylinder) {
  if (!_selectedDrive->isLoaded()) {
    setKSTAT(SEEKFAIL);
    holdStrobon(TIMEOUT_NANOSECONDS);
    return;
  }
  holdStrobon(ADDRACK_NANOSECONDS);
  if (cylinder >= _selectedDrive->model().cylinders()) {
    setKSTAT(SEEKFAIL);
    return;
  }
  if (cylinder == _selectedDrive->cylinder()) {
    return;
  }
  _scheduler->schedule(seekEndOf(_selectedDrive), AltoTiming::clockTime(DiabloDrive::seekNanoseconds(abs(cylinder - _selectedDrive->cylinder()))));
  _selectedDrive->startSeek(cylinder);
}

void DiskController::holdStrobon(long long nanoseconds) {
  _strobon = true;
  _scheduler->reschedule(&_strobonTime, AltoTiming::clockTime(nanoseconds));
}

bool DiskController::strobon() const {
  return _strobon;
}

void DiskController::endStrobe() {
  _strobon = false;
}

void DiskController::endSeek(DiskUnit unit) {
  drive(unit)->endSeek();
  _restore = false;
}

void DiskController::sectorPulse(long long skew) {
  nextSector();
  _scheduler->schedule(&_sectorPulse, AltoTiming::clockTime(_selectedDrive->model().sectorNanoseconds()) - skew);
  if (_selectedDrive->isLoaded()) {
    _scheduler->reschedule(&_stskenaTime, STSKENA_NANOSECONDS);
    _seclate = false;
    _scheduler->schedule(&_seclateTime, AltoTiming::clockTime(SECLATE_NANOSECONDS) - skew);
    return;
  }
  startWordTimes(0, skew);
}

void DiskController::startWordTimes(long long sinceSectorPulse, long long skew) {
  _sectorWordTime = Conversions::lowIntOf(sinceSectorPulse / wordNanoseconds());
  _wordTimesLeft  = Conversions::lowIntOf((_selectedDrive->model().sectorNanoseconds() - sinceSectorPulse) / wordNanoseconds());
  _scheduler->reschedule(&_wordTime, AltoTiming::clockTime(wordNanoseconds()) - skew);
}

void DiskController::clockSTSKENA() {
  setSTSKENA();
}

void DiskController::clockWAKEKWDT() {
  _wddone = _wdinhib;
  if (!_wdinhib) {
    _wakeups->assertWakeup(Task::KWD);
  }
}

void DiskController::setSTSKENA() {
  _wakeups->assertWakeup(Task::KSEC);
}

void DiskController::nextSector() {
  _sector          = (_sector + 1) % DiskAddress::TRACK_SECTORS;
  _kstat           = Word16::fromInt((_kstat & ~SECTOR_BITS) | (_sector << SECTOR_SHIFT));
  _syncWordWritten = false;
  _selectedDrive->selectSector(_sector);
}

void DiskController::wordTime(long long skew) {
  spinDisk();
  _sectorWordTime++;
  _wordTimesLeft--;
  if (_wordTimesLeft > 0) {
    _scheduler->schedule(&_wordTime, AltoTiming::clockTime(wordNanoseconds()) - skew);
    _scheduler->schedule(&_carry, AltoTiming::clockTime(carryNanoseconds()) - skew);
  }
}

DiabloDrive* DiskController::drive(DiskUnit unit) {
  return unit == DiskUnit::DP0 ? &_drive0 : &_drive1;
}

DiskSeekEnd* DiskController::seekEndOf(const DiabloDrive* seekingDrive) {
  return seekingDrive == &_drive0 ? &_drive0SeekEnd : &_drive1SeekEnd;
}

void DiskController::spinDisk() {
  const bool wordDone = isBitCounting();
  if (rwGates()) {
    transferWord();
  }
  if (wordDone && _wdinhib) {
    _wddone = true;
  } else if (wordDone) {
    _scheduler->reschedule(&_wakekwdtTime, WAKEKWD_NANOSECONDS);
  }
}

bool DiskController::rwGates() const {
  return !stskena() && (_kstat & FATAL_ERRORS) == 0;
}

void DiskController::transferWord() {
  const unsigned short word = _selectedDrive->read(_sectorWordTime);
  if (!_seclate && isBitCounting()) {
    if (!_xferoff && isWrite()) {
      writeWord();
    } else if (!_xferoff) {
      _inputData = word;
    }
  }
  if (!isWrite() && !_wffo && word == SYNC_WORD) {
    _bitCounterEnabled = true;
  } else if (isWrite() && _wffo && _kdata == SYNC_WORD && !_syncWordWritten) {
    startRecordWrite();
  }
}

void DiskController::writeWord() {
  if (_kdataLoaded) {
    _inputData   = _kdata;
    _kdataLoaded = false;
  }
  if (_syncWordWritten) {
    _selectedDrive->write(outgoingWordTime(), _kdata);
  }
}

void DiskController::startRecordWrite() {
  _syncWordWritten = true;
  if (_record != LAST_RECORD) {
    _selectedDrive->startRecord((DiskRecord) _record, outgoingWordTime());
  }
}

int DiskController::outgoingWordTime() const {
  return _sectorWordTime + 1;
}

void DiskController::carry() {
  if (wdtskena()) {
    setKSTAT(DATALATE);
  }
}

bool DiskController::stskena() const {
  return _wakeups->hasWakeup(Task::KSEC);
}

bool DiskController::wdtskena() const {
  return !_wdinhib && _wakeups->hasWakeup(Task::KWD);
}

void DiskController::seclate(long long skew) {
  startWordTimes(SECLATE_NANOSECONDS, skew);
  if (stskena()) {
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

void DiskController::saveTo(SnapshotWriter* writer) const {
  _drive0.saveTo(writer);
  _drive1.saveTo(writer);
  writer->writeBool(_selectedDrive == &_drive1);
  writer->writeInt(_sector);
  writer->writeInt(_sectorWordTime);
  writer->writeInt(_wordTimesLeft);
  writer->writeWord(_kstat);
  writer->writeBool(_seclate);
  writer->writeBool(_readyOneShot);
  writer->writeBool(_xferoff);
  writer->writeBool(_wdinhib);
  writer->writeBool(_wffo);
  writer->writeBool(_sendadr);
  writer->writeBool(_bitCounterEnabled);
  writer->writeBool(_wdinit);
  writer->writeBool(_wddone);
  writer->writeBool(_kdataLoaded);
  writer->writeBool(_syncWordWritten);
  writer->writeWord(_inputData);
  writer->writeWord(_kdata);
  writer->writeWord(_kadr);
  writer->writeInt(_record);
  writer->writeBool(_dataTransfer);
  writer->writeBool(_strobon);
  writer->writeBool(_restore);
  writer->writeText(_fault);
}

void DiskController::restoreFrom(SnapshotReader* reader) {
  _drive0.restoreFrom(reader);
  _drive1.restoreFrom(reader);
  _selectedDrive     = reader->readBool() ? &_drive1 : &_drive0;
  _sector            = reader->readInt();
  _sectorWordTime    = reader->readInt();
  _wordTimesLeft     = reader->readInt();
  _kstat             = reader->readWord();
  _seclate           = reader->readBool();
  _readyOneShot      = reader->readBool();
  _xferoff           = reader->readBool();
  _wdinhib           = reader->readBool();
  _wffo              = reader->readBool();
  _sendadr           = reader->readBool();
  _bitCounterEnabled = reader->readBool();
  _wdinit            = reader->readBool();
  _wddone            = reader->readBool();
  _kdataLoaded       = reader->readBool();
  _syncWordWritten   = reader->readBool();
  _inputData         = reader->readWord();
  _kdata             = reader->readWord();
  _kadr              = reader->readWord();
  _record            = reader->readInt();
  _dataTransfer      = reader->readBool();
  _strobon           = reader->readBool();
  _restore           = reader->readBool();
  _fault             = reader->readText();
}
