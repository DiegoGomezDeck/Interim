function KeptSetups(storage) {
  var PREFIX = "interim.setup.";
  var LAST   = "last";

  function read(name) {
    try {
      return storage().getItem(PREFIX + name) || "";
    }
    catch (unavailable) {
      return "";
    }
  }

  function write(name, text) {
    try {
      storage().setItem(PREFIX + name, text);
    }
    catch (unavailable) {
      return;
    }
  }

  return {
    of:       read,
    last:     function() { return read(LAST); },
    keep:     write,
    keepLast: function(text) { write(LAST, text); }
  };
}
