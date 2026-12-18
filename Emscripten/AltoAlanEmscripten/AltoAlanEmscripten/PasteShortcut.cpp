#include "PasteShortcut.hpp"


static const char* const APPLE_PLATFORMS[] = { "Mac", "iPhone", "iPad", "iPod" };

PasteShortcut::PasteShortcut(bool apple) :
  _apple(apple)
{
}

bool PasteShortcut::isApplePlatform(const std::string& platform) {
  for (const char* const apple : APPLE_PLATFORMS) {
    if (platform.rfind(apple, 0) == 0) {
      return true;
    }
  }
  return false;
}

bool PasteShortcut::isPaste(const std::string& key, bool ctrlKey, bool metaKey) const {
  const bool v        = key == "v" || key == "V";
  const bool modifier = _apple ? metaKey : ctrlKey;
  return v && modifier;
}
