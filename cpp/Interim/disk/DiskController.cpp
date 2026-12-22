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
  _restore(false)
{
}

void DiskController::loadPack(DiskUnit unit, DiskPack* pack) {
  DiabloDrive* const changed = drive(unit);
  if (changed == _selectedDrive && changed->isLoaded()) {
    latchNOTRDY();
  }
  changed->loadPack(pack);
}

void DiskController::registerEvents() {
  _scheduler->add("disk sector pulse", &_sectorPulse);
  _scheduler->add("disk word time", &_wordTime);
  _scheduler->add("disk carry", &_carry);
  _scheduler->add("disk SECLATE", &_seclateTime);
  _scheduler->add("disk ready one-shot", &_readyOneShotEnd);
  _scheduler->add("disk drive 0 seek end", &_drive0SeekEnd);
  _scheduler->add("disk drive 1 seek end", &_drive1SeekEnd);
  _scheduler->add("disk STROBON", &_strobonTime);
  _scheduler->add("disk STSKENA", &_stskenaTime);
  _scheduler->add("disk WAKEKWDT'", &_wakekwdtTime);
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
  _kadr            = Word16::fromInt(bus & BUS_8_TO_13);
  _record          = 0;
  _syncWordWritten = false;
  _dataTransfer    = !C_14.isSetIn(bus);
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
  return ((_kadr & RECNO_0) != 0 ? NEXT_08 : 0) | ((_kadr & RECNO_1) != 0 ? NEXT_09 : 0);
}

void DiskController::increcno() {
  const unsigned short recno1 = (_kadr & RECNO_0) != 0 ? RECNO_1 : 0;
  const unsigned short recno0 = (_kadr & RECNO_1) != 0 ? 0 : RECNO_0;
  _kadr            = Word16::fromInt((Word16::shiftLeft(_kadr, RECORD_SHIFT) & A36_A37) | recno1 | recno0);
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
  seek(_sendadr && !_restore ? DiskAddress::fromRDA(_kdata).cylinder() : 0);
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
  if (_record < RECORDS) {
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
  writer->openSection("drive 0");
  _drive0.saveTo(writer);
  writer->closeSection();
  writer->openSection("drive 1");
  _drive1.saveTo(writer);
  writer->closeSection();
  writer->writeBool("selectsDrive1", _selectedDrive == &_drive1);
  writer->writeInt("sector", _sector);
  writer->writeInt("sectorWordTime", _sectorWordTime);
  writer->writeInt("wordTimesLeft", _wordTimesLeft);
  writer->writeWord("KSTAT", _kstat);
  writer->writeBool("SECLATE", _seclate);
  writer->writeBool("readyOneShot", _readyOneShot);
  writer->writeBool("XFEROFF", _xferoff);
  writer->writeBool("WDINHIB", _wdinhib);
  writer->writeBool("WFFO", _wffo);
  writer->writeBool("SENDADR", _sendadr);
  writer->writeBool("bitCounterEnabled", _bitCounterEnabled);
  writer->writeBool("WDINIT", _wdinit);
  writer->writeBool("WDDONE", _wddone);
  writer->writeBool("kdataLoaded", _kdataLoaded);
  writer->writeBool("syncWordWritten", _syncWordWritten);
  writer->writeWord("inputData", _inputData);
  writer->writeWord("KDATA", _kdata);
  writer->writeWord("KADR", _kadr);
  writer->writeInt("record", _record);
  writer->writeBool("dataTransfer", _dataTransfer);
  writer->writeBool("STROBON", _strobon);
  writer->writeBool("restore", _restore);
}

void DiskController::restoreFrom(SnapshotReader* reader) {
  reader->openSection("drive 0");
  _drive0.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("drive 1");
  _drive1.restoreFrom(reader);
  reader->closeSection();
  _selectedDrive     = reader->readBool("selectsDrive1", _selectedDrive == &_drive1) ? &_drive1 : &_drive0;
  _sector            = reader->readInt("sector", _sector);
  _sectorWordTime    = reader->readInt("sectorWordTime", _sectorWordTime);
  _wordTimesLeft     = reader->readInt("wordTimesLeft", _wordTimesLeft);
  _kstat             = reader->readWord("KSTAT", _kstat);
  _seclate           = reader->readBool("SECLATE", _seclate);
  _readyOneShot      = reader->readBool("readyOneShot", _readyOneShot);
  _xferoff           = reader->readBool("XFEROFF", _xferoff);
  _wdinhib           = reader->readBool("WDINHIB", _wdinhib);
  _wffo              = reader->readBool("WFFO", _wffo);
  _sendadr           = reader->readBool("SENDADR", _sendadr);
  _bitCounterEnabled = reader->readBool("bitCounterEnabled", _bitCounterEnabled);
  _wdinit            = reader->readBool("WDINIT", _wdinit);
  _wddone            = reader->readBool("WDDONE", _wddone);
  _kdataLoaded       = reader->readBool("kdataLoaded", _kdataLoaded);
  _syncWordWritten   = reader->readBool("syncWordWritten", _syncWordWritten);
  _inputData         = reader->readWord("inputData", _inputData);
  _kdata             = reader->readWord("KDATA", _kdata);
  _kadr              = reader->readWord("KADR", _kadr);
  _record            = reader->readInt("record", _record);
  _dataTransfer      = reader->readBool("dataTransfer", _dataTransfer);
  _strobon           = reader->readBool("STROBON", _strobon);
  _restore           = reader->readBool("restore", _restore);
}
