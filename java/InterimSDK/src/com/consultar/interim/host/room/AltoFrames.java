package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.Objects;

public class AltoFrames {

   private final PageRect _body;
   private final PageRect _monitor;
   private final PageRect _base;
   private final PageRect _side;
   private final PageRect _screen;
   private final PageRect _group;

   private AltoFrames(final PageRect body, final PageRect monitor, final PageRect base, final PageRect side, final PageRect screen,
                      final PageRect group) {
      _body    = body;
      _monitor = monitor;
      _base    = base;
      _side    = side;
      _screen  = screen;
      _group   = group;
   }

   public AltoFrames(final PageRect body, final PageRect monitor, final PageRect base, final PageRect side, final PageRect screen) {
      this(body, monitor, base, side, screen, body);
   }

   public static AltoFrames ofTheScreen(final PageRect screen) {
      return new AltoFrames(screen, screen, screen, screen, screen);
   }

   public final AltoFrames withGroup(final PageRect group) {
      return new AltoFrames(_body, _monitor, _base, _side, _screen, group);
   }

   public final PageRect group() {
      return _group;
   }

   public final PageRect body() {
      return _body;
   }

   public final PageRect monitor() {
      return _monitor;
   }

   public final PageRect base() {
      return _base;
   }

   public final PageRect side() {
      return _side;
   }

   public final PageRect screen() {
      return _screen;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof AltoFrames)) {
         return false;
      }
      final AltoFrames other = (AltoFrames) object;
      return _body.equals(other._body) && _screen.equals(other._screen) && _group.equals(other._group);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_body);
      hash = 31 * hash + Objects.hashCode(_screen);
      hash = 31 * hash + Objects.hashCode(_group);
      return hash;
   }

   public void dispose() {
   }

}
