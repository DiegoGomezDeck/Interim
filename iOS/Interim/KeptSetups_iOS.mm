#import "KeptSetups_iOS.hpp"

#include "SetupJSON.hpp"

static NSString* const PREFIX = @"interim.setup.";
static NSString* const LAST   = @"interim.setup.last";

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

KeptSetups_iOS::KeptSetups_iOS(NSUserDefaults* defaults) :
  _defaults(defaults)
{
}

NSString* KeptSetups_iOS::keyOf(const std::string& demo) {
  return [PREFIX stringByAppendingString:stringOf(demo)];
}

std::string KeptSetups_iOS::textAt(NSString* key) const {
  NSString* text = [_defaults stringForKey:key];
  return text == nil ? "" : text.UTF8String;
}

KeptSetup KeptSetups_iOS::of(const std::string& demo) const {
  return KeptSetup::read(textAt(keyOf(demo)));
}

SetupValues KeptSetups_iOS::last() const {
  return SetupJSON::readText(textAt(LAST));
}

void KeptSetups_iOS::keep(const std::string& demo, const KeptSetup& kept) const {
  [_defaults setObject:stringOf(kept.text()) forKey:keyOf(demo)];
  [_defaults setObject:stringOf(SetupJSON::textOf(kept.values())) forKey:LAST];
}
