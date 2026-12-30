package com.consultar.interim.host.help;

public class MainSteps {

   private static final String FOLD = "<details";
   private static final String FOLD_END = "</details>";
   private static final String STEPS = "<ol>";
   private static final String STEPS_END = "\n</ol>";

   private final String _html;

   private static String firstUnfoldedIn(TextScanner scanner) {
      int folds = 0;
      while (!scanner.atEnd()) {
         if (scanner.skip(MainSteps.FOLD)) {
            folds++;
         }
         else
            if (scanner.skip(MainSteps.FOLD_END)) {
               folds--;
            }
            else
               if (folds == 0 && scanner.skip(MainSteps.STEPS)) {
                  return MainSteps.STEPS + scanner.upTo(MainSteps.STEPS_END) + MainSteps.STEPS_END;
               }
               else {
                  scanner.next();
               }
      }
      return "";
   }

   public MainSteps(final String fragment) {
      _html = MainSteps.firstUnfoldedIn(new TextScanner(fragment));
   }

   public final String html() {
      return _html;
   }

   public void dispose() {
   }

}
