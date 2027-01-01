package com.consultar.interim.host.setup;

import com.consultar.interim.shared.FlatJSONObject;
import com.consultar.interim.shared.SetupJSON;
import com.consultar.interim.shared.SetupValues;
import java.util.ArrayList;
import java.util.List;

public class KeptSetup {

   private static final String SETUP       = "setup";
   private static final String SKIPS_SETUP = "skipsSetup";
   private static final String ANSWERED    = "answered";
   private static final String SEPARATOR   = ", ";

   private SetupValues            _values;
   private boolean                _skips;
   private ArrayList<SetupValues> _answered;

   private KeptSetup(final SetupValues values, boolean skips, final List<SetupValues> answered) {
      _values   = values;
      _skips    = skips;
      _answered = new ArrayList<>(answered);
   }

   private static KeptSetup in(final FlatJSONObject record) {
      final SetupValues values = SetupJSON.proposedIn(record);
      return values.isEmpty() ? KeptSetup.none()
            : new KeptSetup(values.over(SetupValues.ofInterim()), !record.isBoolean(KeptSetup.SKIPS_SETUP) || record.flag(KeptSetup.SKIPS_SETUP),
                  KeptSetup.answeredIn(record));
   }

   private static List<SetupValues> answeredIn(final FlatJSONObject record) {
      ArrayList<SetupValues> answered = new ArrayList<>();
      if (record.isList(KeptSetup.ANSWERED)) {
         for (final FlatJSONObject proposal : record.list(KeptSetup.ANSWERED)) {
            answered.add(SetupJSON.read(proposal));
         }
      }
      return answered;
   }

   private String answeredText() {
      String text = "";
      for (final SetupValues proposal : _answered) {
         text += (text.isEmpty() ? "" : KeptSetup.SEPARATOR) + SetupJSON.textOf(proposal);
      }
      return text;
   }

   public static KeptSetup none() {
      return new KeptSetup(new SetupValues(), true, new ArrayList<>());
   }

   public static KeptSetup read(final String text) {
      try {
         return KeptSetup.in(new FlatJSONObject(text));
      }
      catch (final IllegalArgumentException unreadable) {
         return KeptSetup.none();
      }
   }

   public final boolean isEmpty() {
      return _values.isEmpty();
   }

   public final SetupValues values() {
      return _values;
   }

   public final boolean skips() {
      return _skips;
   }

   public final boolean hasAnswered(final SetupValues proposal) {
      for (final SetupValues answered : _answered) {
         if (answered.areThoseOf(proposal)) {
            return true;
         }
      }
      return false;
   }

   public final KeptSetup with(final SetupValues values, boolean skips) {
      return new KeptSetup(values.over(SetupValues.ofInterim()), skips, _answered);
   }

   public final KeptSetup answering(final SetupValues proposal) {
      if (proposal.isEmpty() || hasAnswered(proposal)) {
         return this;
      }
      ArrayList<SetupValues> answered = new ArrayList<>(_answered);
      answered.add(proposal);
      return new KeptSetup(_values, _skips, answered);
   }

   public final String text() {
      final String skips = _skips ? "true" : "false";
      return "{\"" + KeptSetup.SETUP + "\": " + SetupJSON.textOf(_values) + ", \"" + KeptSetup.SKIPS_SETUP + "\": " + skips + ", \""
            + KeptSetup.ANSWERED + "\": [" + answeredText() + "]}";
   }

   public void dispose() {
   }

}
