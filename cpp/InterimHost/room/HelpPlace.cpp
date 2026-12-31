#include "HelpPlace.hpp"

#include "panels/FingerPlace.hpp"
#include "room/AltoDrawing.hpp"

#include <algorithm>


HelpPlace::HelpPlace(const std::string& section, const std::string& label, const PageRect& button) :
  _section(section),
  _label(label),
  _button(button)
{
}

HelpPlace HelpPlace::keyboardIn(const PageRect& body) {
  return HelpPlace("keyboard", "How to use the keyboard", AltoDrawing::keyboardIn(body));
}

HelpPlace HelpPlace::mouseIn(const PageRect& body) {
  return HelpPlace("mouse", "How to use the mouse", fingerWidthAround(AltoDrawing::mouseIn(body), body));
}

HelpPlace HelpPlace::about(const std::string& name, const std::string& section, const PageRect& button) {
  return HelpPlace(section, "About the " + name, button);
}

HelpPlace HelpPlace::firstDriveAt(const PageRect& frame) {
  return about("Diablo", "disks", frame);
}

HelpPlace HelpPlace::deviceAt(const AltoDevice& device, const PageRect& frame) {
  return about(device.name(), sectionOf(device.kind()), frame);
}

HelpPlace HelpPlace::ethernetAt(const PageRect& name) {
  return about("Ethernet", "ethernet", FingerPlace::around(name));
}

std::string HelpPlace::sectionOf(DeviceKind kind) {
  switch (kind) {
    case DeviceKind::AUDIO_DAC:
    case DeviceKind::LOUDSPEAKER:
      return "sound";
    case DeviceKind::DOVER:
    case DeviceKind::HYTYPE:
      return "printers";
    default:
      return "disks";
  }
}

PageRect HelpPlace::fingerWidthAround(const PageRect& drawn, const PageRect& body) {
  const PageRect finger = FingerPlace::around(drawn);
  const double   left   = std::max(body.minX(), finger.minX());
  const double   top    = std::max(body.minY(), finger.minY());
  return PageRect(left, top, std::min(body.maxX(), finger.maxX()) - left, std::min(body.maxY(), finger.maxY()) - top);
}

const std::string& HelpPlace::section() const {
  return _section;
}

const std::string& HelpPlace::label() const {
  return _label;
}

const PageRect& HelpPlace::button() const {
  return _button;
}

bool HelpPlace::operator==(const HelpPlace& other) const {
  return _section == other._section && _label == other._label && _button == other._button;
}
