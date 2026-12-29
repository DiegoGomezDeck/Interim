#include "DiabloDrive.hpp"

#include "words/Word16.hpp"

#include <stddef.h>


DiabloDrive::DiabloDrive() :
  _model(&DiabloModel::MODEL_31),
  _pack(NULL),
  _cylinders(0),
  _cylinder(0),
  _destinationCylinder(0),
  _seeking(false),
  _head(0),
  _sector(0),
  _modified(false)
{
  for (int record = 0; record < RECORDS; record++) {
    _syncWordTimes[record] = syncWordTime((DiskRecord) record);
  }
  clearWords();
}

int DiabloDrive::syncWordTime(DiskRecord record) {
  if (record == DiskRecord::HEADER) {
    return HEADER_SYNC;
  }
  if (record == DiskRecord::LABEL) {
    return LABEL_SYNC;
  }
  return DATA_SYNC;
}

int DiabloDrive::wordsOf(DiskRecord record) {
  if (record == DiskRecord::HEADER) {
    return HEADER_WORDS;
  }
  if (record == DiskRecord::LABEL) {
    return LABEL_WORDS;
  }
  return DATA_WORDS;
}

long long DiabloDrive::seekNanoseconds(int tracks) {
  return SEEK_SETTLING_NANOSECONDS + squareRoot(SEEK_NANOSECONDS_PER_ROOT_TRACK * SEEK_NANOSECONDS_PER_ROOT_TRACK * tracks);
}

long long DiabloDrive::squareRoot(long long number) {
  long long root = number;
  long long next = (root + 1) / 2;
  while (next < root) {
    root = next;
    next = (root + number / root) / 2;
  }
  return root;
}

void DiabloDrive::loadPack(DiskPack* pack) {
  commitSector();
  _pack      = pack;
  _cylinders = cylindersOf(pack);
  _model     = modelOf(_cylinders);
  _cylinder  = 0;
  _head      = 0;
  _sector    = 0;
  loadSector();
}

bool DiabloDrive::isLoaded() const {
  return _pack != NULL;
}

int DiabloDrive::cylinders() const {
  return _cylinders;
}

bool DiabloDrive::isOnPack() const {
  return _cylinder < _cylinders;
}

const DiabloModel* DiabloDrive::modelOf(int cylinders) {
  return cylinders > DiabloModel::MODEL_31.cylinders() ? &DiabloModel::MODEL_44 : &DiabloModel::MODEL_31;
}

int DiabloDrive::cylindersOf(const DiskPack* pack) {
  return pack == NULL ? 0 : pack->geometry().cylinders();
}

const DiabloModel& DiabloDrive::model() const {
  return *_model;
}

int DiabloDrive::cylinder() const {
  return _cylinder;
}

void DiabloDrive::moveArmTo(int cylinder) {
  if (_cylinder == cylinder) {
    return;
  }
  commitSector();
  _cylinder = cylinder;
  loadSector();
}

void DiabloDrive::startSeek(int cylinder) {
  _destinationCylinder = cylinder;
  _seeking             = true;
}

bool DiabloDrive::isSeeking() const {
  return _seeking;
}

void DiabloDrive::endSeek() {
  moveArmTo(_destinationCylinder);
  _seeking = false;
}

void DiabloDrive::selectHead(int head) {
  if (_head == head) {
    return;
  }
  commitSector();
  _head = head;
  loadSector();
}

void DiabloDrive::selectSector(int sector) {
  commitSector();
  _sector = sector;
  loadSector();
}

unsigned short DiabloDrive::read(int wordTime) const {
  return isLoaded() ? _words[wordTime] : NO_WORD;
}

void DiabloDrive::loadSector() {
  if (!isLoaded()) {
    return;
  }
  clearWords();
  if (!isOnPack()) {
    return;
  }
  loadRecord(DiskRecord::HEADER);
  loadRecord(DiskRecord::LABEL);
  loadRecord(DiskRecord::DATA);
}

