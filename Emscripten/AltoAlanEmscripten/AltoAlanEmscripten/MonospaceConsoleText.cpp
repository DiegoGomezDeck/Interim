#include "MonospaceConsoleText.hpp"


const std::string MonospaceConsoleText::STYLE = "font-family: monospace; white-space: pre";

static const std::string STYLE_DIRECTIVE = "%c";

static const char PERCENT = '%';

static std::string withPercentsDoubled(const std::string& text) {
  std::string doubled;
  for (const char character : text) {
    doubled += character;
    if (character == PERCENT) {
      doubled += PERCENT;
    }
  }
  return doubled;
}

std::string MonospaceConsoleText::format(const std::string& text) {
  return STYLE_DIRECTIVE + withPercentsDoubled(text);
}
