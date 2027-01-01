#ifndef KeptSetups_iOS_hpp
#define KeptSetups_iOS_hpp

#import <Foundation/Foundation.h>

#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"

#include <string>


class KeptSetups_iOS {
private:
  NSUserDefaults* const _defaults;

  static NSString* keyOf(const std::string& demo);

  std::string textAt(NSString* key) const;

public:
  explicit KeptSetups_iOS(NSUserDefaults* defaults);

  KeptSetup of(const std::string& demo) const;

  SetupValues last() const;

  void keep(const std::string& demo, const KeptSetup& kept) const;

};


#endif
