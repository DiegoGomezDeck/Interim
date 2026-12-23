#include "SearchedText.hpp"

#include <sstream>


SearchedText::SearchedText(const std::string& text) :
  _text(text),
  _words()
{
  std::istringstream words(folded(text));
  std::string        word;
  while (words >> word) {
    _words.push_back(word);
  }
}

std::string SearchedText::folded(const std::string& text) {
  std::string folded = text;
  for (char& character : folded) {
    if (character >= 'A' && character <= 'Z') {
      character = static_cast<char>(character - 'A' + 'a');
    }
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
