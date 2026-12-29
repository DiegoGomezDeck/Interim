#include "SearchedText.hpp"

#include "SharedConversions.hpp"


static const std::string BLANKS = " \t\r\n\v\f";

SearchedText::SearchedText(const std::string& text) :
  _text(text),
  _words()
{
  std::string word;
  for (size_t index = 0; index < text.size(); index++) {
    if (BLANKS.find(text[index]) == std::string::npos) {
      word += text[index];
    }
    else {
      add(word);
      word = "";
    }
  }
  add(word);
}

void SearchedText::add(const std::string& word) {
  if (!word.empty()) {
    _words.push_back(folded(word));
  }
}

bool SearchedText::isCapital(char character) {
  return character >= 'A' && character <= 'Z';
}

std::string SearchedText::folded(const std::string& text) {
  std::string folded;
  for (size_t index = 0; index < text.size(); index++) {
    folded += isCapital(text[index]) ? SharedConversions::charOf(text[index] - 'A' + 'a') : text[index];
  }
  return folded;
}

const std::string& SearchedText::text() const {
  return _text;
}

bool SearchedText::isEmpty() const {
  return _words.empty();
}

std::vector<std::string> SearchedText::wordsMissingIn(const std::string& folded) const {
  std::vector<std::string> missing;
  for (const std::string& word : _words) {
    if (folded.find(word) == std::string::npos) {
      missing.push_back(word);
    }
  }
  return missing;
}
