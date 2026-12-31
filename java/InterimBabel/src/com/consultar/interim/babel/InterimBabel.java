package com.consultar.interim.babel;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.function.*;
import java.util.stream.*;
import com.consultar.babel.ast.*;
import com.consultar.babel.configurations.*;
import com.consultar.babel.converter.*;
import com.consultar.babel.parser.*;
import com.consultar.babel.rules.*;

public class InterimBabel {

   private static final Path   CPP              = Paths.get("cpp");
   private static final Path   CORE             = CPP.resolve("Interim");
   private static final Path   SHARED           = CPP.resolve("InterimShared");
   private static final Path   HOST             = CPP.resolve("InterimHost");
   private static final Path   PLATFORM         = CPP.resolve("InterimPlatform");
   private static final String CORE_PACKAGE     = "com.consultar.interim";
   private static final String SHARED_PACKAGE   = CORE_PACKAGE + ".shared";
   private static final String HOST_PACKAGE     = CORE_PACKAGE + ".host";
   private static final String PLATFORM_PACKAGE = CORE_PACKAGE + ".platform";
   private static final Path   SDK_SOURCES      = Paths.get("java", "InterimSDK", "src");

   private static final Set<String> WITH_THREADS_OF_THE_PLATFORM = Set.of("audio/LockedAudioSink", "audio/LockedRoomSpeakers", "audio/LockedSpeaker", "hardwaresound/LockedHardwareNoises",
         "hardwaresound/LockedHardwareSound", "log/RoomLog", "room/AltoThreads", "room/FrameTimers", "room/LaneLock", "room/LaneLocks", "room/LaneThread", "room/LaneThreads", "room/TurnBell");
   private static final Set<String> WITH_RANDOM_OF_THE_PLATFORM  = Set.of("session/DeviceRandomSource");
   private static final Set<String> WITH_BYTES_OF_AN_IMAGE       = Set.of("screen/EightPointsRGBA", "screen/ScreenRGBA");
   private static final Set<String> SNAPSHOTS_OF_THE_PLATFORM    = Set.of("files/InstalledPROMs", "files/PackImage", "files/TridentPackFiles", "running/RoomStart",
         "running/RunPacks", "running/RunSession", "running/RunSessions", "running/StartFromScratch", "running/StartFromSnapshot", "snapshots/CompressedSnapshot",
         "snapshots/KeptPROMs", "snapshots/MachineHardware", "snapshots/MachineSnapshot", "snapshots/NamedBlocks", "snapshots/OriginalPacks",
         "snapshots/PackChanges", "snapshots/RoomFile", "snapshots/RoomSnapshot", "snapshots/RoomSnapshots", "snapshots/SnapshotContents");
   private static final Set<String> WRITTEN_IN_JAVA              = Set.of("files/Bytes", "files/Deflater", "files/DiskPackFile", "files/Inflater",
         "files/LocalResourceFiles", "files/PROMImageFiles", "files/ROMFolderPROMs", "files/TridentPackFile", "hashing/CRC32", "snapshots/SnapshotBytes");

   private static final TypeRule SORTED_MAP = TypeRule.typeRule("std::map", //
                                                                TypeRule.javaType("java.util.Map"), //
                                                                TypeRule.implementation("java.util.TreeMap") //
   );

   private static ParserOptions createParserOptions(final Path root) throws IOException {
      final List<String>      defines           = List.of();
      final List<Path>        includes          = List.of(CORE, SHARED, HOST, PLATFORM);
      final ConditionalMacros conditionalMacros = new ConditionalMacros("C_CODE", "JAVA_CODE");
      final ClangWarnings     clangWarnings     = ClangWarnings.FAIL;
      final List<String>      warningFlags      = WarningFlags.read(root.resolve(CPP.resolve("warning-flags.rsp")));
      final CppLong           cppLong           = CppLong.FAIL;
      final boolean           logParsing        = false;
      return new ParserOptions(defines, includes, conditionalMacros, clangWarnings, warningFlags, cppLong, logParsing);
   }

   private static TranslationOptions createTranslationOptions() {
      final BabelRules         rules          = StdRules.RULES.withReplaced(TypeRules.MAP, SORTED_MAP);
      final JavaConventions    conventions    = new JavaConventions("dispose", ToString.from("description"),
            new SameNameSourceConvention("GlobalMembers"));
      final BabelOptimizations optimizations  = new BabelOptimizations().omitsSuperfluousDispose();
      final Path               words          = CORE.resolve("words");
      final List<Path>         castExemptions = List.of(words.resolve("Conversions.hpp"), words.resolve("Conversions.cpp"),
            SHARED.resolve("SharedConversions.hpp"), SHARED.resolve("SharedConversions.cpp"));
      return new TranslationOptions(rules, conventions, optimizations, castExemptions);
   }

   private static OutputOptions createOutputOptions(final String javaPackage) {
      final Path                          results         = resultsFolderOf(javaPackage);
      final String                        indentationUnit = "   ";
      final Map<String, Supplier<String>> replacements    = Map.of();
      return new OutputOptions(results, indentationUnit, replacements);
   }

   private static Path resultsFolderOf(final String javaPackage) {
      return SDK_SOURCES.resolve(javaPackage.replace('.', File.separatorChar));
   }

