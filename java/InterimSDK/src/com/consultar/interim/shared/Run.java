package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class Run {

   private static final String UDP_CABLE = "udp";

   private final String                _file;
   private final String                _name;
   private final String                _description;
   private final String                _help;
   private final String                _screenshot;
   private final String                _systemName;
   private final String                _controlRAM;
   private final int                   _hostAddress;
   private final String                _ethernet;
   private final String                _drive0;
   private final String                _drive1;
   private final boolean               _featured;
   private final boolean               _printsOnDover;
   private final String                _utilityPort;
   private final boolean               _playsAudioDAC;
   private final ArrayList<String>     _topics;
   private final ArrayList<RunCommand> _commands;
   private final ArrayList<String>     _tridents;
   private final Background            _background;
   private final String                _power;
   private final String                _roms;
   private final ArrayList<String>     _bootKeys;

   private Run(final String file, final String name, final String description, final String help, final String screenshot, final String systemName,
               final String controlRAM, int hostAddress, final String ethernet, final String drive0, final String drive1, boolean featured,
               boolean printsOnDover, final String utilityPort, boolean playsAudioDAC, final List<String> topics, final List<RunCommand> commands,
               final List<String> tridents, final Background background, final String power, final String roms, final List<String> bootKeys) {
      _file          = file;
      _name          = name;
      _description   = description;
      _help          = help;
      _screenshot    = screenshot;
      _systemName    = systemName;
      _controlRAM    = controlRAM;
      _hostAddress   = hostAddress;
      _ethernet      = ethernet;
      _drive0        = drive0;
      _drive1        = drive1;
      _featured      = featured;
      _printsOnDover = printsOnDover;
      _utilityPort   = utilityPort;
      _playsAudioDAC = playsAudioDAC;
      _topics        = new ArrayList<>(topics);
      _commands      = new ArrayList<>(commands);
      _tridents      = new ArrayList<>(tridents);
      _background    = background;
      _power         = power;
      _roms          = roms;
      _bootKeys      = new ArrayList<>(bootKeys);
   }

   public static final String AUTO_AND_BUTTON = "auto+button";
   public static final String AUTO            = "auto";
   public static final String BUTTON          = "button";
   public static final String LOUDSPEAKER     = "loudspeaker";
   public static final String HYTYPE          = "hytype";

   public Run(final String file, final String name, final String description, final String help, final String screenshot, final String systemName,
              final String controlRAM, int hostAddress, final String ethernet, final String drive0, final String drive1, boolean featured,
              boolean printsOnDover, final String utilityPort, boolean playsAudioDAC, final List<String> topics, final List<RunCommand> commands,
              final List<String> tridents, final Background background, final String power, final String roms) {
      this(file, name, description, help, screenshot, systemName, controlRAM, hostAddress, ethernet, drive0, drive1, featured, printsOnDover,
            utilityPort, playsAudioDAC, topics, commands, tridents, background, power, roms, new ArrayList<>());
   }

   public final String file() {
      return _file;
   }

   public final String name() {
      return _name;
   }

   public final String description() {
      return _description;
   }

   @Override
   public String toString() {
      return description();
   }

   public final String help() {
      return _help;
   }

   public final String screenshot() {
      return _screenshot;
   }

   public final boolean hasScreenshot() {
      return !_screenshot.isEmpty();
   }

   public final String systemName() {
      return _systemName;
   }

   public final String controlRAM() {
      return _controlRAM;
   }

   public final int hostAddress() {
      return _hostAddress;
   }

   public final Run onHostAddress(int hostAddress) {
      return new Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, hostAddress, _ethernet, _drive0, _drive1, _featured,
            _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, _bootKeys);
   }

   public final Run onBackground(final Background background) {
      return new Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, _drive0, _drive1, _featured,
            _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, background, _power, _roms, _bootKeys);
   }

   public final String ethernet() {
      return _ethernet;
   }

   public final boolean isOnUDPCable() {
      return Objects.equals(_ethernet, Run.UDP_CABLE);
   }

   public final String drive0() {
      return _drive0;
   }

   public final boolean hasDrive0() {
      return !_drive0.isEmpty();
   }

   public final String drive1() {
      return _drive1;
   }

   public final boolean hasDrive1() {
      return !_drive1.isEmpty();
   }

   public final Run withPacks(final String drive0, final String drive1) {
      return new Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, drive0, drive1, _featured,
            _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, _bootKeys);
   }

   public final boolean featured() {
      return _featured;
   }

   public final boolean printsOnDover() {
      return _printsOnDover;
   }

   public final boolean hasLoudspeaker() {
      return Objects.equals(_utilityPort, Run.LOUDSPEAKER);
   }

   public final boolean printsOnHyType() {
      return Objects.equals(_utilityPort, Run.HYTYPE);
   }

   public final boolean prints() {
      return printsOnDover() || printsOnHyType();
   }

   public final boolean lastSheetOnTop() {
      return printsOnDover();
   }

   public final boolean playsAudioDAC() {
      return _playsAudioDAC;
   }

   public final boolean hasSound() {
      return hasLoudspeaker() || playsAudioDAC();
   }

   public final List<String> topics() {
      return _topics;
   }

   public final List<RunCommand> commands() {
      return _commands;
   }

   public final Background background() {
      return _background;
   }

   public final boolean startsByItself() {
      return !Objects.equals(_power, Run.BUTTON);
   }

   public final boolean hasPowerButton() {
      return !Objects.equals(_power, Run.AUTO);
   }

   public final List<String> bootKeys() {
      return _bootKeys;
   }

   public final Run withBootKeys(final List<String> bootKeys) {
      return new Run(_file, _name, _description, _help, _screenshot, _systemName, _controlRAM, _hostAddress, _ethernet, _drive0, _drive1, _featured,
            _printsOnDover, _utilityPort, _playsAudioDAC, _topics, _commands, _tridents, _background, _power, _roms, bootKeys);
   }

   public final String roms() {
      return _roms;
   }

   public final boolean hasOwnROMs() {
      return !_roms.isEmpty();
   }

   public final boolean hasTridentBoard() {
      return !_tridents.isEmpty();
   }

   public final List<String> tridents() {
      return _tridents;
   }

   public final String romFolderIn(final String folder, final String xeroxROMFolder) {
      return hasOwnROMs() ? RestrictedPath.in(folder, _roms) : xeroxROMFolder;
   }

   public final String drive0In(final String restricted) {
      return RestrictedPath.in(restricted, _drive0);
   }

   public final String drive1In(final String restricted) {
      return RestrictedPath.in(restricted, _drive1);
   }

   public final List<String> tridentsIn(final String restricted) {
      ArrayList<String> tridents = new ArrayList<>();
      for (int drive = 0; drive < SharedConversions.toInt(_tridents.size()); drive++) {
         final String trident = _tridents.get(SharedConversions.toIndex(drive));
         tridents.add(BlankTridentPack.isNamed(trident) ? trident : RestrictedPath.in(restricted, trident));
      }
      return tridents;
   }

   public final String screenshotIn(final String folder) {
      return RestrictedPath.in(folder, _screenshot);
   }

   public final List<String> missingPacksIn(final String restricted, ResourceFiles files) {
      ArrayList<String> missing = new ArrayList<>();
      if (!RestrictedPath.isIn(restricted, _drive0, files)) {
         missing.add(_drive0);
      }
      if (!RestrictedPath.isIn(restricted, _drive1, files)) {
         missing.add(_drive1);
      }
      for (int drive = 0; drive < SharedConversions.toInt(_tridents.size()); drive++) {
         final String trident = _tridents.get(SharedConversions.toIndex(drive));
         if (!BlankTridentPack.isNamed(trident) && !RestrictedPath.isIn(restricted, trident, files)) {
            missing.add(trident);
         }
      }
      return missing;
   }

   public final boolean isAvailableIn(final String restricted, ResourceFiles files) {
      return missingPacksIn(restricted, files).isEmpty();
   }

   public final boolean hasScreenshotIn(final String folder, ResourceFiles files) {
      return hasScreenshot() && RestrictedPath.isIn(folder, _screenshot, files);
   }

   public void dispose() {
   }

}
