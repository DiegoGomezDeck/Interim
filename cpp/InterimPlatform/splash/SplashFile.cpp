#include "SplashFile.hpp"

#include "images/PNGEncoder.hpp"
#include "splash/SplashDrawing.hpp"

#include <fstream>
#include <stdexcept>


int SplashFile::run(const std::vector<std::string>& arguments, std::ostream& errors) {
  if (arguments.size() != 3 || (arguments[1] != "1" && arguments[1] != "2" && arguments[1] != "3")) {
    errors << "usage: splash-picture <motto.png> <scale: 1, 2 or 3> <splash.png>\n";
    return 2;
  }
  try {
    write(arguments[0], std::stoi(arguments[1]), arguments[2]);
    return 0;
  }
  catch (const std::exception& error) {
    errors << "splash-picture: " << error.what() << "\n";
    return 1;
  }
}

void SplashFile::write(const std::string& motto, int scale, const std::string& path) {
  const ColorCanvas                painted = SplashDrawing(PNGPicture::read(motto)).painted(scale);
  const std::vector<unsigned char> png     = PNGEncoder::encodeColors(SplashDrawing::WIDTH * scale, SplashDrawing::HEIGHT * scale, painted.rows());
  std::ofstream                    file(path, std::ios::binary);
  file.write((const char*) png.data(), (std::streamsize) png.size());
  if (!file) {
    throw std::runtime_error("cannot write " + path);
  }
}