   private static String javaPackageOf(final Path folder) {
      if (folder.startsWith(HOST)) {
         return javaPackageOf(HOST_PACKAGE, HOST.relativize(folder));
      }
      if (folder.startsWith(PLATFORM)) {
         return javaPackageOf(PLATFORM_PACKAGE, PLATFORM.relativize(folder));
      }
      if (folder.startsWith(SHARED)) {
         return javaPackageOf(SHARED_PACKAGE, SHARED.relativize(folder));
      }
      return javaPackageOf(CORE_PACKAGE, CORE.relativize(folder));
   }

   private static String javaPackageOf(final String rootPackage, final Path relative) {
      if (relative.toString().isEmpty()) {
         return rootPackage;
      }
      final StringBuilder javaPackage = new StringBuilder(rootPackage);
      for (final Path name : relative) {
         javaPackage.append('.').append(name);
      }
      return javaPackage.toString();
   }

   private static List<Path> foldersUnder(final Path root, final Path top) throws IOException {
      try (Stream<Path> paths = Files.walk(root.resolve(top))) {
         return paths.filter(Files::isDirectory).map(root::relativize).sorted().collect(Collectors.toList());
      }
   }

   private static List<Path> convertedFolders(final Path root) throws IOException {
      final List<Path> folders = new ArrayList<>(foldersUnder(root, CORE));
      folders.addAll(foldersUnder(root, SHARED));
      folders.addAll(foldersUnder(root, HOST));
      folders.addAll(foldersUnder(root, PLATFORM));
      return folders;
   }

   private static List<BabelPackage> createPackages(final List<Path> folders) {
      final List<BabelPackage> packages = new ArrayList<>(folders.size());
      for (final Path folder : folders) {
         packages.add(new BabelPackage(folder, javaPackageOf(folder)));
      }
      return packages;
   }

   private static List<Path> sourcesOf(final Path root, final Path folder) throws IOException {
      return ProjectSources.of(root.resolve(folder)).stream().filter(source -> isConverted(root, source)).collect(Collectors.toList());
   }

   private static boolean isConverted(final Path root, final Path source) {
      if (source.startsWith(root.resolve(PLATFORM))) {
         return SNAPSHOTS_OF_THE_PLATFORM.contains(nameIn(root.resolve(PLATFORM), source));
      }
      if (!source.startsWith(root.resolve(HOST))) {
         return true;
      }
      final String name = nameIn(root.resolve(HOST), source);
      return Stream.of(WITH_THREADS_OF_THE_PLATFORM, WITH_RANDOM_OF_THE_PLATFORM, WITH_BYTES_OF_AN_IMAGE)
                   .noneMatch(names -> names.contains(name));
   }

   private static String nameIn(final Path top, final Path source) {
      return top.relativize(source).toString().replace(File.separatorChar, '/').replaceFirst("\\.[ch]pp$", "");
   }

   private static List<Path> headersWrittenInJava(final Path root) {
      return WRITTEN_IN_JAVA.stream().sorted().map(name -> root.resolve(PLATFORM).resolve(name + ".hpp")).collect(Collectors.toList());
   }

   private static List<Path> sourcesOutside(final Path root, final List<Path> folders, final Path folder) throws IOException {
      final List<Path> sources = new ArrayList<>();
      for (final Path each : folders) {
         if (!each.equals(folder)) {
            sources.addAll(sourcesOf(root, each));
         }
      }
      sources.addAll(headersWrittenInJava(root));
      return sources;
   }

   private static BabelConfiguration createConfiguration(final Path root, final List<Path> folders, final Path folder) throws IOException {
      final String             javaPackage        = javaPackageOf(folder);
      final List<BabelPackage> packages           = createPackages(folders);
      final List<Path>         sources            = sourcesOf(root, folder);
      final List<Path>         referencedSources  = sourcesOutside(root, folders, folder);
      final ParserOptions      parserOptions      = createParserOptions(root);
      final TranslationOptions translationOptions = createTranslationOptions();
      final OutputOptions      outputOptions      = createOutputOptions(javaPackage);
      return new BabelConfiguration(root, packages, sources, referencedSources, parserOptions, translationOptions, outputOptions);
   }

   private static void convert(final Path root, final List<Path> folders, final Path folder) throws IOException {
      if (sourcesOf(root, folder).isEmpty()) {
         return;
      }
      final String javaPackage = javaPackageOf(folder);
      System.out.println("\n- " + folder + " -> " + javaPackage);
      Files.createDirectories(root.resolve(resultsFolderOf(javaPackage)));
      CppToJava.convert(createConfiguration(root, folders, folder));
   }

   private static List<Path> foldersToConvert(final String[] args, final List<Path> folders) {
      if (args.length == 1) {
         return folders;
      }
      return Arrays.stream(args, 1, args.length).map(Paths::get).collect(Collectors.toList());
   }

   public static void main(final String[] args) throws Exception {
      System.out.println("InterimBabel 0.1");
      System.out.println("-----------------");

      if (args.length < 1) {
         throw new RuntimeException("Usage: InterimBabel <Interim root folder> [<core, shared or host folder>...]");
      }

      final Path       root    = Paths.get(args[0]).toAbsolutePath().normalize();
      final List<Path> folders = convertedFolders(root);
      for (final Path folder : foldersToConvert(args, folders)) {
         convert(root, folders, folder);
      }

      System.out.println("\n- done!");
   }

}
