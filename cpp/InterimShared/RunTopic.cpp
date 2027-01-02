#include "RunTopic.hpp"

#include "QuotedNames.hpp"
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
  topics.push_back(RunTopic("office", "Office"));
  topics.push_back(RunTopic("network", "Network"));
  topics.push_back(RunTopic("programming", "Programming"));
  topics.push_back(RunTopic("chips", "Chips"));
  topics.push_back(RunTopic("tests", "Tests"));
  topics.push_back(RunTopic("system", "System"));
  topics.push_back(RunTopic("modern", "Modern"));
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
  std::vector<std::string>    names;
  for (int index = 0; index < SharedConversions::toInt(topics.size()); index++) {
    names.push_back(topics[SharedConversions::toIndex(index)].name());
  }
  return QuotedNames::listed(names);
}

const std::string& RunTopic::name() const {
  return _name;
}

const std::string& RunTopic::title() const {
  return _title;
}
