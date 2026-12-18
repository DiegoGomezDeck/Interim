package com.consultar.altoalan.babel;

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

public class AltoAlanBabel {

   private static final Path   CPP          = Paths.get("cpp");
   private static final Path   CORE         = CPP.resolve("AltoAlan");
   private static final String CORE_PACKAGE = "com.consultar.altoalan";
   private static final Path   SDK_SOURCES  = Paths.get("java", "AltoAlanSDK", "src");

   private static ParserOptions createParserOptions(final Path root) throws IOException {
      final List<String>      defines           = List.of();
      final List<Path>        includes          = List.of(CORE);
      final ConditionalMacros conditionalMacros = new ConditionalMacros("C_CODE", "JAVA_CODE");
      final ClangWarnings     clangWarnings     = ClangWarnings.FAIL;
      final List<String>      warningFlags      = WarningFlags.read(root.resolve(CPP.resolve("warning-flags.rsp")));
      final CppLong           cppLong           = CppLong.FAIL;
      final boolean           logParsing        = false;
      return new ParserOptions(defines, includes, conditionalMacros, clangWarnings, warningFlags, cppLong, logParsing);
   }

   private static TranslationOptions createTranslationOptions() {
      final BabelRules         rules          = StdRules.RULES;
      final JavaConventions    conventions    = new JavaConventions("dispose", ToString.from("description"),
            new SameNameSourceConvention("GlobalMembers"));
      final BabelOptimizations optimizations  = new BabelOptimizations().omitsSuperfluousDispose();
      final Path               words          = CORE.resolve("words");
      final List<Path>         castExemptions = List.of(words.resolve("Conversions.hpp"), words.resolve("Conversions.cpp"));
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
      final Path relative = CORE.relativize(folder);
      if (relative.toString().isEmpty()) {
         return CORE_PACKAGE;
      }
      final StringBuilder javaPackage = new StringBuilder(CORE_PACKAGE);
      for (final Path name : relative) {
         javaPackage.append('.').append(name);
      }
      return javaPackage.toString();
   }

   private static List<Path> coreFolders(final Path root) throws IOException {
      try (Stream<Path> paths = Files.walk(root.resolve(CORE))) {
         return paths.filter(Files::isDirectory).map(root::relativize).sorted().collect(Collectors.toList());
      }
   }

   private static List<BabelPackage> createPackages(final List<Path> folders) {
      final List<BabelPackage> packages = new ArrayList<>(folders.size());
      for (final Path folder : folders) {
         packages.add(new BabelPackage(folder, javaPackageOf(folder)));
      }
      return packages;
   }

   private static List<Path> sourcesOf(final Path root, final Path folder) throws IOException {
      return ProjectSources.of(root.resolve(folder));
   }

   private static List<Path> sourcesOutside(final Path root, final List<Path> folders, final Path folder) throws IOException {
      final List<Path> sources = new ArrayList<>();
      for (final Path each : folders) {
         if (!each.equals(folder)) {
            sources.addAll(sourcesOf(root, each));
         }
      }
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
      System.out.println("AltoAlanBabel 0.1");
      System.out.println("-----------------");

      if (args.length < 1) {
         throw new RuntimeException("Usage: AltoAlanBabel <AltoAlan root folder> [<core folder>...]");
      }

      final Path       root    = Paths.get(args[0]).toAbsolutePath().normalize();
      final List<Path> folders = coreFolders(root);
      for (final Path folder : foldersToConvert(args, folders)) {
         convert(root, folders, folder);
      }

      System.out.println("\n- done!");
   }

}
