#ifndef RunTopic_hpp
#define RunTopic_hpp

#include <string>
#include <vector>


class RunTopic {
private:
  std::string _name;
  std::string _title;

  static std::string separatorBefore(int index, int size);

public:
  RunTopic(const std::string& name, const std::string& title);

  static std::vector<RunTopic> all();

  static bool isNamed(const std::string& name);

  static std::string namesQuoted();

  const std::string& name() const;

  const std::string& title() const;

};


#endif
