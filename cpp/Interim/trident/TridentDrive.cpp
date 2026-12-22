#include "TridentDrive.hpp"

#include "timing/AltoTiming.hpp"
#include "words/Octal.hpp"

#include <stddef.h>
#include <stdlib.h>


TridentDrive::TridentDrive(Scheduler* scheduler) :
  _scheduler(scheduler),
  _seekEnd(),
  _pack(NULL),
  _cylinder(0),
  _destinationCylinder(0),
  _seeking(false),
  _head(0),
  _deviceCheck(false),
  _headOverflow(false)
{
}

int TridentDrive::wordsOf(DiskRecord record) {
  if (record == DiskRecord::HEADER) {
    return HEADER_WORDS;
  }
  if (record == DiskRecord::LABEL) {
    return LABEL_WORDS;
  }
  return DATA_WORDS;
}

long long TridentDrive::seekNanoseconds(int tracks) {
  return TRACK_SEEK_NANOSECONDS + tracks * (FULL_STROKE_SEEK_NANOSECONDS - TRACK_SEEK_NANOSECONDS) / FULL_STROKE_TRACKS;
}

void TridentDrive::loadPack(DiskPack* pack) {
  _pack     = pack;
  _cylinder = 0;
  _head     = 0;
}

bool TridentDrive::isLoaded() const {
  return _pack != NULL;
}

bool TridentDrive::isNotOnline() const {
  return !isLoaded();
}

bool TridentDrive::isNotReady() const {
  return !isLoaded() || _seeking;
}

bool TridentDrive::hasDeviceCheck() const {
  return _deviceCheck;
}

bool TridentDrive::hasHeadOverflow() const {
  return _headOverflow;
}

int TridentDrive::cylinder() const {
  return _cylinder;
}

int TridentDrive::head() const {
  return _head;
}

void TridentDrive::setCylinder(int cylinder) {
  if (isNotReady()) {
    _deviceCheck = true;
    return;
  }
  seek(cylinder);
}

void TridentDrive::seek(int cylinder) {
  if (!isLoaded() || cylinder >= _pack->geometry().cylinders()) {
    _deviceCheck = true;
    return;
  }
  if (cylinder == _cylinder && !_seeking) {
    return;
  }
  _scheduler->reschedule(&_seekEnd, AltoTiming::schedulerNanoseconds(seekNanoseconds(abs(cylinder - _cylinder))));
  _destinationCylinder = cylinder;
  _seeking             = true;
}

void TridentDrive::endSeek() {
  _cylinder = _destinationCylinder;
  _seeking  = false;
}

void TridentDrive::setHead(int head) {
  if (!isLoaded()) {
    _deviceCheck = true;
    return;
  }
  if (head >= _pack->geometry().heads()) {
    _headOverflow = true;
    _deviceCheck  = true;
    return;
  }
  _head = head;
}

void TridentDrive::advanceHead() {
  setHead(_head + 1);
}

void TridentDrive::rezero() {
  _deviceCheck = false;
  _head        = 0;
  seek(0);
}

void TridentDrive::resetDeviceCheck() {
  _deviceCheck = false;
}

void TridentDrive::selectHead() {
  if (!isLoaded()) {
    _deviceCheck = true;
  }
}

void TridentDrive::resetHeadRegister() {
  _head = 0;
}

void TridentDrive::resetErrors() {
  _deviceCheck  = false;
  _headOverflow = false;
}

bool TridentDrive::startTransfer() {
  if (isNotReady()) {
    _deviceCheck = true;
  }
  return !isNotReady();
}

unsigned short TridentDrive::read(int sector, DiskRecord record, int word) const {
  return _pack->read(_cylinder, _head, sector, record, word);
}

void TridentDrive::write(int sector, DiskRecord record, int word, unsigned short value) {
  _pack->write(_cylinder, _head, sector, record, word, value);
}

void TridentDrive::connectEvents() {
  _seekEnd.connect(this);
}

void TridentDrive::registerEvents(int drive) {
  _scheduler->add("Trident drive " + Octal::text(drive) + " seek end", &_seekEnd);
}

void TridentDrive::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("cylinder", _cylinder);
  writer->writeInt("destinationCylinder", _destinationCylinder);
  writer->writeBool("seeking", _seeking);
  writer->writeInt("head", _head);
  writer->writeBool("deviceCheck", _deviceCheck);
  writer->writeBool("headOverflow", _headOverflow);
}

void TridentDrive::restoreFrom(SnapshotReader* reader) {
  _cylinder            = reader->readInt("cylinder", _cylinder);
  _destinationCylinder = reader->readInt("destinationCylinder", _destinationCylinder);
  _seeking             = reader->readBool("seeking", _seeking);
  _head                = reader->readInt("head", _head);
  _deviceCheck         = reader->readBool("deviceCheck", _deviceCheck);
  _headOverflow        = reader->readBool("headOverflow", _headOverflow);
}
