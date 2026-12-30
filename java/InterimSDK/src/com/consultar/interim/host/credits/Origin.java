package com.consultar.interim.host.credits;

public class Origin {

   private String _path;
   private String _name;
   private String _site;
   private String _account;
   private String _link;

   public Origin(final String path, final String name, final String site, final String account, final String link) {
      _path    = path;
      _name    = name;
      _site    = site;
      _account = account;
      _link    = link;
   }

   public final String path() {
      return _path;
   }

   public final String name() {
      return _name;
   }

   public final String site() {
      return _site;
   }

   public final String account() {
      return _account;
   }

   public final String link() {
      return _link;
   }

   public void dispose() {
   }

}
