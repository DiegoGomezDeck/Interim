#include "Registers.hpp"


Registers::Registers() :
  _t(0),
  _l(0),
  _m(0),
  _ir(0),
  _aluc0(false),
  _skip(false),
  _carry(false)
{
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    _r[rsel] = 0;
  }
  for (int s = 0; s < S_COUNT; s++) {
    _s[s] = 0;
  }
}

unsigned short Registers::r(int rsel) const {
  return _r[rsel];
}

void Registers::loadR(int rsel, unsigned short word) {
  _r[rsel] = word;
}

unsigned short Registers::s(int bank, int rsel) const {
  return _s[bank * R_COUNT + rsel];
}

void Registers::loadS(int bank, int rsel, unsigned short word) {
  _s[bank * R_COUNT + rsel] = word;
}

unsigned short Registers::t() const {
  return _t;
}

void Registers::loadT(unsigned short word) {
  _t = word;
}

unsigned short Registers::l() const {
  return _l;
}

void Registers::loadL(unsigned short word) {
  _l = word;
}

unsigned short Registers::m() const {
  return _m;
}

void Registers::loadM(unsigned short word) {
  _m = word;
}

unsigned short Registers::ir() const {
  return _ir;
}

void Registers::loadIR(unsigned short word) {
  _ir = word;
}

bool Registers::aluc0() const {
  return _aluc0;
}

void Registers::loadALUC0(bool carry) {
  _aluc0 = carry;
}

bool Registers::skip() const {
  return _skip;
}

void Registers::loadSKIP(bool skip) {
  _skip = skip;
}

bool Registers::carry() const {
  return _carry;
}

void Registers::loadCARRY(bool carry) {
  _carry = carry;
}

void Registers::saveTo(SnapshotWriter* writer) const {
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    writer->writeWord(_r[rsel]);
  }
  for (int s = 0; s < S_COUNT; s++) {
    writer->writeWord(_s[s]);
  }
  writer->writeWord(_t);
  writer->writeWord(_l);
  writer->writeWord(_m);
  writer->writeWord(_ir);
  writer->writeBool(_aluc0);
  writer->writeBool(_skip);
  writer->writeBool(_carry);
}

void Registers::restoreFrom(SnapshotReader* reader) {
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    _r[rsel] = reader->readWord();
  }
  for (int s = 0; s < S_COUNT; s++) {
    _s[s] = reader->readWord();
  }
  _t     = reader->readWord();
  _l     = reader->readWord();
  _m     = reader->readWord();
  _ir    = reader->readWord();
  _aluc0 = reader->readBool();
  _skip  = reader->readBool();
  _carry = reader->readBool();
}
