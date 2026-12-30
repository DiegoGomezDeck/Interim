package com.consultar.interim.host.activity;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.words.Octal;

public class ActivityJSON {

   private static String booleanOf(boolean value) {
      return value ? "true" : "false";
   }

   private static String text(final String value) {
      return "\"" + value + "\"";
   }

   private static String groups(final AltoHardwareActivity activity) {
      String json = "";
      for (final String group : TaskGroup.all()) {
         json += (json.isEmpty() ? "" : ",")
               + ("{\"name\":" + ActivityJSON.text(group) + ",\"percent\":" + String.valueOf(activity.groupPercent(group)) + ",\"cycles\":"
                     + ActivityJSON.text(GroupedDigits.of(activity.groupCycles(group))) + "}");
      }
      return json;
   }

   private static String task(final AltoHardwareActivity activity, Task task) {
      return "{\"name\":" + ActivityJSON.text(TaskTitle.nameOf(task)) + ",\"title\":" + ActivityJSON.text(TaskTitle.of(task)) + ",\"group\":"
            + ActivityJSON.text(TaskGroup.of(task)) + ",\"cycles\":" + ActivityJSON.text(GroupedDigits.of(activity.taskCycles(task))) + "}";
   }

   private static String tasks(final AltoHardwareActivity activity) {
      String json = "";
      for (int number = 0; number < Tasks.COUNT; number++) {
         final Task task = Task.forValue(number);
         if (activity.isShown(task)) {
            json += (json.isEmpty() ? "" : ",") + ActivityJSON.task(activity, task);
         }
      }
      return json;
   }

   private static String drive(final String name, final DiabloLights lights) {
      return "{\"name\":" + ActivityJSON.text(name) + ",\"read\":" + ActivityJSON.booleanOf(lights.isReading()) + ",\"write\":"
            + ActivityJSON.booleanOf(lights.isWriting()) + ",\"seek\":" + ActivityJSON.booleanOf(lights.isSeeking()) + ",\"place\":["
            + ActivityJSON.place(lights) + "]}";
   }

   private static String place(final DiabloLights lights) {
      String json = "";
      for (final String part : HeadsPlace.of(lights)) {
         json += (json.isEmpty() ? "" : ",") + ActivityJSON.text(part);
      }
      return json;
   }

   private static String tridents(final AltoHardwareActivity activity) {
      String json = "";
      for (int drive = 0; drive < AltoHardwareActivity.TRIDENT_DRIVES; drive++) {
         if (activity.tridentLights(drive).isLoaded()) {
            json += (json.isEmpty() ? "" : ",") + ActivityJSON.trident(drive, activity.tridentLights(drive));
         }
      }
      return json;
   }

   private static String trident(int drive, final TridentLights lights) {
      return "{\"name\":" + ActivityJSON.text("Trident " + String.valueOf(drive)) + ",\"read\":" + ActivityJSON.booleanOf(lights.isReading())
            + ",\"write\":" + ActivityJSON.booleanOf(lights.isWriting()) + "}";
   }

   public static String of(final AltoHardwareActivity activity, boolean halted) {
      return "{\"halted\":" + ActivityJSON.booleanOf(halted) + ",\"groups\":[" + ActivityJSON.groups(activity) + "]" + ",\"tasks\":["
            + ActivityJSON.tasks(activity) + "]" + ",\"mpc\":" + ActivityJSON.text(Octal.text(activity.emulatorMPC())) + ",\"pc\":"
            + ActivityJSON.text(Octal.text(activity.novaPC())) + ",\"pcMoving\":" + ActivityJSON.booleanOf(activity.isNovaPCMoving())
            + ",\"drives\":[" + ActivityJSON.drive("DP0", activity.lights(DiskUnit.DP0)) + ","
            + ActivityJSON.drive("DP1", activity.lights(DiskUnit.DP1)) + "]" + ",\"tridents\":[" + ActivityJSON.tridents(activity) + "]" + ",\"dac\":"
            + ActivityJSON.text(GroupedDigits.of(activity.dacSamples())) + "}";
   }

   public void dispose() {
   }

}
