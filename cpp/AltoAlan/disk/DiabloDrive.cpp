#include "DiabloDrive.hpp"

#include "words/Word16.hpp"

#include <stddef.h>


DiabloDrive::DiabloDrive() :
  _pack(NULL),
  _cylinder(0),
  _head(0),
  _sector(0)
{
  for (int wordTime = 0; wordTime < WORD_TIMES; wordTime++) {
    _words[wordTime] = NO_WORD;
  }
}

void DiabloDrive::loadPack(const DiskPack* pack) {
  _pack = pack;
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
  if (_cylinder < cylinder) {
    _cylinder++;
  } else if (_cylinder > cylinder) {
    _cylinder--;
  }
  loadSector();
}

void DiabloDrive::selectHead(int head) {
  _head = head;
  loadSector();
}

void DiabloDrive::selectSector(int sector) {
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
