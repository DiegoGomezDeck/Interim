function AltoDrives(run, ask) {
  var NO_PACK = "none";
  var element = made("details", "drives", "");
  var drives  = [run.drive0, run.drive1].map(driveOf);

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

  function driveOf(pack, unit) {
    var row      = made("div", "drive", "");
    var download = buttonOf("downloadPack", "Download pack", function() { ask({ kind: "pack", unit: unit }); });
    row.append(made("span", "label", "Drive " + unit), made("span", "pack", pack || NO_PACK), download);
    return { row: row, pack: pack, download: download };
  }

  function enable(isRunning) {
    drives.forEach(function(drive) { drive.download.disabled = !isRunning || !drive.pack; });
  }

  function savePack(unit, bytes) {
    download(new Blob([bytes], { type: "application/octet-stream" }), drives[unit].pack.split("/").pop());
  }

  element.append(made("summary", "", "Drives"));
  element.append.apply(element, drives.map(function(drive) { return drive.row; }));
  return { element: element, enable: enable, savePack: savePack };
}
