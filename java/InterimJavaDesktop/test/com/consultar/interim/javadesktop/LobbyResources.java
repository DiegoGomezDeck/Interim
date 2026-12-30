package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.image.*;
import java.io.*;
import java.nio.charset.*;
import java.nio.file.*;
import javax.imageio.*;

class LobbyResources {

   private final Path _resources;

   LobbyResources(final Path resources) throws IOException {
      _resources = resources;
      Files.createDirectories(resources.resolve("runs"));
      Files.createDirectories(resources.resolve("rooms"));
      Files.createDirectories(resources.resolve("restricted/snapshots"));
      Files.createDirectories(resources.resolve("screenshots"));
   }

   private void write(final String file, final String text) throws IOException {
      Files.write(_resources.resolve(file), text.getBytes(StandardCharsets.UTF_8));
   }

   void installPack(final String pack) throws IOException {
      write("restricted/" + pack, "");
   }

   void writeRun(final String name, final String json) throws IOException {
      write("runs/" + name + ".json", json);
   }

   void installRun(final String name, final String fields) throws IOException {
      writeRun(name, "{\"name\": \"" + name + "\", \"drive0\": \"" + name + ".dsk\"" + fields + "}");
      installPack(name + ".dsk");
   }

   void installRoom(final String name, final String fields) throws IOException {
      write("rooms/" + name + ".json", "{\"name\": \"" + name + "\"" + fields + ", \"machines\": [{\"label\": \"Left\", \"hostAddress\": \"101\", \"drive0\": \"" + name + ".dsk\"}, {\"label\": \"Right\", \"hostAddress\": \"102\", \"drive0\": \"" + name + ".dsk\"}]}");
      installPack(name + ".dsk");
   }

   String installScreenshot(final String file, final Color color) throws IOException {
      final BufferedImage picture  = new BufferedImage(606, 808, BufferedImage.TYPE_INT_RGB);
      final Graphics2D    graphics = picture.createGraphics();
      graphics.setColor(color);
      graphics.fillRect(0, 0, 606, 808);
      graphics.dispose();
      final Path path = _resources.resolve("screenshots").resolve(file);
      ImageIO.write(picture, "png", path.toFile());
      return path.toString();
   }

   String folder() {
      return _resources.toString();
   }

   Lobby_JavaDesktop lobby() {
      return Lobby_JavaDesktop.in(folder());
   }

}
