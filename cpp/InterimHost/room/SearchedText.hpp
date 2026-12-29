#ifndef SearchedText_hpp
#define SearchedText_hpp

#include <string>
#include <vector>


class SearchedText {
private:
  std::string              _text;
  std::vector<std::string> _words;

  static bool isCapital(char character);

  static std::vector<std::string> wordsOf(const std::string& text);

  static void add(std::vector<std::string>* words, const std::string& word);

public:
  explicit SearchedText(const std::string& text);

  static std::string folded(const std::string& text);

  const std::string& text() const;

  bool isEmpty() const;

  std::vector<std::string> wordsMissingIn(const std::string& folded) const;

};


#endif
