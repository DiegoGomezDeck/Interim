#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/Keyboard.hpp"
#include "input/PastedText.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <memory>
#include <string>
#include <vector>


static const int KBDAD       = 0177034;
static const int HOLD_CYCLES = 588000;
static const int MOST_HOLDS  = 100000;

typedef std::vector<unsigned short> KeyboardWords;

static KeyboardWords keyboardOf(const InputDevices& devices) {
  KeyboardWords words;
  for (int word = 0; word < Keyboard::WORDS; word++) {
    words.push_back(devices.read(KBDAD + word));
  }
  return words;
}

class Keystrokes {
private:
  InputDevices               _devices;
  std::vector<KeyboardWords> _keyboards;

public:
  Keystrokes& press(AltoKey key) {
    _devices.keyDown(key);
    _keyboards.push_back(keyboardOf(_devices));
    return *this;
  }

  Keystrokes& release(AltoKey key) {
    _devices.keyUp(key);
    _keyboards.push_back(keyboardOf(_devices));
    return *this;
  }

  Keystrokes& type(AltoKey key) {
    return press(key).release(key);
  }

  Keystrokes& typeShifted(AltoKey key) {
    return press(AltoKey::SHIFT_RIGHT).type(key).release(AltoKey::SHIFT_RIGHT);
  }

  const std::vector<KeyboardWords>& keyboards() const {
    return _keyboards;
  }

};

class PastedTyping {
private:
  InputDevices _devices;
  InputPacer   _pacer;
  PastedText   _text;

public:
  PastedTyping() :
    _devices(),
    _pacer(&_devices),
    _text()
  {
  }

  InputPacer& pacer() {
    return _pacer;
  }

  PastedText& text() {
    return _text;
  }

  void paste(const std::string& characters) {
    for (const char character : characters) {
      _text.add((unsigned char) character);
    }
  }

  KeyboardWords keyboard() const {
    return keyboardOf(_devices);
  }

  void saveTo(SnapshotWriter* writer) const {
    _devices.saveTo(writer);
    _pacer.saveTo(writer);
    _text.saveTo(writer);
  }

  void restoreFrom(SnapshotReader* reader) {
    _devices.restoreFrom(reader);
    _pacer.restoreFrom(reader);
    _text.restoreFrom(reader);
  }

  KeyboardWords hold() {
    _pacer.elapse(HOLD_CYCLES);
    _text.typeOn(&_pacer);
    return keyboard();
  }

  std::vector<KeyboardWords> typeAll() {
    std::vector<KeyboardWords> keyboards;
    _text.typeOn(&_pacer);
    keyboards.push_back(keyboard());
    for (int holds = 0; holds < MOST_HOLDS && (!_text.isEmpty() || _pacer.hasWaitingChanges()); holds++) {
      keyboards.push_back(hold());
    }
    return keyboards;
  }

};

TEST_CASE("PastedText types a lower case letter as its key's press and release, one change each six fields, when InputPacer has settled the one before") {
  PastedTyping typing;
  typing.paste("a");
  CHECK(typing.typeAll() == Keystrokes().type(AltoKey::A).keyboards());
}

TEST_CASE("PastedText types an upper case letter or a shifted symbol with SHIFT_RIGHT down around its key, as ContrAlto 2's TypeAction does, and the next character after SHIFT_RIGHT is up again") {
  PastedTyping typing;
  typing.paste("A?b");
  CHECK(typing.typeAll() == Keystrokes().typeShifted(AltoKey::A).typeShifted(AltoKey::SLASH).type(AltoKey::B).keyboards());
}

TEST_CASE("PastedText skips the characters the Alto keyboard cannot type: other control characters, DEL, every byte of a character outside ASCII") {
  PastedTyping typing;
  typing.paste("\x01" "caf\xC3\xA9\x7F" "!");
  CHECK(typing.typeAll() == Keystrokes().type(AltoKey::C).type(AltoKey::A).type(AltoKey::F).typeShifted(AltoKey::DIGIT_1).keyboards());
}

TEST_CASE("PastedText types a text added while it types after the text it is typing") {
  PastedTyping               typing;
  std::vector<KeyboardWords> keyboards;
  typing.paste("ab");
  typing.text().typeOn(&typing.pacer());
  keyboards.push_back(typing.keyboard());
  keyboards.push_back(typing.hold());
  typing.paste("C");
  for (const KeyboardWords& keyboard : typing.typeAll()) {
    keyboards.push_back(keyboard);
  }
  const std::vector<KeyboardWords> expected = Keystrokes().type(AltoKey::A).release(AltoKey::A).type(AltoKey::B).typeShifted(AltoKey::C).keyboards();
  CHECK(keyboards == expected);
}

