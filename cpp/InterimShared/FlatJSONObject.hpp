#ifndef FlatJSONObject_hpp
#define FlatJSONObject_hpp

#include <map>
#include <string>
#include <vector>


class FlatJSONObject {
private:
  static const std::string NULL_WORD;
  static const std::string TRUE_WORD;
  static const std::string FALSE_WORD;
  static const std::string LOWERCASE_HEXADECIMAL_DIGITS;
  static const std::string UPPERCASE_HEXADECIMAL_DIGITS;
  static const std::string A_LIST;
  static const std::string AN_OBJECT;
  static const std::string MEMBER_SEPARATOR;
  static const int         NOT_HEXADECIMAL = -1;
  static const int         UNICODE_DIGITS  = 4;

  const std::string                                  _json;
  int                                                _at;
  int                                                _firstMember;
  std::map<std::string, std::string>                 _texts;
  std::map<std::string, bool>                        _nulls;
  std::map<std::string, bool>                        _booleans;
  std::map<std::string, std::vector<FlatJSONObject>> _lists;
  std::map<std::string, std::vector<std::string>>    _textLists;
  std::map<std::string, std::vector<FlatJSONObject>> _objects;
  std::map<std::string, int>                         _starts;
  std::map<std::string, int>                         _ends;

  FlatJSONObject(const std::string& json, int at);

  void readObject();

  void expectTheEnd();

  void readMember();

  void readValue(const std::string& key);

  void readList(const std::string& key);

  FlatJSONObject readElement();

  std::vector<FlatJSONObject> readElements();

  std::vector<std::string> readTexts();

  bool readsAnotherElement();

  void forget(const std::string& key);

  std::string readString();

  std::string readEscape();

  int readHexadecimal();

  static int hexadecimalValueOf(char digit);

  static std::string utf8Of(int character);

  void expect(char token);

  bool isAt(char token) const;

  bool isAtWord(const std::string& word) const;

  bool isAtEnd() const;

  char current() const;

  int length() const;

  void skip(const std::string& word);

  void skipWhitespace();

  void refuse(const std::string& reason) const;

  void refuseAt(const std::string& reason, int at) const;

  static std::string quoted(const std::string& text);

public:
  explicit FlatJSONObject(const std::string& json);

  bool has(const std::string& key) const;

  bool isNull(const std::string& key) const;

  bool isBoolean(const std::string& key) const;

  bool flag(const std::string& key) const;

  const std::string& text(const std::string& key) const;

  std::string textOr(const std::string& key, const std::string& otherwise) const;

  bool isList(const std::string& key) const;

  const std::vector<FlatJSONObject>& list(const std::string& key) const;

  bool isTextList(const std::string& key) const;

  const std::vector<std::string>& textList(const std::string& key) const;

  bool isObject(const std::string& key) const;

  const FlatJSONObject& object(const std::string& key) const;

  bool hasText(const std::string& key) const;

  std::string said(const std::string& key) const;

  std::string with(const std::string& key, const std::string& value) const;

};


#endif
