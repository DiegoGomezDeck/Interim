package com.consultar.interim.host.setup;

import com.consultar.interim.shared.SetupSetting;
import com.consultar.interim.shared.SetupValues;
import java.util.Objects;

public class RoomSetup {

   private final KeptSetup   _kept;
   private final SetupValues _last;
   private final SetupValues _proposal;

   private SetupValues silencedValues() {
      SetupValues silenced = new SetupValues();
      for (final SetupSetting setting : SetupSetting.all()) {
         if (staysOff(setting.name())) {
            silenced = silenced.withSwitch(setting.name(), false);
         }
      }
      return silenced;
   }

   public RoomSetup(final KeptSetup kept, final SetupValues last, final SetupValues proposal) {
      _kept     = kept;
      _last     = last;
      _proposal = proposal;
   }

   public final SetupValues values() {
      return _kept.isEmpty() ? silencedValues().over(_proposal).over(_last).over(SetupValues.ofInterim()) : _kept.values();
   }

   public final SetupValues taking(final SetupValues chosen) {
      return _proposal.over(chosen);
   }

   public final SetupOrigin origin() {
      if (!_kept.isEmpty()) {
         return SetupOrigin.YOURS;
      }
      if (!_proposal.isEmpty()) {
         return SetupOrigin.PROPOSED;
      }
      return _last.isEmpty() ? SetupOrigin.INTERIM : SetupOrigin.LAST_DEMO;
   }

   public final boolean asks() {
      return _kept.isEmpty() || !_kept.skips() || (differences() > 0 && !_kept.hasAnswered(_proposal));
   }

   public final boolean skips() {
      return _kept.skips();
   }

   public final SetupValues proposal() {
      return _proposal;
   }

   public final boolean differs(final String setting) {
      return !_kept.isEmpty() && _proposal.has(setting) && !Objects.equals(_proposal.word(setting), _kept.values().word(setting));
   }

   public final int differences() {
      int differences = 0;
      for (final SetupSetting setting : SetupSetting.all()) {
         if (differs(setting.name())) {
            differences++;
         }
      }
      return differences;
   }

   public final boolean staysOff(final String setting) {
      final boolean isOrnament = Objects.equals(setting, SetupSetting.HARDWARE_SOUND) || Objects.equals(setting, SetupSetting.FANS_AND_MOTORS);
      return isOrnament && _kept.isEmpty() && _last.has(setting) && !_last.isOn(setting) && _proposal.has(setting) && _proposal.isOn(setting);
   }

   public final KeptSetup started(final SetupValues values, boolean skips) {
      return _kept.with(values, skips).answering(_proposal);
   }

   public void dispose() {
   }

}
