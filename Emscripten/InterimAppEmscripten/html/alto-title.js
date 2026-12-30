function AltoTitle(machine, label, snapshotName, toggleCard, toggleAlone) {
  var BESIDE_THE_BARS = 115;
  var BRIEF           = 350;
  var SPEEDLESS       = 220;
  var TINY            = 150;

  var element = document.createElement("div");
  var name    = document.createElement("button");
  var text    = document.createElement("span");
  var started = document.createElement("span");
  var speed   = AltoSpeedBars();
  var alone   = document.createElement("button");
  var icons   = { alone: Icon("alone"), room: Icon("room") };

  function show(placed, isTurned, isFocused, isAlone) {
    element.classList.toggle("away", !placed.shown);
    element.classList.toggle("focused", isFocused);
    element.classList.toggle("turned", isTurned);
    element.classList.toggle("sticker", placed.shown && placed.sticker !== null);
    if (placed.shown) {
      element.style.width  = placed.title.width + "px";
      element.style.height = placed.title.height + "px";
      stickOn(placed);
      showWhatFits(isTurned ? placed.title.height : placed.title.width, isTurned);
    }
    alone.replaceChildren(isAlone ? icons.room : icons.alone);
    alone.title = Module.aloneText(isAlone);
    alone.setAttribute("aria-label", alone.title);
  }

  function stickOn(placed) {
    var sticker           = placed.sticker;
    text.style.top        = sticker === null ? "" : sticker.label.y - placed.title.y + "px";
    text.style.maxWidth   = sticker === null ? "" : sticker.label.width + "px";
    text.style.lineHeight = sticker === null ? "" : sticker.label.height + "px";
    text.style.fontSize   = sticker === null ? "" : sticker.textSize + "px";
  }

  function showWhatFits(length, isTurned) {
    element.classList.toggle("brief", length <= BRIEF);
    element.classList.toggle("speedless", length <= SPEEDLESS);
    element.classList.toggle("tiny", length <= TINY);
    speed.fitIn(0);
    speed.fitIn(length - (isTurned ? text.offsetTop + text.scrollHeight : text.offsetLeft + text.scrollWidth) - BESIDE_THE_BARS);
  }

  function showCard(isOpen) {
    name.setAttribute("aria-expanded", isOpen);
  }

  element.id          = "altoTitle" + machine;
  element.className   = "altoTitle";
  name.type           = "button";
  name.className      = "name";
  name.title          = "What this Alto is and does";
  text.className      = "label";
  text.textContent    = label;
  started.className   = "snapshot";
  started.textContent = snapshotName;
  alone.type          = "button";
  alone.className     = "alone";
  text.append(started);
  name.append(Icon("card"), text, speed.element);
  element.append(name, alone);
  name.setAttribute("aria-controls", "altoCard" + machine);
  showCard(false);
  name.addEventListener("click", function() { toggleCard(machine); });
  alone.addEventListener("click", function() { toggleAlone(machine); });
  return { element: element, show: show, showCard: showCard, showSpeed: speed.show, clearSpeed: speed.clear };
}
