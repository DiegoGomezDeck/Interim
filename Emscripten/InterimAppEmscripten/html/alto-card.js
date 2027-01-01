function AltoCard(machine, label, run, isInARoom, isFromScratch, snapshotName, controls) {
  var element  = document.createElement("section");
  var speed    = part("p", "speed", "");
  var activity = AltoActivity(run.tridents);
  var drives   = AltoDrives(run, ask, function(unit, file) { controls.changePack(machine, unit, file); }, function() { controls.startFromThePack(machine); });
  var ownHelp  = isInARoom && isFromScratch ? run.help : "";
  var fileName = run.file.split("/").pop().replace(/\.json$/, "");
  var printer  = AltoPrinter(run, fileName, ask);
  var turn     = part("div", "helpPanelPart helpText", "");
  var turnPart = FoldingPart("list", "", "steps", turn);
  var steps    = HelpPanel(turn, controls.type, controls.goToTheTurn);
  var more     = part("div", "helpText", "");
  var commands = HelpPanel(more, controls.type, controls.goToTheTurn);
  var help     = helpPart();
  var parts    = part("div", "parts", "");
  var shot     = tile("screenshot", "camera", "Screenshot", function() { controls.saveTheScreen(machine, fileName + ".png"); });
  var larger   = tile("enlarge", "alone", Module.largerTile(), function() { controls.enlarge(machine); });
  var smaller  = tile("reduce", "room", Module.smallerTile(), controls.reduce);
  var power    = tile("power", "power", "Power off", function() { controls.power(machine, off); });
  var started  = false;
  var off      = false;

  function part(tag, className, text) {
    var made         = document.createElement(tag);
    made.className   = className;
    made.textContent = text;
    return made;
  }

  function marked(className, text) {
    var made = part("p", className, "");
    Module.showMarkedText(made, text);
    return made;
  }

  function closeButton() {
    var button  = part("button", "close", "");
    button.type = "button";
    button.setAttribute("aria-label", "Close");
    button.append(Icon("close"));
    button.addEventListener("click", controls.close);
    return button;
  }

  function tile(className, icon, text, click) {
    var button      = part("button", "tile " + className, "");
    button.type     = "button";
    button.disabled = true;
    button.append(Icon(icon), part("span", "", text));
    button.addEventListener("click", click);
    return button;
  }

  function header() {
    var made  = part("header", "", "");
    var title = part("div", "panelTitle", "");
    var name  = part("div", "", "");
    var tiles = part("div", "tiles", "");
    name.append(part("h2", "", label), speed);
    title.append(closeButton(), name);
    tiles.append(larger, smaller, shot, power);
    made.append(title, tiles);
    return made;
  }

  function ask(question) {
    controls.ask(machine, question);
  }

  function helpPart() {
    var content = part("div", "helpPanelPart", "");
    content.append(marked("ownHelp", ownHelp), more);
    return FoldingPart("commands", "Help", "help", content);
  }

  function hardware(name, value) {
    var row = part("div", "hardware", "");
    row.append(part("span", "label", name), part("span", "machine", value));
    return row;
  }

  function thisAlto() {
    var content = part("div", "", "");
    content.append(marked("description", run.description));
    content.append(hardware("Model", run.model));
    run.devices.forEach(function(device) { content.append(hardware(device.name, device.value)); });
    content.append(drives.element);
    if (snapshotName !== "") {
      content.append(hardware("Snapshot", snapshotName));
    }
    return FoldingPart("chip", "This Alto", "thisAlto", content).element;
  }

  function show(isOpen) {
    element.hidden = !isOpen;
    drawTheActivity();
  }

  function drawTheActivity() {
    if (!element.hidden) {
      activity.draw();
    }
  }

  function showActivity(json) {
    activity.keep(json);
    drawTheActivity();
  }

  function showHelp(moreCommands, hasTurns) {
    help.element.hidden = ownHelp === "" && moreCommands === "";
    help.element.open   = !hasTurns;
    commands.showHTML(moreCommands);
  }

  function showTurn(title, html) {
    turnPart.element.hidden = false;
    turnPart.element.open   = true;
    turnPart.rename(title);
    steps.showHTML(html);
    parts.scrollTop = 0;
  }

  function enableTheCommands() {
    steps.enable(started && !off);
    commands.enable(started && !off);
  }

  function enable(isRunning) {
    started        = isRunning;
    shot.disabled  = !isRunning;
    power.disabled = !isRunning;
    drives.enable(isRunning);
    enableTheCommands();
  }

  function showPower(isOff) {
    off                                    = isOff;
    power.querySelector("span").textContent = isOff ? "Power on" : "Power off";
    enableTheCommands();
    showSpeed(off ? "Off" : "", false);
    if (off) {
      activity.showOff();
    }
  }

  function offer(button, isOffered, says) {
    button.hidden = !isOffered;
    button.title  = says;
    button.setAttribute("aria-label", says);
  }

  function showSizes(placed, isAlone) {
    offer(larger, placed.canEnlarge, Module.largerText(placed.largest));
    offer(smaller, placed.canReduce, Module.smallerText(isAlone));
  }

  function showSpeed(text, belowRealTime) {
    speed.textContent = text;
    speed.classList.toggle("slow", belowRealTime);
  }

  element.id        = "altoCard" + machine;
  element.className = "altoCard";
  element.hidden    = true;
  element.setAttribute("aria-label", label);
  power.hidden            = !run.hasPowerButton;
  larger.disabled         = false;
  smaller.disabled        = false;
  turnPart.element.hidden = true;
  steps.offerTurns();
  showHelp("", false);
  parts.append(turnPart.element, help.element, activity.element, printer.element, thisAlto());
  element.append(header(), parts);
  return { element: element, show: show, enable: enable, showHelp: showHelp, showTurn: showTurn, showPower: showPower, showSizes: showSizes, showSpeed: showSpeed, showActivity: showActivity, addSheet: printer.addSheet, sheetCount: printer.sheetCount, openSheets: printer.openPDF, takePDF: printer.takePDF, savePack: drives.savePack, showPack: drives.showPackFromTheComputer };
}
