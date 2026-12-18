#include "DskLs.hpp"

#include "files/DiskPackFile.hpp"
#include "filesystem/AltoFileSystem.hpp"
#include "listing/AltoFileListing.hpp"

#include <stdexcept>


int DskLs::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() != 1) {
    err << "Usage: ./dsk-ls.sh <pack.dsk>\n";
    return FAILURE;
  }
  try {
    const DiskPackFile pack(arguments[0]);
    AltoFileListing::write(AltoFileSystem(&pack), out);
    return SUCCESS;
  }
  catch (const std::exception& exception) {
    err << "dsk-ls: " << exception.what() << "\n";
    return FAILURE;
  }
}
