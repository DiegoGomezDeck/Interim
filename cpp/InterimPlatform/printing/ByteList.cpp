#include "ByteList.hpp"


ByteList::ByteList() :
  _bytes()
{
}

void ByteList::add(int value) {
  _bytes.push_back((unsigned char) value);
}

const std::vector<unsigned char>& ByteList::bytes() const {
  return _bytes;
}
