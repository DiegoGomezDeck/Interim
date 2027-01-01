package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class BootKeysJSON {

   private static final String BOOT_KEYS = "bootKeys";

   private static boolean isEmptyList(final FlatJSONObject object) {
      return object.isList(BootKeysJSON.BOOT_KEYS) && object.list(BootKeysJSON.BOOT_KEYS).isEmpty();
   }

   public static List<String> read(final String owner, final FlatJSONObject object) {
      ArrayList<String> bootKeys = new ArrayList<>();
      if (!object.has(BootKeysJSON.BOOT_KEYS) || BootKeysJSON.isEmptyList(object)) {
         return bootKeys;
      }
      if (!object.isTextList(BootKeysJSON.BOOT_KEYS)) {
         throw new IllegalArgumentException(
               owner + " says " + BootKeysJSON.BOOT_KEYS + " " + object.said(BootKeysJSON.BOOT_KEYS) + ": it is a list of keys");
      }
      bootKeys = new ArrayList<>(object.textList(BootKeysJSON.BOOT_KEYS));
      for (int index = 0; index < SharedConversions.toInt(bootKeys.size()); index++) {
         final String bootKey = bootKeys.get(SharedConversions.toIndex(index));
         if (!BootKeyNames.isNamed(bootKey)) {
            throw new IllegalArgumentException(
                  owner + " has the boot key \"" + bootKey + "\": a boot reads only " + QuotedNames.listed(BootKeyNames.all()));
         }
      }
      return bootKeys;
   }

   public void dispose() {
   }

}
