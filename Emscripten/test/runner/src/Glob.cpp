#include "Glob.hpp"


Glob::Glob(const std::string& pattern) :
  _pattern(pattern)
{
}

bool Glob::matches(const std::string& url) const {
  return matches(_pattern, 0, url, 0);
}

bool Glob::matches(const std::string& pattern, size_t patternAt, const std::string& text, size_t textAt) {
  if (patternAt == pattern.size()) {
    return textAt == text.size();
  }
  if (pattern.compare(patternAt, 2, "**") == 0) {
    for (size_t end = textAt; end <= text.size(); end++) {
      if (matches(pattern, patternAt + 2, text, end)) {
        return true;
      }
    }
    return false;
  }
  if (pattern[patternAt] == '*') {
    for (size_t end = textAt; end <= text.size() && (end == textAt || text[end - 1] != '/'); end++) {
      if (matches(pattern, patternAt + 1, text, end)) {
        return true;
      }
    }
    return false;
  }
  return textAt < text.size() && text[textAt] == pattern[patternAt] && matches(pattern, patternAt + 1, text, textAt + 1);
}
