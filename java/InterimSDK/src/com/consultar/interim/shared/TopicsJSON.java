package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class TopicsJSON {

   private static final String TOPICS = "topics";

   private static boolean isEmptyList(final FlatJSONObject object) {
      return object.isList(TopicsJSON.TOPICS) && object.list(TopicsJSON.TOPICS).isEmpty();
   }

   public static List<String> read(final String owner, final FlatJSONObject object) {
      ArrayList<String> topics = new ArrayList<>();
      if (!object.has(TopicsJSON.TOPICS) || TopicsJSON.isEmptyList(object)) {
         return topics;
      }
      if (!object.isTextList(TopicsJSON.TOPICS)) {
         throw new IllegalArgumentException(owner + " says " + TopicsJSON.TOPICS + " " + object.said(TopicsJSON.TOPICS) + ": it is a list of topics");
      }
      topics = new ArrayList<>(object.textList(TopicsJSON.TOPICS));
      for (int index = 0; index < SharedConversions.toInt(topics.size()); index++) {
         final String topic = topics.get(SharedConversions.toIndex(index));
         if (!RunTopic.isNamed(topic)) {
            throw new IllegalArgumentException(owner + " has the topic \"" + topic + "\": a topic is " + RunTopic.namesQuoted());
         }
      }
      return topics;
   }

   public void dispose() {
   }

}
