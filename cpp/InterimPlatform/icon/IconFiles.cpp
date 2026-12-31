#include "IconFiles.hpp"

#include "images/ICOEncoder.hpp"

#include <fstream>
#include <stdexcept>


static const std::string WEB     = "Emscripten/InterimAppEmscripten/html/";
static const std::string IOS     = "iOS/Interim/Assets.xcassets/";
static const std::string FAVICON = WEB + "favicon.ico";

std::vector<IconFile> IconFiles::favicons() {
  return { IconFile(WEB + "icons/favicon-16.png", 16, true), IconFile(WEB + "icons/favicon-32.png", 32, true), IconFile(WEB + "icons/favicon-48.png", 48, true) };
}

std::vector<IconFile> IconFiles::all() {
  std::vector<IconFile> files = favicons();
  files.push_back(IconFile(WEB + "icons/icon-192.png", 192, true));
  files.push_back(IconFile(WEB + "icons/icon-512.png", 512, true));
  files.push_back(IconFile(WEB + "icons/apple-touch-icon.png", 180, false));
  files.push_back(IconFile(IOS + "TitleIcon.imageset/TitleIcon@2x.png", 72, true));
  files.push_back(IconFile(IOS + "TitleIcon.imageset/TitleIcon@3x.png", 108, true));
  files.push_back(IconFile(IOS + "AppIcon.appiconset/AppIcon-1024.png", 1024, false));
  return files;
}

int IconFiles::run(const std::vector<std::string>& arguments, std::ostream& errors) {
  if (arguments.size() != 1) {
    errors << "usage: icon-pictures <repository>\n";
    return 2;
  }
  try {
    writeAll(arguments[0]);
    return 0;
  }
  catch (const std::exception& error) {
    errors << "icon-pictures: " << error.what() << "\n";
    return 1;
  }
}

void IconFiles::writeAll(const std::string& repository) {
  const IconDrawing drawing;
  for (const IconFile& file : all()) {
    write(repository + "/" + file.path(), file.png(drawing));
  }
  ICOEncoder favicon;
  for (const IconFile& file : favicons()) {
    favicon.add(file.pixels(), file.png(drawing));
  }
  write(repository + "/" + FAVICON, favicon.encoded());
}

void IconFiles::write(const std::string& path, const std::vector<unsigned char>& bytes) {
  std::ofstream file(path, std::ios::binary);
  file.write((const char*) bytes.data(), (std::streamsize) bytes.size());
  if (!file) {
    throw std::runtime_error("cannot write " + path);
  }
}
