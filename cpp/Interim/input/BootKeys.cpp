#include "BootKeys.hpp"


BootKeys::BootKeys(Keyboard* keyboard) :
  _keyboard(keyboard)
{
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _held[key] = false;
  }
  for (int word = 0; word < Keyboard::WORDS; word++) {
    _unread[word] = false;
  }
}

void BootKeys::hold(const std::vector<AltoKey>& keys) {
  for (const AltoKey key : keys) {
    _keyboard->press(key);
    _held[(int) key]                = true;
    _unread[_keyboard->wordOf(key)] = true;
  }
}

bool BootKeys::areHeld() const {
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    if (_held[key]) {
      return true;
    }
  }
  return false;
}

bool BootKeys::wereRead() const {
  for (int word = 0; word < Keyboard::WORDS; word++) {
    if (_unread[word]) {
      return false;
    }
  }
  return true;
}

void BootKeys::releaseOnceRead() {
  if (wereRead()) {
    release();
  }
}

void BootKeys::release() {
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    if (_held[key]) {
      _keyboard->release((AltoKey) key);
      _held[key] = false;
    }
  }
}

void BootKeys::keyboardWordRead(int word) {
  _unread[word] = false;
}

void BootKeys::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("held");
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    writer->appendBool(_held[key]);
  }
  writer->closeBlock();
  writer->openBlock("unread");
  for (int word = 0; word < Keyboard::WORDS; word++) {
    writer->appendBool(_unread[word]);
  }
  writer->closeBlock();
}

void BootKeys::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("held", Keyboard::KEY_COUNT);
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _held[key] = reader->nextBool(false);
  }
  reader->closeBlock();
  reader->openBlock("unread", Keyboard::WORDS);
  for (int word = 0; word < Keyboard::WORDS; word++) {
    _unread[word] = reader->nextBool(false);
  }
  reader->closeBlock();
}
