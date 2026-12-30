package com.consultar.interim.host.panels;

import com.consultar.interim.host.session.Speed;
import com.consultar.interim.host.session.SpeedText;

public class AltoStatus {

   private String  _text;
   private String  _state;
   private boolean _isWarning;
   private boolean _isHalted;

   public AltoStatus() {
      _text      = InfoText.running();
      _state     = InfoText.running();
      _isWarning = false;
      _isHalted  = false;
   }

   public final void showPower(boolean on) {
      _text      = on ? InfoText.running() : InfoText.off();
      _state     = _text;
      _isWarning = false;
      _isHalted  = false;
   }

   public final void showSpeed(final Speed speed) {
      if (_isHalted) {
         return;
      }
      _text      = SpeedText.withFrameTime(speed);
      _isWarning = speed.isBelowRealTime();
   }

   public final void showHalt(final String reason, long cycles) {
      _text      = InfoText.halted(reason, cycles);
      _state     = InfoText.halted();
      _isWarning = true;
      _isHalted  = true;
   }

   public final String text() {
      return _text;
   }

   public final String state() {
      return _state;
   }

   public final boolean isWarning() {
      return _isWarning;
   }

   public void dispose() {
   }

}
