function StartChoice(element) {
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
    element.append(item);
    return item;
  }

  function refuse(item, reason) {
    var refusal         = document.createElement("p");
    refusal.className   = "startRefusal";
    refusal.textContent = "Not opened: " + reason;
    item.append(refusal);
    item.classList.add("refused");
    enableButtons(true);
  }

  function addSnapshot(snapshot, startFromSnapshot) {
    var item = addStart(snapshot.label, snapshot.help, function() {
      startFromSnapshot(snapshot, function(reason) { refuse(item, reason); });
    });
  }

  function offer(snapshots, startFromScratch, startFromSnapshot) {
    addStart("Start from scratch", "", startFromScratch);
    snapshots.forEach(function(snapshot) { addSnapshot(snapshot, startFromSnapshot); });
    element.hidden = false;
  }

  function close() {
    element.hidden = true;
  }

  return { offer: offer, close: close };
}
