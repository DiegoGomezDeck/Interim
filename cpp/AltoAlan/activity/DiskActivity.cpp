#include "DiskActivity.hpp"


DiskActivity::DiskActivity() :
  _wordsRead(0),
  _wordsWritten(0),
  _cylinderChanges(0),
  _cylinder(UNKNOWN),
  _head(UNKNOWN),
  _sector(UNKNOWN)
{
}

int DiskActivity::wordsRead() const {
  return _wordsRead;
}

int DiskActivity::wordsWritten() const {
  return _wordsWritten;
}

int DiskActivity::cylinderChanges() const {
  return _cylinderChanges;
}

int DiskActivity::cylinder() const {
  return _cylinder;
}

int DiskActivity::head() const {
  return _head;
}

int DiskActivity::sector() const {
  return _sector;
}

void DiskActivity::readWord(int cylinder, int head, int sector) {
  _wordsRead++;
  moveTo(cylinder, head, sector);
}

void DiskActivity::wroteWord(int cylinder, int head, int sector) {
  _wordsWritten++;
  moveTo(cylinder, head, sector);
}

void DiskActivity::moveTo(int cylinder, int head, int sector) {
  if (_cylinder != UNKNOWN && cylinder != _cylinder) {
    _cylinderChanges++;
  }
  _cylinder = cylinder;
  _head     = head;
  _sector   = sector;
}

void DiskActivity::clear() {
  _wordsRead       = 0;
  _wordsWritten    = 0;
  _cylinderChanges = 0;
}
