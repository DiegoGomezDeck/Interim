#include "RunTopic.hpp"

#include "SharedConversions.hpp"


RunTopic::RunTopic(const std::string& name, const std::string& title) :
  _name(name),
  _title(title)
{
}

std::vector<RunTopic> RunTopic::all() {
  std::vector<RunTopic> topics;
  topics.push_back(RunTopic("smalltalk", "Smalltalk"));
  topics.push_back(RunTopic("games", "Games"));
  topics.push_back(RunTopic("demos", "Demos"));
  return topics;
}

bool RunTopic::isNamed(const std::string& name) {
  const std::vector<RunTopic> topics = all();
  for (int index = 0; index < SharedConversions::toInt(topics.size()); index++) {
    if (topics[SharedConversions::toIndex(index)].name() == name) {
      return true;
    }
  }
  return false;
}

std::string RunTopic::namesQuoted() {
  const std::vector<RunTopic> topics = all();
  const int                   size   = SharedConversions::toInt(topics.size());
  std::string                 names  = "";
  for (int index = 0; index < size; index++) {
    names += separatorBefore(index, size) + "\"" + topics[SharedConversions::toIndex(index)].name() + "\"";
  }
  return names;
}

std::string RunTopic::separatorBefore(int index, int size) {
  if (index == 0) {
    return "";
  }
  return index == size - 1 ? " or " : ", ";
}

const std::string& RunTopic::name() const {
  return _name;
}

const std::string& RunTopic::title() const {
  return _title;
}
