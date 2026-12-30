package com.consultar.interim.host.help;

public class TextScanner {

   private final String _text;
   private int          _position;

   public TextScanner(final String text) {
      _text     = text;
      _position = 0;
   }

   public final boolean atEnd() {
      return _position == _text.length();
   }

   public final boolean skip(final String expected) {
      final boolean found = _text.startsWith(expected, _position);
      if (found) {
         _position += expected.length();
      }
      return found;
   }

   public final String upTo(final String mark) {
      final int    found  = _text.indexOf(mark, _position);
      final int    end    = found == -1 ? _text.length() : found;
      final String passed = _text.substring(_position, _position + (end - _position));
      _position = end;
      return passed;
   }

   public final String through(final String mark) {
      final String passed = upTo(mark);
      skip(mark);
      return passed;
   }

   public final String next() {
      _position += 1;
      return _text.substring(_position - 1, _position - 1 + 1);
   }

   public void dispose() {
   }

}
