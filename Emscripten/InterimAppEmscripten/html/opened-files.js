function OpenedFiles() {
  var SIGNATURE = "Interim snapshot";
  var DATABASE  = "interim";
  var SNAPSHOTS = "snapshots";
  var OPENED    = "opened/";
  var ROOM_PAGE = "room.html?";

  function withTheSnapshots(mode, action) {
    return new Promise(function(resolve, reject) {
      var opening = indexedDB.open(DATABASE, 1);
      opening.onupgradeneeded = function() { opening.result.createObjectStore(SNAPSHOTS); };
      opening.onerror         = function() { reject(opening.error); };
      opening.onsuccess       = function() {
        var transaction = opening.result.transaction(SNAPSHOTS, mode);
        var asked       = action(transaction.objectStore(SNAPSHOTS));
        transaction.onabort    = function() { reject(transaction.error); };
        transaction.oncomplete = function() {
          opening.result.close();
          resolve(asked.result);
        };
      };
    });
  }

  function keepOnly(name, bytes) {
    return withTheSnapshots("readwrite", function(snapshots) {
      snapshots.clear();
      return snapshots.put(bytes, name);
    });
  }

  function openSnapshot(file) {
    return file.arrayBuffer().then(function(bytes) { return keepOnly(file.name, bytes); }).then(function() {
      location.href = ROOM_PAGE + new URLSearchParams({ snapshot: file.name });
    });
  }

  function openRoom(file) {
    return file.text().then(function(text) {
      sessionStorage.setItem(OPENED + file.name, text);
      location.href = ROOM_PAGE + new URLSearchParams({ opened: file.name });
    });
  }

  function open(file) {
    return file.slice(0, SIGNATURE.length).text().then(function(start) { return start === SIGNATURE ? openSnapshot(file) : openRoom(file); });
  }

  function lost(name, where) {
    return new Error(name + " is a file of your computer, and this " + where + " does not have it: open it again from the Lobby.");
  }

  function readRoom(name) {
    var text = sessionStorage.getItem(OPENED + name);
    return text === null ? Promise.reject(lost(name, "tab")) : Promise.resolve(text);
  }

  function readSnapshot(name) {
    return withTheSnapshots("readonly", function(snapshots) { return snapshots.get(name); }).then(function(bytes) {
      if (bytes === undefined) {
        throw lost(name, "browser");
      }
      return new Uint8Array(bytes);
    });
  }

  function openWith(button, input, showFailure) {
    button.addEventListener("click", function() { input.click(); });
    input.addEventListener("change", function() {
      var file    = input.files[0];
      input.value = "";
      if (file) {
        open(file).catch(showFailure);
      }
    });
  }

  return { openWith: openWith, readRoom: readRoom, readSnapshot: readSnapshot };
}
