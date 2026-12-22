#ifndef SnapshotEntries_hpp
#define SnapshotEntries_hpp

#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>


class SnapshotEntries {
private:
  static const int WORD_BITS      = 16;
  static const int HEADER_WORDS   = 3;
  static const int NUMBER_WORDS   = 4;
  static const int FIRST_PRINTING = 040;
  static const int LAST_PRINTING  = 0176;

  std::vector<std::string>     _names;
  std::vector<SnapshotEntries> _contents;
  std::vector<unsigned short>  _words;

  static size_t lengthAt(const std::vector<unsigned short>& words, size_t at) {
    return ((size_t) words[at] << WORD_BITS) | words[at + 1];
  }

  static std::string textAt(const std::vector<unsigned short>& words, size_t at, size_t length) {
    std::string text;
    for (size_t index = at; index < at + length; index++) {
      if (words[index] < FIRST_PRINTING || words[index] > LAST_PRINTING) {
        return "";
      }
      text.push_back((char) words[index]);
    }
    return text;
  }

  void addEntriesOf(const std::vector<unsigned short>& words) {
    size_t at = 0;
    while (at < words.size()) {
      const size_t nameLength = words[at];
      const size_t content    = at + nameLength + HEADER_WORDS;
      if (content > words.size()) {
        return keepAsWords(words);
      }
      const std::string name = textAt(words, at + 1, nameLength);
      const size_t      end  = content + lengthAt(words, content - 2);
      if (name.empty() || end > words.size()) {
        return keepAsWords(words);
      }
      add(name, SnapshotEntries(std::vector<unsigned short>(words.begin() + (long) content, words.begin() + (long) end)));
      at = end;
    }
  }

  void keepAsWords(const std::vector<unsigned short>& words) {
    _names.clear();
    _contents.clear();
    _words = words;
  }

  std::vector<unsigned short> allWords() const {
    std::vector<unsigned short> words = _words;
    for (size_t index = 0; index < _names.size(); index++) {
      const std::vector<unsigned short> content = _contents[index].allWords();
      words.push_back((unsigned short) _names[index].length());
      words.insert(words.end(), _names[index].begin(), _names[index].end());
      words.push_back((unsigned short) (content.size() >> WORD_BITS));
      words.push_back((unsigned short) content.size());
      words.insert(words.end(), content.begin(), content.end());
    }
    return words;
  }

  static std::vector<unsigned short> wordsOf(const Snapshot& snapshot) {
    std::vector<unsigned short> words;
    for (int index = 0; index < snapshot.size(); index++) {
      words.push_back(snapshot.word(index));
    }
    return words;
  }

  void copyTo(Snapshot* snapshot) const {
    for (unsigned short word : allWords()) {
      snapshot->append(word);
    }
  }

  explicit SnapshotEntries(const std::vector<unsigned short>& words) {
    addEntriesOf(words);
  }

public:
  bool operator==(const SnapshotEntries& other) const {
    return _names == other._names && _contents == other._contents && _words == other._words;
  }

  template <class Originator>
  static SnapshotEntries savedBy(const Originator& originator) {
    const std::unique_ptr<Snapshot> snapshot(new Snapshot());
    SnapshotWriter                  writer(snapshot.get());
    originator.saveTo(&writer);
    return SnapshotEntries(wordsOf(*snapshot));
  }

  template <class Originator>
  void restore(Originator* originator) const {
    const std::unique_ptr<Snapshot> snapshot(new Snapshot());
    copyTo(snapshot.get());
    SnapshotReader reader(snapshot.get());
    originator->restoreFrom(&reader);
  }

  static SnapshotEntries section() {
    return SnapshotEntries(std::vector<unsigned short>());
  }

  static SnapshotEntries number(unsigned short value) {
    return SnapshotEntries(std::vector<unsigned short>({0, 0, 0, value}));
  }

  std::string firstDifferenceFrom(const SnapshotEntries& other) const {
    const size_t shared = std::min(_names.size(), other._names.size());
    for (size_t index = 0; index < shared; index++) {
      if (_names[index] != other._names[index]) {
        return _names[index];
      }
      if (!(_contents[index] == other._contents[index])) {
        const std::string inside = _contents[index].firstDifferenceFrom(other._contents[index]);
        return inside.empty() ? _names[index] : _names[index] + "/" + inside;
      }
    }
    const std::vector<std::string>& longer = _names.size() > shared ? _names : other._names;
    return longer.size() > shared ? longer[shared] : "";
  }

  int number() const {
    return _words.back();
  }

  bool hasEveryNameOnce() const {
    std::vector<std::string> sorted = _names;
    std::sort(sorted.begin(), sorted.end());
    return std::adjacent_find(sorted.begin(), sorted.end()) == sorted.end() &&
           std::all_of(_contents.begin(), _contents.end(), [](const SnapshotEntries& content) { return content.hasEveryNameOnce(); });
  }

  std::vector<std::string> paths() const {
    std::vector<std::string> paths;
    for (size_t index = 0; index < _names.size(); index++) {
      const std::vector<std::string> inside = _contents[index].paths();
      if (inside.empty()) {
        paths.push_back(_names[index]);
      }
      for (const std::string& path : inside) {
        paths.push_back(_names[index] + "/" + path);
      }
    }
    return paths;
  }

  void add(const std::string& name, const SnapshotEntries& content) {
    _names.push_back(name);
    _contents.push_back(content);
  }

  SnapshotEntries& at(const std::string& name) {
    for (size_t index = 0; index < _names.size(); index++) {
      if (_names[index] == name) {
        return _contents[index];
      }
    }
    throw std::logic_error("the snapshot has no " + name);
  }

  void remove(const std::string& name) {
    SnapshotEntries others = section();
    for (size_t index = 0; index < _names.size(); index++) {
      if (_names[index] != name) {
        others.add(_names[index], _contents[index]);
      }
    }
    *this = others;
  }

  void reverse() {
    std::reverse(_names.begin(), _names.end());
    std::reverse(_contents.begin(), _contents.end());
    for (SnapshotEntries& content : _contents) {
      content.reverse();
    }
  }

  void invertLastBits() {
    const size_t first = _words.size() == NUMBER_WORDS ? NUMBER_WORDS - 1 : 0;
    for (size_t index = first; index < _words.size(); index++) {
      _words[index] ^= 1;
    }
    for (SnapshotEntries& content : _contents) {
      content.invertLastBits();
    }
  }

};


#endif
