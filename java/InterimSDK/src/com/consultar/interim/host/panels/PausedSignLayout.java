package com.consultar.interim.host.panels;

public class PausedSignLayout {

   private final PageRect _uncovered;
   private final PageSize _sign;

   public PausedSignLayout(final PageRect uncovered, final PageSize sign) {
      _uncovered = uncovered;
      _sign      = sign;
   }

   public final boolean fits() {
      return _sign.width() <= _uncovered.width() && _sign.height() <= _uncovered.height();
   }

   public final PageRect frame() {
      return new PageRect(_uncovered.midX() - _sign.width() / 2, _uncovered.midY() - _sign.height() / 2, _sign.width(), _sign.height());
   }

   public void dispose() {
   }

}
