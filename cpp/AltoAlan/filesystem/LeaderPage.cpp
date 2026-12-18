#include "LeaderPage.hpp"

#include "disk/DiskRecord.hpp"


LeaderPage::LeaderPage(const DiskPack* pack, const DiskAddress& address) :
  _pack(pack),
  _vda(address.vda())
{
}

unsigned short LeaderPage::dataWord(int word) const {
  const DiskAddress address = DiskAddress::fromVDA(_vda);
  return _pack->read(address.cylinder(), address.head(), address.sector(), DiskRecord::DATA, word);
}

int LeaderPage::nameByte(int index) const {
  const unsigned short word = dataWord(NAME + index / 2);
  if (index % 2 == 0) {
    return word >> BYTE_BITS;
  }
  return word & BYTE_MASK;
}

int LeaderPage::bcplLength() const {
  return nameByte(0);
}

bool LeaderPage::endsInDot() const {
  return bcplLength() > 0 && nameByte(bcplLength()) == DOT;
}

AltoTime LeaderPage::created() const {
  return AltoTime(dataWord(CREATED_HIGH), dataWord(CREATED_LOW));
}

AltoTime LeaderPage::written() const {
  return AltoTime(dataWord(WRITTEN_HIGH), dataWord(WRITTEN_LOW));
}

int LeaderPage::nameLength() const {
  return endsInDot() ? bcplLength() - 1 : bcplLength();
}

int LeaderPage::nameCharacter(int index) const {
  return nameByte(index + 1);
}
