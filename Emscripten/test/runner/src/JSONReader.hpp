#ifndef JSONReader_hpp
#define JSONReader_hpp

#include "JSON.hpp"

#include <string>


class JSONReader {
private:
  static const int UNICODE_DIGITS       = 4;
  static const int FIRST_HIGH_SURROGATE = 0xD800;
  static const int FIRST_LOW_SURROGATE  = 0xDC00;
  static const int AFTER_SURROGATES     = 0xE000;
  static const int SURROGATE_BITS       = 10;
  static const int SUPPLEMENTARY_PLANES = 0x10000;

  const std::string& _text;
  size_t             _at;

  explicit JSONReader(const std::string& text);

  JSON readValue();

  JSON readObject();

  JSON readArray();

  JSON readNumber();

  JSON readWord(const std::string& word, const JSON& value);

  std::string readString();

  int readUnicodeEscape();

  int readHexadecimalDigit();

  static std::string utf8Of(int character);

  void skipSpaces();

  void expect(char token);

  bool isAt(char token);

  [[noreturn]] void fail() const;

public:
  static JSON read(const std::string& text);

};


#endif
