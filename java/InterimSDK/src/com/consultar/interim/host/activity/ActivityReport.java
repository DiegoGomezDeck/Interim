package com.consultar.interim.host.activity;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.panels.MarkedRun;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.microcode.Tasks;
import com.consultar.interim.words.Octal;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class ActivityReport {

   private ArrayList<ActivityGroup>  _groups;
   private ArrayList<ActivityDrive>  _drives;
   private String                    _ether;
   private ArrayList<ActivityDetail> _details;

   private static List<ActivityGroup> groupsOf(final AltoHardwareActivity activity) {
      ArrayList<ActivityGroup> groups = new ArrayList<>();
      for (final String group : TaskGroup.all()) {
         groups.add(new ActivityGroup(group, activity.groupPercent(group)));
      }
      return groups;
   }

   private static List<ActivityDrive> drivesOf(final AltoHardwareActivity activity) {
      ArrayList<ActivityDrive> drives = new ArrayList<>(
            Arrays.asList(ActivityReport.diablo("DP0", activity.lights(DiskUnit.DP0)), ActivityReport.diablo("DP1", activity.lights(DiskUnit.DP1))));
      for (int drive = 0; drive < AltoHardwareActivity.TRIDENT_DRIVES; drive++) {
         if (activity.tridentLights(drive).isLoaded()) {
            drives.add(ActivityReport.trident("Trident " + String.valueOf(drive), activity.tridentLights(drive)));
         }
      }
      return drives;
   }

   private static List<ActivityDetail> detailsOf(final AltoHardwareActivity activity) {
      ArrayList<ActivityDetail> details = new ArrayList<>();
      for (int number = 0; number < Tasks.COUNT; number++) {
         final Task task = Task.forValue(number);
         if (activity.isShown(task)) {
            details.add(new ActivityDetail(TaskTitle.nameOf(task), GroupedDigits.of(activity.taskCycles(task))));
         }
      }
      details.add(new ActivityDetail("Emulator MPC", Octal.text(activity.emulatorMPC())));
      details.add(new ActivityDetail("Nova PC", Octal.text(activity.novaPC())));
      details.add(new ActivityDetail("DAC samples", GroupedDigits.of(activity.dacSamples())));
      return details;
   }

   public static ActivityDrive diablo(final String name, final DiabloLights lights) {
      return new ActivityDrive(name,
            new ArrayList<>(Arrays.asList(MarkedRun.lamp("read", lights.isReading()), MarkedRun.lamp("write", lights.isWriting()),
                                          MarkedRun.lamp("seek", lights.isSeeking()))),
            HeadsPlace.of(lights).get(0));
   }

   public static ActivityDrive trident(final String name, final TridentLights lights) {
      return new ActivityDrive(name,
            new ArrayList<>(Arrays.asList(MarkedRun.lamp("read", lights.isReading()), MarkedRun.lamp("write", lights.isWriting()))), "");
   }

   public ActivityReport(final AltoHardwareActivity activity) {
      _groups  = new ArrayList<>(ActivityReport.groupsOf(activity));
      _drives  = new ArrayList<>(ActivityReport.drivesOf(activity));
      _ether   = GroupedDigits.of(activity.taskCycles(Task.ETHER)) + " cycles";
      _details = new ArrayList<>(ActivityReport.detailsOf(activity));
   }

   public final List<ActivityGroup> groups() {
      return _groups;
   }

   public final List<ActivityDrive> drives() {
      return _drives;
   }

   public final String ether() {
      return _ether;
   }

   public final List<ActivityDetail> details() {
      return _details;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof ActivityReport)) {
         return false;
      }
      final ActivityReport other = (ActivityReport) object;
      return _groups.equals(other._groups) && _drives.equals(other._drives) && Objects.equals(_ether, other._ether)
            && _details.equals(other._details);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_groups);
      hash = 31 * hash + Objects.hashCode(_drives);
      hash = 31 * hash + Objects.hashCode(_ether);
      hash = 31 * hash + Objects.hashCode(_details);
      return hash;
   }

   public void dispose() {
   }

}