void DiabloDrive::clearWords() {
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    _words[wordTime] = NO_WORD;
  }
}

void DiabloDrive::loadRecord(DiskRecord record) {
  const int sync               = syncWordTime(record);
  const int words              = wordsOf(record);
  int       checksum           = CHECKSUM_SEED;
  _syncWordTimes[(int) record] = sync;
  _words[sync]                 = SYNC_WORD;
  for (int index = 0; index < words; index++) {
    const unsigned short word = _pack->read(_cylinder, _head, _sector, record, words - 1 - index);
    _words[sync + 1 + index] = word;
    checksum ^= word;
  }
  _words[sync + 1 + words] = Word16::fromInt(checksum);
}

void DiabloDrive::startRecord(DiskRecord record, int syncWordTime) {
  if (!isLoaded() || syncWordTime + 1 + wordsOf(record) >= WORD_TIMES) {
    return;
  }
  _syncWordTimes[(int) record] = syncWordTime;
  _words[syncWordTime]         = SYNC_WORD;
}

void DiabloDrive::write(int wordTime, unsigned short word) {
  if (!isLoaded() || wordTime >= WORD_TIMES) {
    return;
  }
  if (isRecordWord(wordTime)) {
    _words[wordTime] = word;
  }
  _modified = true;
}

bool DiabloDrive::isRecordWord(int wordTime) const {
  return isRecordWordOf(wordTime, DiskRecord::HEADER) || isRecordWordOf(wordTime, DiskRecord::LABEL) ||
         isRecordWordOf(wordTime, DiskRecord::DATA);
}

bool DiabloDrive::isRecordWordOf(int wordTime, DiskRecord record) const {
  const int sync = _syncWordTimes[(int) record];
  return wordTime > sync && wordTime <= sync + 1 + wordsOf(record);
}

void DiabloDrive::commitSector() {
  if (!_modified) {
    return;
  }
  _modified = false;
  if (!isOnPack()) {
    return;
  }
  commitRecord(DiskRecord::HEADER);
  commitRecord(DiskRecord::LABEL);
  commitRecord(DiskRecord::DATA);
}

void DiabloDrive::commitRecord(DiskRecord record) {
  const int sync  = _syncWordTimes[(int) record];
  const int words = wordsOf(record);
  for (int index = 0; index < words; index++) {
    _pack->write(_cylinder, _head, _sector, record, words - 1 - index, _words[sync + 1 + index]);
  }
}

void DiabloDrive::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("cylinder", _cylinder);
  writer->writeInt("destinationCylinder", _destinationCylinder);
  writer->writeBool("seeking", _seeking);
  writer->writeInt("head", _head);
  writer->writeInt("sector", _sector);
  writer->writeBool("modified", _modified);
  writer->openBlock("syncWordTimes");
  for (int record = 0; record < RECORDS; record++) {
    writer->appendWord(Word16::fromInt(_syncWordTimes[record]));
  }
  writer->closeBlock();
  writer->openBlock("words");
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    writer->appendWord(_words[wordTime]);
  }
  writer->closeBlock();
}

void DiabloDrive::restoreFrom(SnapshotReader* reader) {
  _cylinder            = reader->readInt("cylinder", _cylinder);
  _destinationCylinder = reader->readInt("destinationCylinder", _destinationCylinder);
  _seeking             = reader->readBool("seeking", _seeking);
  _head                = reader->readInt("head", _head);
  _sector              = reader->readInt("sector", _sector);
  _modified            = reader->readBool("modified", _modified);
  reader->openBlock("syncWordTimes", RECORDS);
  for (int record = 0; record < RECORDS; record++) {
    _syncWordTimes[record] = reader->nextWord(Word16::fromInt(_syncWordTimes[record]));
  }
  reader->closeBlock();
  reader->openBlock("words", WORD_TIMES);
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    _words[wordTime] = reader->nextWord(_words[wordTime]);
  }
  reader->closeBlock();
}
