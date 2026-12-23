#include "TopicsJSON.hpp"

#include "RunTopic.hpp"
#include "SharedConversions.hpp"

#include <stdexcept>


const std::string TopicsJSON::TOPICS = "topics";

std::vector<std::string> TopicsJSON::read(const std::string& owner, const FlatJSONObject& object) {
  std::vector<std::string> topics;
  if (!object.has(TOPICS) || isEmptyList(object)) {
    return topics;
  }
  if (!object.isTextList(TOPICS)) {
    throw std::invalid_argument(owner + " says " + TOPICS + " " + object.said(TOPICS) + ": it is a list of topics");
  }
  topics = object.textList(TOPICS);
  for (int index = 0; index < SharedConversions::toInt(topics.size()); index++) {
    const std::string& topic = topics[SharedConversions::toIndex(index)];
    if (!RunTopic::isNamed(topic)) {
      throw std::invalid_argument(owner + " has the topic \"" + topic + "\": a topic is " + RunTopic::namesQuoted());
    }
  }
  return topics;
}

bool TopicsJSON::isEmptyList(const FlatJSONObject& object) {
  return object.isList(TOPICS) && object.list(TOPICS).empty();
}
