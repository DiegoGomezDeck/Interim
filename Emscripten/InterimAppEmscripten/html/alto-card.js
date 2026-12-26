function AltoCard(machine, label, run, controls) {
  var element  = document.createElement("section");
  var speed    = part("span", "speed", "");
  var activity = AltoActivity(run.tridents);
  var commands = AltoCommands(run.commands, function(typed) { controls.type(machine, typed); });
  var drives   = AltoDrives(run, ask, function(unit, file) { controls.changePack(machine, unit, file); });
  var fileName = run.file.split("/").pop().replace(/\.json$/, "");
  var printer  = AltoPrinter(run, fileName, ask);
  var shot     = screenshotButton();
  var power    = powerButton();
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
    var button  = part("button", "close", "×");
    button.type = "button";
    button.setAttribute("aria-label", "Close");
    button.addEventListener("click", controls.close);
    return button;
  }

  function powerButton() {
    var button      = part("button", "power", "Power off");
    button.type     = "button";
    button.disabled = true;
    button.hidden   = !run.hasPowerButton;
    button.addEventListener("click", function() { controls.power(machine, off); });
    return button;
  }

  function header() {
    var made = part("div", "header", "");
    made.append(part("h2", "", label), power);
    return made;
  }

  function screenshotButton() {
    var button      = part("button", "screenshot", "Screenshot");
    button.type     = "button";
    button.disabled = true;
    button.addEventListener("click", function() { controls.saveTheScreen(machine, fileName + ".png"); });
    return button;
  }

  function ask(question) {
    controls.ask(machine, question);
  }

  function helpFold() {
    var fold = part("details", "help", "");
    fold.append(part("summary", "", "Help"), marked("", run.help));
    return fold;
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

  function enable(isRunning) {
    started        = isRunning;
    shot.disabled  = !isRunning;
    power.disabled = !isRunning;
    drives.enable(isRunning);
    commands.enable(isRunning && !off);
  }

  function showPower(isOff) {
    off               = isOff;
    power.textContent = isOff ? "Power on" : "Power off";
    commands.enable(started && !off);
    if (off) {
      showSpeed("", false);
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
  element.append(header(), closeButton(), part("p", "machine", run.system + ", " + run.controlRAM + " control RAM"), speed, marked("description", run.description), activity.element, commands.element);
  element.append(printer.element, shot, drives.element);
  if (run.help) {
    element.append(helpFold());
  }
  return { element: element, show: show, enable: enable, showPower: showPower, showSpeed: showSpeed, showActivity: showActivity, addSheet: printer.addSheet, clearSheets: printer.clear, takePDF: printer.takePDF, savePack: drives.savePack };
}
