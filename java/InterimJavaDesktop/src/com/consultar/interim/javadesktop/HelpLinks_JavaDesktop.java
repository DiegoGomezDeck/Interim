package com.consultar.interim.javadesktop;

import java.net.*;
import java.nio.charset.*;
import java.util.*;
import java.util.regex.*;

public final class HelpLinks_JavaDesktop {

   private static final Pattern BODY      = Pattern.compile("<body[^>]*>(.*)</body>", Pattern.DOTALL);
   private static final Pattern SCRIPT    = Pattern.compile("<script[^>]*>.*?</script>", Pattern.DOTALL);
   private static final Pattern BUTTON    = Pattern.compile("<button ([^>]*)>(.*?)</button>", Pattern.DOTALL);
   private static final Pattern ATTRIBUTE = Pattern.compile("([a-z-]+)=\"([^\"]*)\"");
   private static final String  TYPE      = "type:";
   private static final String  TURN      = "turn:";
   private static final String  SITE      = "https:";
   private static final String  BETWEEN   = ":";
   private static final String  TYPED     = "data-typed";
   private static final String  MACHINE   = "data-machine";
   private static final String  TURN_OF   = "data-turn";

   private HelpLinks_JavaDesktop() {
   }

   public static String of(final String page) {
      final Matcher body = BODY.matcher(page);
      final String  html = body.find() ? body.group(1) : page;
      return "<html><body>" + linked(SCRIPT.matcher(html).replaceAll("")) + "</body></html>";
   }

   private static String linked(final String html) {
      return BUTTON.matcher(html).replaceAll(button -> Matcher.quoteReplacement(linkOf(attributesOf(button.group(1)), button.group(2))));
   }

   private static Map<String, String> attributesOf(final String tag) {
      final Map<String, String> attributes = new HashMap<>();
      final Matcher             attribute  = ATTRIBUTE.matcher(tag);
      while (attribute.find()) {
         attributes.put(attribute.group(1), attribute.group(2));
      }
      return attributes;
   }

   private static String linkOf(final Map<String, String> attributes, final String text) {
      if (attributes.containsKey(TYPED)) {
         return anchor(TYPE + attributes.get(MACHINE) + BETWEEN + URLEncoder.encode(unescaped(attributes.get(TYPED)), StandardCharsets.UTF_8), text);
      }
      if (attributes.containsKey(TURN_OF)) {
         return anchor(TURN + attributes.get(TURN_OF), text);
      }
      return text;
   }

   private static String anchor(final String href, final String text) {
      return "<a href=\"" + href + "\">" + text + "</a>";
   }

   private static String unescaped(final String attribute) {
      return attribute.replace("&quot;", "\"").replace("&#13;", "\r").replace("&lt;", "<").replace("&gt;", ">").replace("&amp;", "&");
   }

   public static void follow(final String link, final HelpListener_JavaDesktop listener) {
      if (link.startsWith(TYPE)) {
         final String[] parts = link.substring(TYPE.length()).split(BETWEEN, 2);
         listener.type(Integer.parseInt(parts[0]), URLDecoder.decode(parts[1], StandardCharsets.UTF_8));
      }
      if (link.startsWith(TURN)) {
         listener.goToTheTurn(Integer.parseInt(link.substring(TURN.length())));
      }
      if (link.startsWith(SITE)) {
         listener.browse(link);
      }
   }

}
