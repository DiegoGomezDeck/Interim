function StartChoice(element, openSetup) {
  var starts = element.querySelector("ul");
  var change = element.querySelector("#chooseSetup");
  var items  = new Map();
  var text   = null;

  function textOf(className, text) {
    var shown       = document.createElement("span");
    shown.className = className;
    Module.showMarkedText(shown, text);
    return shown;
  }

  function enableButtons(enabled) {
    element.querySelectorAll("li:not(.refused) button").forEach(function(button) { button.disabled = !enabled; });
  }

  function addStart(label, help, start) {
    var item    = document.createElement("li");
    var button  = document.createElement("button");
    button.type = "button";
    button.append(textOf("startLabel", label), textOf("startHelp", help));
    button.addEventListener("click", function() {
      enableButtons(false);
      start();
    });
    item.append(button);
    starts.append(item);
    return item;
  }

  function offerScratch(start) {
    var item       = addStart(text.fromScratch, text.aboutScratch, start);
    item.className = "scratch";
    item.querySelector("button").prepend(Icon("power"));
  }

  function titleTheSnapshots() {
    var title         = document.createElement("p");
    title.className   = "startOr";
    title.textContent = text.snapshots;
    starts.children[1].prepend(title);
  }

  function showNotes(snapshot, text) {
    items.get(snapshot).querySelector(".snapshotNotes").textContent = text;
  }

  function refuse(item, reason) {
    var refusal         = document.createElement("p");
    refusal.className   = "startRefusal";
    refusal.textContent = "Not opened: " + reason;
    item.append(refusal);
    item.classList.add("refused");
    enableButtons(true);
  }

  function blankScreenOf(label) {
    var canvas    = document.createElement("canvas");
    canvas.width  = 606;
    canvas.height = 808;
    canvas.title  = label;
    return canvas;
  }

  function addSnapshot(snapshot, labels, startFromSnapshot) {
    var item          = addStart(snapshot.label, snapshot.help, function() {
      startFromSnapshot(snapshot, function(reason) { refuse(item, reason); });
    });
    var notes         = document.createElement("span");
    var screens       = document.createElement("span");
    notes.className   = "snapshotNotes";
    screens.className = "startScreens";
    screens.append.apply(screens, labels.map(blankScreenOf));
    item.querySelector("button").append(notes, screens);
    items.set(snapshot, item);
  }

  function showScreens(snapshot, pictures) {
    var screens = items.get(snapshot).querySelector(".startScreens");
    screens.replaceChildren.apply(screens, pictures.map(function(picture, machine) { return screens.children[machine] || blankScreenOf("Alto " + (machine + 1)); }));
    pictures.forEach(function(picture, machine) {
      screens.children[machine].getContext("2d").putImageData(new ImageData(new Uint8ClampedArray(picture.rgba.buffer), picture.width, picture.height), 0, 0);
    });
  }

  function offer(snapshots, labels, startFromScratch, startFromSnapshot) {
    text = Module.startText();
    offerScratch(startFromScratch);
    snapshots.forEach(function(snapshot) { addSnapshot(snapshot, labels, startFromSnapshot); });
    titleTheSnapshots();
  }

  function show(offersSetup) {
    change.hidden  = !offersSetup;
    element.hidden = false;
    enableButtons(true);
  }

  function hide() {
    element.hidden = true;
  }

  function close() {
    element.hidden = true;
    starts.replaceChildren();
    items.clear();
  }

  change.addEventListener("click", openSetup);
  return { offer: offer, showNotes: showNotes, showScreens: showScreens, show: show, hide: hide, close: close };
}
