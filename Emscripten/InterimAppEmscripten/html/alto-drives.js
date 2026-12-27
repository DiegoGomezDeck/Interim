function AltoDrives(run, ask, changePack) {
  var NO_PACK            = "none";
  var FROM_YOUR_COMPUTER = " (from your computer)";
  var element            = made("div", "drives", "");
  var drives             = [run.drive0, run.drive1].map(driveOf);

  function made(tag, className, text) {
    var part         = document.createElement(tag);
    part.className   = className;
    part.textContent = text;
    return part;
  }

  function buttonOf(className, text, click) {
    var button      = made("button", className, text);
    button.type     = "button";
    button.disabled = true;
    button.addEventListener("click", click);
    return button;
  }

  function chooserOf(unit) {
    var input    = made("input", "", "");
    input.type   = "file";
    input.accept = ".dsk";
    input.hidden = true;
    input.addEventListener("change", function() {
      var file    = input.files[0];
      input.value = "";
      if (file) {
        showPackFromTheComputer(unit, file.name);
        changePack(unit, file);
      }
    });
    return input;
  }

  function driveOf(pack, unit) {
    var row      = made("div", "drive", "");
    var shown    = made("span", "pack", pack || NO_PACK);
    var input    = chooserOf(unit);
    var choose   = buttonOf("choosePack", "Change…", function() { input.click(); });
    var download = buttonOf("downloadPack", "Download", function() { ask({ kind: "pack", unit: unit }); });
    var buttons  = made("div", "driveButtons", "");
    choose.setAttribute("aria-label", "Change the pack of drive " + unit + " for one of my computer…");
    download.setAttribute("aria-label", "Download the pack of drive " + unit);
    download.hidden = !pack;
    buttons.append(choose, download, input);
    row.append(made("span", "label", "Drive " + unit), shown, buttons);
    return { row: row, pack: pack, shown: shown, choose: choose, download: download };
  }

  function showPackFromTheComputer(unit, name) {
    drives[unit].pack              = name;
    drives[unit].shown.textContent = name + FROM_YOUR_COMPUTER;
    drives[unit].download.hidden   = false;
  }

  function enable(isRunning) {
    drives.forEach(function(drive) {
      drive.choose.disabled   = !isRunning;
      drive.download.disabled = !isRunning || !drive.pack;
    });
  }

  function savePack(unit, bytes) {
    download(new Blob([bytes], { type: "application/octet-stream" }), drives[unit].pack.split("/").pop());
  }

  element.append.apply(element, drives.map(function(drive) { return drive.row; }));
  element.append(made("p", "note", "A pack from your computer starts the Alto again, with the others on its cable. The page's address does not keep it."));
  return { element: element, enable: enable, savePack: savePack };
}
