package com.consultar.interim.shared;

public class NamedSnapshot {

   private String _label;
   private String _name;
   private String _file;
   private String _help;

   public NamedSnapshot(final String label, final String name, final String file, final String help) {
      _label = label;
      _name  = name;
      _file  = file;
      _help  = help;
   }

   public NamedSnapshot(final NamedSnapshot other) {
      _label = other._label;
      _name  = other._name;
      _file  = other._file;
      _help  = other._help;
   }

   public final String label() {
      return _label;
   }

   public final String name() {
      return _name;
   }

   public final String file() {
      return _file;
   }

   public final String help() {
      return _help;
   }

   public final String fileIn(final String restricted) {
      return RestrictedPath.in(restricted, _file);
   }

   public void dispose() {
   }

}
