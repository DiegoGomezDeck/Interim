function writeFile(path, buffer) {
  Module.FS.mkdirTree(path.substring(0, path.lastIndexOf("/")) || "/");
  Module.FS.writeFile(path, new Uint8Array(buffer));
}

function withFiles(files, use) {
  files.forEach(function(file) { writeFile(file.path, file.buffer); });
  try {
    return use();
  }
  finally {
    files.forEach(function(file) { Module.FS.unlink(file.path); });
  }
}
