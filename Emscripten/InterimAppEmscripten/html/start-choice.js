function StartChoice(element) {
  function textOf(className, text) {
    var shown       = document.createElement("span");
    shown.className = className;
    Module.showMarkedText(shown, text);
    return shown;
  }

  function addStart(label, help, start) {
    var item   = document.createElement("li");
    var button = document.createElement("button");
    button.type = "button";
    button.append(textOf("startLabel", label), textOf("startHelp", help));
    button.addEventListener("click", start);
    item.append(button);
    element.append(item);
  }

  function offer(snapshots, startFromScratch, startFromSnapshot) {
    addStart("Start from scratch", "", startFromScratch);
    snapshots.forEach(function(snapshot) {
      addStart(snapshot.label, snapshot.help, function() { startFromSnapshot(snapshot); });
    });
    element.hidden = false;
  }

  function close() {
    element.hidden = true;
  }

  return { offer: offer, close: close };
}
