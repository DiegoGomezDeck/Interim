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
  static const std::string HEXADECIMAL_DIGITS;
  static const int         UNICODE_DIGITS  = 4;
  static const char        FIRST_PRINTABLE = ' ';

  const std::string                                  _json;
  const bool                                         _element;
  size_t                                             _at;
  std::map<std::string, std::string>                 _texts;
  std::map<std::string, bool>                        _nulls;
  std::map<std::string, bool>                        _booleans;
  std::map<std::string, std::vector<FlatJSONObject>> _lists;

  FlatJSONObject(const std::string& json, size_t at);

  void readObject();

  void expectTheEnd();

  void readMember();

  void readValue(const std::string& key);

  void readList(const std::string& key);

  std::vector<FlatJSONObject> readElements();

  void forget(const std::string& key);

  std::string readString();

  std::string readEscape();

  unsigned int readHexadecimal();

  static std::string utf8Of(unsigned int character);

  void expect(char token);

  bool isAt(char token) const;

  bool isAtWord(const std::string& word) const;

  bool isAtEnd() const;

  void skipWhitespace();

  void refuse(const std::string& reason) const;

  void refuseAt(const std::string& reason, size_t at) const;

public:
  explicit FlatJSONObject(const std::string& json);

  bool has(const std::string& key) const;

  bool isNull(const std::string& key) const;

  bool isBoolean(const std::string& key) const;

  bool boolean(const std::string& key) const;

  const std::string& text(const std::string& key) const;

  std::string textOr(const std::string& key, const std::string& otherwise) const;

  bool isList(const std::string& key) const;

  const std::vector<FlatJSONObject>& list(const std::string& key) const;

};


#endif
