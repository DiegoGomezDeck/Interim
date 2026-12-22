#ifndef JSON_hpp
#define JSON_hpp

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>


class JSON {
public:
  enum class Kind { NULL_VALUE, BOOLEAN, NUMBER, STRING, ARRAY, OBJECT };

private:
  Kind                     _kind;
  bool                     _boolean;
  double                   _number;
  std::string              _string;
  std::vector<JSON>        _items;
  std::vector<std::string> _keys;

  explicit JSON(Kind kind);

  void writeOn(std::string& text) const;

  static void writeString(const std::string& text, std::string& on);

  static std::string numberText(double number);

public:
  JSON();

  JSON(bool boolean);

  JSON(int number);

  JSON(long long number);

  JSON(size_t number);

  JSON(double number);

  JSON(const char* text);

  JSON(const std::string& text);

  static JSON array(std::initializer_list<JSON> items);

  static JSON array(const std::vector<JSON>& items);

  static JSON object(std::initializer_list<std::pair<std::string, JSON>> members);

  static JSON parse(const std::string& text);

  Kind kind() const;

  bool isNull() const;

  bool asBoolean() const;

  double asNumber() const;

  const std::string& asString() const;

  size_t size() const;

  const JSON& operator[](size_t index) const;

  const std::vector<JSON>& items() const;

  const std::vector<std::string>& keys() const;

  bool has(const std::string& key) const;

  const JSON& operator[](const std::string& key) const;

  void add(const JSON& item);

  void set(const std::string& key, const JSON& value);

  std::string stringify() const;

  bool operator==(const JSON& other) const;

  bool operator!=(const JSON& other) const;

};


#endif
