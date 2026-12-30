package com.consultar.interim.host.credits;

public class Credit {

   private String _name;
   private String _contribution;
   private String _link;

   public Credit(final String name, final String contribution, final String link) {
      _name         = name;
      _contribution = contribution;
      _link         = link;
   }

   public final String name() {
      return _name;
   }

   public final String contribution() {
      return _contribution;
   }

   public final String link() {
      return _link;
   }

   public void dispose() {
   }

}
