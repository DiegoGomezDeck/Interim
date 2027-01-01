#include "BootKeysJSON.hpp"

#include "BootKeyNames.hpp"
#include "QuotedNames.hpp"
#include "SharedConversions.hpp"

#include <stdexcept>


const std::string BootKeysJSON::BOOT_KEYS = "bootKeys";

std::vector<std::string> BootKeysJSON::read(const std::string& owner, const FlatJSONObject& object) {
  std::vector<std::string> bootKeys;
  if (!object.has(BOOT_KEYS) || isEmptyList(object)) {
    return bootKeys;
  }
  if (!object.isTextList(BOOT_KEYS)) {
    throw std::invalid_argument(owner + " says " + BOOT_KEYS + " " + object.said(BOOT_KEYS) + ": it is a list of keys");
  }
  bootKeys = object.textList(BOOT_KEYS);
  for (int index = 0; index < SharedConversions::toInt(bootKeys.size()); index++) {
    const std::string& bootKey = bootKeys[SharedConversions::toIndex(index)];
    if (!BootKeyNames::isNamed(bootKey)) {
      throw std::invalid_argument(owner + " has the boot key \"" + bootKey + "\": a boot reads only " + QuotedNames::listed(BootKeyNames::all()));
    }
  }
  return bootKeys;
}

bool BootKeysJSON::isEmptyList(const FlatJSONObject& object) {
  return object.isList(BOOT_KEYS) && object.list(BOOT_KEYS).empty();
}
