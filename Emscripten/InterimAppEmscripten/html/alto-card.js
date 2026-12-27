function AltoCard(machine, label, run, isInARoom, controls) {
  var element  = document.createElement("section");
  var speed    = part("p", "speed", "");
  var activity = AltoActivity(run.tridents);
  var drives   = AltoDrives(run, ask, function(unit, file) { controls.changePack(machine, unit, file); });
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
    tiles.append(shot, power);
    made.append(title, tiles);
    return made;
  }

  function ask(question) {
    controls.ask(machine, question);
  }

  function helpPart() {
    var content = part("div", "helpPanelPart", "");
    content.append(marked("ownHelp", run.help), more);
    return FoldingPart("commands", "Help", "help", content);
  }

  function thisAlto() {
    var content = part("div", "", "");
    var model   = part("div", "drive", "");
    model.append(part("span", "label", "Model"), part("span", "machine", run.system + ", " + run.controlRAM + " control RAM"));
    if (isInARoom) {
      content.append(marked("description", run.description));
    }
    content.append(model, drives.element);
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
    help.element.hidden = !isInARoom || run.help === "" && moreCommands === "";
    help.element.open   = !hasTurns;
    commands.showHTML(moreCommands);
  }

  function showTurn(name, html) {
    turnPart.element.hidden = false;
    turnPart.element.open   = true;
    turnPart.rename(name);
    steps.showHTML(html);
    turn.querySelector("ol").classList.add("steps");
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

  function showSpeed(text, belowRealTime) {
    speed.textContent = text;
    speed.classList.toggle("slow", belowRealTime);
  }

  element.id        = "altoCard" + machine;
  element.className = "altoCard";
  element.hidden    = true;
  element.setAttribute("aria-label", label);
  power.hidden            = !run.hasPowerButton;
  turnPart.element.hidden = true;
  steps.offerTurns();
  showHelp("", false);
  parts.append(turnPart.element, help.element, activity.element, printer.element, thisAlto());
  element.append(header(), parts);
  return { element: element, show: show, enable: enable, showHelp: showHelp, showTurn: showTurn, showPower: showPower, showSpeed: showSpeed, showActivity: showActivity, addSheet: printer.addSheet, clearSheets: printer.clear, takePDF: printer.takePDF, savePack: drives.savePack };
}
