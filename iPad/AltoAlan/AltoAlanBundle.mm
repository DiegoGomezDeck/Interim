#import "AltoAlanBundle.hpp"

#import <Foundation/Foundation.h>


std::string AltoAlanBundle::folder(const std::string& name) {
  return std::string(NSBundle.mainBundle.resourcePath.fileSystemRepresentation) + "/" + name;
}

std::string AltoAlanBundle::promFolder() {
  return folder("proms");
}

std::string AltoAlanBundle::diskPath(const std::string& name) {
  return folder("disks") + "/" + name;
}

std::string AltoAlanBundle::runFolder() {
  return folder("runs");
}

std::string AltoAlanBundle::restrictedFolder() {
  return folder("restricted");
}