TEST_CASE("PastedText hands InputPacer one character's changes only when it has none waiting, so a text longer than the slots of InputChanges never overflows them and every change is held its six fields") {
  const int    characters = 100;
  PastedTyping typing;
  Keystrokes   expected;
  for (int character = 0; character < characters; character++) {
    typing.paste("Z");
    expected.typeShifted(AltoKey::Z);
  }
  CHECK(typing.typeAll() == expected.keyboards());
}

TEST_CASE("PastedText waits while the host holds a key down, so a shift the user holds does not turn its lower case upper case, nor a CTRL held from the paste shortcut into control characters; it types once the key is up") {
  const int    holds = 3;
  PastedTyping typing;
  InputDevices ctrlDown;
  ctrlDown.keyDown(AltoKey::CTRL);
  typing.pacer().keyDown(AltoKey::CTRL);
  typing.paste("a");
  typing.text().typeOn(&typing.pacer());
  CHECK(typing.keyboard() == keyboardOf(ctrlDown));
  for (int hold = 0; hold < holds; hold++) {
    CHECK(typing.hold() == keyboardOf(ctrlDown));
  }
  CHECK_FALSE(typing.text().isEmpty());
  typing.pacer().keyUp(AltoKey::CTRL);
  CHECK(typing.typeAll() == Keystrokes().release(AltoKey::CTRL).type(AltoKey::A).keyboards());
}

TEST_CASE("PastedText lets a key the user presses while it types in between two characters, never inside one") {
  PastedTyping typing;
  typing.paste("AB");
  typing.text().typeOn(&typing.pacer());
  typing.pacer().keyDown(AltoKey::X);
  typing.pacer().keyUp(AltoKey::X);
  const std::vector<KeyboardWords> expected = Keystrokes().press(AltoKey::SHIFT_RIGHT).press(AltoKey::A).release(AltoKey::A).release(AltoKey::SHIFT_RIGHT)
                                                          .type(AltoKey::X).typeShifted(AltoKey::B).keyboards();
  CHECK(typing.typeAll() == expected);
}

TEST_CASE("PastedText types one RETURN for each line end, whether the text ends its lines with a carriage return, a line feed, or both as Windows does") {
  PastedTyping typing;
  typing.paste("a\r\nb\nc\rd\n\re");
  const std::vector<KeyboardWords> expected = Keystrokes().type(AltoKey::A).type(AltoKey::RETURN).type(AltoKey::B).type(AltoKey::RETURN)
                                                          .type(AltoKey::C).type(AltoKey::RETURN).type(AltoKey::D).type(AltoKey::RETURN)
                                                          .type(AltoKey::RETURN).type(AltoKey::E).keyboards();
  CHECK(typing.typeAll() == expected);
}

TEST_CASE("PastedText keeps the keystrokes of 16384 characters waiting, about 36 minutes of typing, and drops the characters pasted past them") {
  PastedTyping typing;
  Keystrokes   expected;
  for (int character = 0; character < PastedText::CAPACITY; character++) {
    typing.paste("a");
    expected.type(AltoKey::A);
  }
  typing.paste("b");
  CHECK(typing.typeAll() == expected.keyboards());
}

TEST_CASE("PastedText restored from a snapshot, with its InputPacer and InputDevices, types the rest of the text the one saved types") {
  const int    holds = 5;
  PastedTyping saved;
  PastedTyping restored;
  saved.paste("Ab?\r\nxy");
  saved.typeAll();
  saved.paste("Hello, Alto");
  saved.text().typeOn(&saved.pacer());
  for (int hold = 0; hold < holds; hold++) {
    saved.hold();
  }
  restored.paste("zzz");
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.typeAll() == saved.typeAll());
}

TEST_CASE("PastedText restored from a snapshot taken after a carriage return skips the line feed that follows it") {
  PastedTyping saved;
  PastedTyping restored;
  saved.paste("a\r");
  saved.typeAll();
  SnapshotCopy::copy(saved, &restored);
  saved.paste("\nb");
  restored.paste("\nb");
  CHECK(restored.typeAll() == saved.typeAll());
}

TEST_CASE("PastedText restored from a snapshot that has no keystrokes, not even an empty list, keeps the ones it holds") {
  const std::unique_ptr<Snapshot> snapshot(new Snapshot());
  SnapshotReader                  reader(snapshot.get());
  PastedText                      text;
  text.add('a');
  text.restoreFrom(&reader);
  CHECK_FALSE(text.isEmpty());
}
