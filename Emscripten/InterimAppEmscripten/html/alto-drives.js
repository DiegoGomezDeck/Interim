function AltoDrives(run, ask, changePack, startFromThePack) {
  var NO_PACK            = "none";
  var BOOT_DRIVE         = 0;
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
    input.accept = ".dsk,.dsk44";
    input.hidden = true;
    input.addEventListener("change", function() {
      var file    = input.files[0];
      input.value = "";
      if (file) {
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
    var start    = buttonOf("startFromPack", "Start from it", startFromThePack);
    var buttons  = made("div", "driveButtons", "");
    choose.setAttribute("aria-label", "Change the pack of drive " + unit + " for one of my computer…");
    download.setAttribute("aria-label", "Download the pack of drive " + unit);
    download.hidden = !pack;
    start.hidden    = true;
    buttons.append(choose, download, start, input);
    row.append(made("span", "label", "Drive " + unit), shown, buttons);
    return { row: row, pack: pack, shown: shown, choose: choose, download: download, start: start };
  }

  function showPackFromTheComputer(unit, name) {
    drives[unit].pack              = name;
    drives[unit].shown.textContent = name + FROM_YOUR_COMPUTER;
    drives[unit].download.hidden   = false;
    drives[unit].download.disabled = false;
    drives[unit].start.hidden      = unit !== BOOT_DRIVE;
  }

  function enable(isRunning) {
    drives.forEach(function(drive) {
      drive.choose.disabled   = !isRunning;
      drive.download.disabled = !isRunning || !drive.pack;
      drive.start.disabled    = !isRunning;
    });
  }

  function savePack(unit, bytes) {
    download(new Blob([bytes], { type: "application/octet-stream" }), drives[unit].pack.split("/").pop());
  }

  element.append.apply(element, drives.map(function(drive) { return drive.row; }));
  element.append(made("p", "note", "The Alto goes on running when a pack changes. What it wrote on the one that comes out is lost, unless you download it first. The page's address does not keep a pack from your computer."));
  return { element: element, enable: enable, showPackFromTheComputer: showPackFromTheComputer, savePack: savePack };
}
