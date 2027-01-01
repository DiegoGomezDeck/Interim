package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.TreeMap;

public class FlatJSONObject {

   private static final String NULL_WORD                    = "null";
   private static final String TRUE_WORD                    = "true";
   private static final String FALSE_WORD                   = "false";
   private static final String LOWERCASE_HEXADECIMAL_DIGITS = "0123456789abcdef";
   private static final String UPPERCASE_HEXADECIMAL_DIGITS = "0123456789ABCDEF";
   private static final String A_LIST                       = "a list";
   private static final String AN_OBJECT                    = "an object";
   private static final String MEMBER_SEPARATOR             = ",";
   private static final int    NOT_HEXADECIMAL              = -1;
   private static final int    UNICODE_DIGITS               = 4;

   private final String                          _json;
   private int                                   _at;
   private int                                   _firstMember;
   private TreeMap<String, String>               _texts;
   private TreeMap<String, Boolean>              _nulls;
   private TreeMap<String, Boolean>              _booleans;
   private TreeMap<String, List<FlatJSONObject>> _lists;
   private TreeMap<String, List<String>>         _textLists;
   private TreeMap<String, List<FlatJSONObject>> _objects;
   private TreeMap<String, Integer>              _starts;
   private TreeMap<String, Integer>              _ends;

   private FlatJSONObject(final String json, int at) {
      _json        = json;
      _at          = at;
      _firstMember = at;
      _texts       = new TreeMap<>();
      _nulls       = new TreeMap<>();
      _booleans    = new TreeMap<>();
      _lists       = new TreeMap<>();
      _textLists   = new TreeMap<>();
      _objects     = new TreeMap<>();
      _starts      = new TreeMap<>();
      _ends        = new TreeMap<>();
      readObject();
   }

   private void readObject() {
      skipWhitespace();
      expect('{');
      _firstMember = _at;
      skipWhitespace();
      if (isAt('}')) {
         _at++;
      }
      else {
         readMember();
      }
   }

   private void expectTheEnd() {
      skipWhitespace();
      if (!isAtEnd()) {
         refuse("expected the end");
      }
   }

   private void readMember() {
      skipWhitespace();
      final String key = readString();
      skipWhitespace();
      expect(':');
      skipWhitespace();
      _starts.put(key, _at);
      readValue(key);
      _ends.put(key, _at);
      skipWhitespace();
      if (isAt(',')) {
         _at++;
         readMember();
      }
      else if (isAt('}')) {
         _at++;
      }
      else {
         refuse("expected , or }");
      }
   }

   private void readValue(final String key) {
      forget(key);
      if (isAt('"')) {
         _texts.put(key, readString());
      }
      else if (isAtWord(FlatJSONObject.NULL_WORD)) {
         skip(FlatJSONObject.NULL_WORD);
         _nulls.put(key, true);
      }
      else if (isAtWord(FlatJSONObject.TRUE_WORD)) {
         skip(FlatJSONObject.TRUE_WORD);
         _booleans.put(key, true);
      }
      else if (isAtWord(FlatJSONObject.FALSE_WORD)) {
         skip(FlatJSONObject.FALSE_WORD);
         _booleans.put(key, false);
      }
      else if (isAt('[')) {
         readList(key);
      }
      else if (isAt('{')) {
         _objects.get(key).add(readElement());
      }
      else {
         refuse("expected a string, true, false, null, an object or a list");
      }
   }

   private void readList(final String key) {
      expect('[');
      skipWhitespace();
      if (isAt(']')) {
         _at++;
         _lists.put(key, new ArrayList<>());
      }
      else if (isAt('"')) {
         _textLists.put(key, readTexts());
      }
      else {
         _lists.put(key, readElements());
      }
   }

   private FlatJSONObject readElement() {
      final FlatJSONObject element = new FlatJSONObject(_json, _at);
      _at = element._at;
      return element;
   }

   private List<FlatJSONObject> readElements() {
      ArrayList<FlatJSONObject> elements = new ArrayList<>();
      boolean                   more     = true;
      while (more) {
         skipWhitespace();
         elements.add(readElement());
         more = readsAnotherElement();
      }
      return elements;
   }

   private List<String> readTexts() {
      ArrayList<String> texts = new ArrayList<>();
      boolean           more  = true;
      while (more) {
         skipWhitespace();
         texts.add(readString());
         more = readsAnotherElement();
      }
      return texts;
   }

   private boolean readsAnotherElement() {
      skipWhitespace();
      final boolean another = isAt(',');
      if (!another && !isAt(']')) {
         refuse("expected , or ]");
      }
      _at++;
      return another;
   }

   private void forget(final String key) {
      _texts.remove(key);
      _nulls.remove(key);
      _booleans.remove(key);
      _lists.remove(key);
      _textLists.remove(key);
      _objects.remove(key);
   }

   private String readString() {
      expect('"');
      String text = "";
      while (!isAt('"')) {
         if (isAtEnd()) {
            refuse("the text does not end");
         }
         if (isAt('\\')) {
            text += readEscape();
         }
         else if (SharedConversions.isControl(current())) {
            refuse("a control character in a string");
         }
         else {
            text += current();
            _at++;
         }
      }
      _at++;
      return text;
   }

   private String readEscape() {
      final int escape = _at;
      _at++;
      final char code = isAtEnd() ? '\\' : current();
      _at++;
      String text = "";
      switch (code) {
      case '"':
      case '\\':
      case '/':
         text += code;
         break;
      case 'b':
         text += '\u0008';
         break;
      case 'f':
         text += '\u000c';
         break;
      case 'n':
         text += '\n';
         break;
      case 'r':
         text += '\r';
         break;
      case 't':
         text += '\t';
         break;
      case 'u':
         text += FlatJSONObject.utf8Of(readHexadecimal());
         break;
      default:
         refuseAt("unknown escape \\" + code, escape);
      }
      return text;
   }

