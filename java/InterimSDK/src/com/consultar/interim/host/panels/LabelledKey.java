package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;

public class LabelledKey {

   private final AltoKey _key;
   private final String  _label;
   private final double  _width;

   public LabelledKey(AltoKey key, final String label, double width) {
      _key   = key;
      _label = label;
      _width = width;
   }

   public final AltoKey key() {
      return _key;
   }

   public final String label() {
      return _label;
   }

   public final double width() {
      return _width;
   }

   public void dispose() {
   }

}
