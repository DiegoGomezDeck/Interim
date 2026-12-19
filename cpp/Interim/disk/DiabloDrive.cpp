#include "DiabloDrive.hpp"

#include "words/Word16.hpp"

#include <stddef.h>


DiabloDrive::DiabloDrive() :
  _pack(NULL),
  _cylinder(0),
  _head(0),
  _sector(0),
  _modified(false)
{
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    _words[wordTime] = NO_WORD;
  }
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

void DiabloDrive::loadPack(DiskPack* pack) {
  commitSector();
  _pack     = pack;
  _cylinder = 0;
  _head     = 0;
  _sector   = 0;
  loadSector();
}

bool DiabloDrive::isLoaded() const {
  return _pack != NULL;
}

int DiabloDrive::cylinders() const {
  return _pack->cylinders();
}

int DiabloDrive::cylinder() const {
  return _cylinder;
}

void DiabloDrive::stepTowards(int cylinder) {
  if (_cylinder == cylinder) {
    return;
  }
  commitSector();
  _cylinder += _cylinder < cylinder ? 1 : -1;
  loadSector();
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
  loadRecord(DiskRecord::HEADER, HEADER_SYNC, HEADER_WORDS);
  loadRecord(DiskRecord::LABEL, LABEL_SYNC, LABEL_WORDS);
  loadRecord(DiskRecord::DATA, DATA_SYNC, DATA_WORDS);
}

void DiabloDrive::loadRecord(DiskRecord record, int sync, int words) {
  int checksum = CHECKSUM_SEED;
  _words[sync]  = SYNC_WORD;
  for (int index = 0; index < words; index++) {
    const unsigned short word = _pack->read(_cylinder, _head, _sector, record, words - 1 - index);
    _words[sync + 1 + index] = word;
    checksum ^= word;
  }
  _words[sync + 1 + words] = Word16::fromInt(checksum);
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

bool DiabloDrive::isRecordWord(int wordTime) {
  return isRecordWordOf(wordTime, HEADER_SYNC, HEADER_WORDS) || isRecordWordOf(wordTime, LABEL_SYNC, LABEL_WORDS) ||
         isRecordWordOf(wordTime, DATA_SYNC, DATA_WORDS);
}

bool DiabloDrive::isRecordWordOf(int wordTime, int sync, int words) {
  return wordTime > sync && wordTime <= sync + 1 + words;
}

void DiabloDrive::commitSector() {
  if (!_modified) {
    return;
  }
  _modified = false;
  commitRecord(DiskRecord::HEADER, HEADER_SYNC, HEADER_WORDS);
  commitRecord(DiskRecord::LABEL, LABEL_SYNC, LABEL_WORDS);
  commitRecord(DiskRecord::DATA, DATA_SYNC, DATA_WORDS);
}

void DiabloDrive::commitRecord(DiskRecord record, int sync, int words) {
  for (int index = 0; index < words; index++) {
    _pack->write(_cylinder, _head, _sector, record, words - 1 - index, _words[sync + 1 + index]);
  }
}
