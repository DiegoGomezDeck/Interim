#include "HelpPlace.hpp"

#include "panels/FingerPlace.hpp"
#include "room/AltoDrawing.hpp"

#include <algorithm>


HelpPlace::HelpPlace(const std::string& section, const std::string& label, const PageRect& button, int printsFor) :
  _section(section),
  _label(label),
  _button(button),
  _printsFor(printsFor)
{
}

HelpPlace HelpPlace::keyboardIn(const PageRect& body) {
  return HelpPlace("keyboard", "How to use the keyboard", AltoDrawing::keyboardIn(body), NO_ALTO);
}

HelpPlace HelpPlace::mouseIn(const PageRect& body) {
  return HelpPlace("mouse", "How to use the mouse", fingerWidthAround(AltoDrawing::mouseIn(body), body), NO_ALTO);
}

HelpPlace HelpPlace::about(const std::string& name, const std::string& section, const PageRect& button, int printsFor) {
  return HelpPlace(section, "About the " + name, button, printsFor);
}

HelpPlace HelpPlace::firstDriveAt(const PageRect& frame) {
  return about("Diablo", "disks", frame, NO_ALTO);
}

HelpPlace HelpPlace::driveUnderTheDesk(const DrawnDevice& drive, const PageRect& body) {
  return about(drive.device().name(), sectionOf(drive.device().kind()), fingerWidthAround(drive.withItsName(), body), NO_ALTO);
}

HelpPlace HelpPlace::deviceAt(const AltoDevice& device, int machine, const PageRect& frame) {
  return about(device.name(), sectionOf(device.kind()), frame, isAPrinter(device.kind()) ? machine : NO_ALTO);
}

HelpPlace HelpPlace::ethernetAt(const PageRect& name) {
  return about("Ethernet", "ethernet", FingerPlace::around(name), NO_ALTO);
}

bool HelpPlace::isAPrinter(DeviceKind kind) {
  return kind == DeviceKind::DOVER || kind == DeviceKind::HYTYPE;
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

int HelpPlace::printsFor() const {
  return _printsFor;
}

bool HelpPlace::operator==(const HelpPlace& other) const {
  return _section == other._section && _label == other._label && _button == other._button && _printsFor == other._printsFor;
}