   private int readHexadecimal() {
      final int digits    = _at;
      int       character = 0;
      for (int digit = 0; digit < FlatJSONObject.UNICODE_DIGITS; digit++) {
         final int value = isAtEnd() ? FlatJSONObject.NOT_HEXADECIMAL : FlatJSONObject.hexadecimalValueOf(current());
         if (value == FlatJSONObject.NOT_HEXADECIMAL) {
            refuseAt("expected 4 hexadecimal digits", digits);
         }
         character = character * 16 + value;
         _at++;
      }
      return character;
   }

   private static int hexadecimalValueOf(char digit) {
      final int lowercase = FlatJSONObject.LOWERCASE_HEXADECIMAL_DIGITS.indexOf(digit);
      if (lowercase != -1) {
         return SharedConversions.toInt(lowercase);
      }
      final int uppercase = FlatJSONObject.UPPERCASE_HEXADECIMAL_DIGITS.indexOf(digit);
      if (uppercase != -1) {
         return SharedConversions.toInt(uppercase);
      }
      return FlatJSONObject.NOT_HEXADECIMAL;
   }

   private static String utf8Of(int character) {
      String text = "";
      if (character < 0x80) {
         text += SharedConversions.charOf(character);
      }
      else if (character < 0x800) {
         text += SharedConversions.charOf(0xC0 | (character >> 6));
         text += SharedConversions.charOf(0x80 | (character & 0x3F));
      }
      else {
         text += SharedConversions.charOf(0xE0 | (character >> 12));
         text += SharedConversions.charOf(0x80 | ((character >> 6) & 0x3F));
         text += SharedConversions.charOf(0x80 | (character & 0x3F));
      }
      return text;
   }

   private void expect(char token) {
      if (!isAt(token)) {
         refuse("expected " + token);
      }
      _at++;
   }

   private boolean isAt(char token) {
      return !isAtEnd() && current() == token;
   }

   private boolean isAtWord(final String word) {
      return _json.startsWith(word, SharedConversions.toIndex(_at));
   }

   private boolean isAtEnd() {
      return _at >= length();
   }

   private char current() {
      return _json.charAt(SharedConversions.toIndex(_at));
   }

   private int length() {
      return SharedConversions.toInt(_json.length());
   }

   private void skip(final String word) {
      _at += SharedConversions.toInt(word.length());
   }

   private void skipWhitespace() {
      while (isAt(' ') || isAt('\t') || isAt('\n') || isAt('\r')) {
         _at++;
      }
   }

   private void refuse(final String reason) {
      refuseAt(reason, _at);
   }

   private void refuseAt(final String reason, int at) {
      throw new IllegalArgumentException(reason + " at character " + String.valueOf(at + 1));
   }

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   public FlatJSONObject(final String json) {
      _json        = json;
      _at          = 0;
      _firstMember = 0;
      _texts       = new TreeMap<>();
      _nulls       = new TreeMap<>();
      _booleans    = new TreeMap<>();
      _lists       = new TreeMap<>();
      _textLists   = new TreeMap<>();
      _objects     = new TreeMap<>();
      _starts      = new TreeMap<>();
      _ends        = new TreeMap<>();
      readObject();
      expectTheEnd();
   }

   public final boolean has(final String key) {
      return _texts.containsKey(key) || isNull(key) || isBoolean(key) || isList(key) || isTextList(key) || isObject(key);
   }

   public final boolean isNull(final String key) {
      return _nulls.containsKey(key);
   }

   public final boolean isBoolean(final String key) {
      return _booleans.containsKey(key);
   }

   public final boolean flag(final String key) {
      return _booleans.get(key);
   }

   public final String text(final String key) {
      return _texts.get(key);
   }

   public final String textOr(final String key, final String otherwise) {
      if (!_texts.containsKey(key) || _texts.get(key).isEmpty()) {
         return otherwise;
      }
      return _texts.get(key);
   }

   public final boolean isList(final String key) {
      return _lists.containsKey(key);
   }

   public final List<FlatJSONObject> list(final String key) {
      return _lists.get(key);
   }

   public final boolean isTextList(final String key) {
      return _textLists.containsKey(key);
   }

   public final List<String> textList(final String key) {
      return _textLists.get(key);
   }

   public final boolean isObject(final String key) {
      return _objects.containsKey(key);
   }

   public final FlatJSONObject object(final String key) {
      return _objects.get(key).get(0);
   }

   public final boolean hasText(final String key) {
      return _texts.containsKey(key) && !_texts.get(key).isEmpty();
   }

   public final String said(final String key) {
      if (isList(key) || isTextList(key)) {
         return FlatJSONObject.A_LIST;
      }
      if (isObject(key)) {
         return FlatJSONObject.AN_OBJECT;
      }
      if (isNull(key)) {
         return FlatJSONObject.NULL_WORD;
      }
      if (isBoolean(key)) {
         return flag(key) ? FlatJSONObject.TRUE_WORD : FlatJSONObject.FALSE_WORD;
      }
      return FlatJSONObject.quoted(text(key));
   }

   public final String with(final String key, final String value) {
      final int    start     = has(key) ? _starts.get(key) : _firstMember;
      final int    end       = has(key) ? _ends.get(key) : _firstMember;
      final String member    = has(key) ? value : FlatJSONObject.quoted(key) + ": " + value;
      final String separator = has(key) || _starts.isEmpty() ? "" : FlatJSONObject.MEMBER_SEPARATOR;
      return _json.substring(0, 0 + SharedConversions.toIndex(start)) + member + separator + _json.substring(SharedConversions.toIndex(end));
   }

   public void dispose() {
   }

}
