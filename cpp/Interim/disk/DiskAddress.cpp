#include "DiskAddress.hpp"


const Word16Field DiskAddress::SECTOR   = Word16Field(12, 4);
const Word16Field DiskAddress::CYLINDER = Word16Field( 3, 9);
const Word16Field DiskAddress::HEAD     = Word16Field( 2, 1);

DiskAddress::DiskAddress(int cylinder, int head, int sector) :
  _cylinder(cylinder),
  _head(head),
  _sector(sector)
{
}

DiskAddress DiskAddress::fromRDA(unsigned short rda) {
  return DiskAddress(cylinderOf(rda), headOf(rda), SECTOR.extractFrom(rda));
}

DiskAddress DiskAddress::fromVDA(int vda) {
  const int track = vda / TRACK_SECTORS;
  return DiskAddress(track / HEADS, track % HEADS, vda % TRACK_SECTORS);
}

int DiskAddress::cylinderOf(unsigned short rda) {
  return CYLINDER.extractFrom(rda);
}

int DiskAddress::headOf(unsigned short rda) {
  return HEAD.extractFrom(rda);
}

int DiskAddress::vdaOf(int cylinder, int head, int sector) {
  return (cylinder * HEADS + head) * TRACK_SECTORS + sector;
}

int DiskAddress::cylinder() const {
  return _cylinder;
}

int DiskAddress::head() const {
  return _head;
}

int DiskAddress::sector() const {
  return _sector;
}

int DiskAddress::vda() const {
  return vdaOf(_cylinder, _head, _sector);
}
