package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.Objects;

public class TitledScreen {

   private AltoFrames _frames;
   private TitlePlace _title;

   public TitledScreen(final PageRect screen, final TitlePlace title) {
      this(AltoFrames.ofTheScreen(screen), title);
   }

   public TitledScreen(final AltoFrames frames, final TitlePlace title) {
      _frames = frames;
      _title  = title;
   }

   public final TitledScreen withFrames(final AltoFrames frames) {
      return new TitledScreen(frames, _title);
   }

   public final AltoFrames frames() {
      return _frames;
   }

   public final PageRect title() {
      return _title.titleOf(_frames.monitor());
   }

   public final double top() {
      return _frames.monitor().minY() - _title.spaceAbove();
   }

   public final boolean hasTurnedTitle() {
      return _title.isTurned();
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof TitledScreen)) {
         return false;
      }
      final TitledScreen other = (TitledScreen) object;
      return _title == other._title && _frames.equals(other._frames);
   }

   @Override
   public int hashCode() {
      int hash = System.identityHashCode(_title);
      hash = 31 * hash + Objects.hashCode(_frames);
      return hash;
   }

   public void dispose() {
   }

}
