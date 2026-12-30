#include "MicroText.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>


std::string MicroText::trimmed(const std::string& text) {
  const char*  blanks = " \t\r";
  const size_t first  = text.find_first_not_of(blanks);
  return first == std::string::npos ? "" : text.substr(first, text.find_last_not_of(blanks) - first + 1);
}

std::vector<std::string> MicroText::split(const std::string& text, const std::string& separator) {
  std::vector<std::string> parts;
  size_t                   start = 0;
  for (size_t end = text.find(separator); end != std::string::npos; end = text.find(separator, start)) {
    parts.push_back(trimmed(text.substr(start, end - start)));
    start = end + separator.size();
  }
  parts.push_back(trimmed(text.substr(start)));
  return parts;
}

std::vector<std::string> MicroText::words(const std::string& text) {
  std::istringstream       stream(text);
  std::vector<std::string> words;
  for (std::string word; stream >> word;) {
    words.push_back(word);
  }
  return words;
}

bool MicroText::isName(const std::string& text) {
  return !text.empty() && std::isalpha((unsigned char) text[0]) != 0 &&
         std::all_of(text.begin(), text.end(), [](unsigned char letter) { return std::isalnum(letter) != 0 || letter == '.'; });
}
