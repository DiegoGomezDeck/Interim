function AltoTitle(machine, label, snapshotName, toggleCard, enlarge, reduce) {
  var BESIDE_THE_BARS = 115;
  var BRIEF           = 350;
  var SPEEDLESS       = 220;
  var TINY            = 150;
  var ARROW           = 44;

  var element = document.createElement("div");
  var name    = document.createElement("button");
  var text    = document.createElement("span");
  var started = document.createElement("span");
  var speed   = AltoSpeedBars();
  var larger  = arrow("enlarge", "alone", function() { enlarge(machine); });
  var smaller = arrow("reduce", "room", reduce);

  function arrow(className, icon, click) {
    var button       = document.createElement("button");
    button.type      = "button";
    button.className = "arrow " + className;
    button.append(Icon(icon));
    button.addEventListener("click", click);
    return button;
  }

  function offer(button, isOffered, says) {
    button.hidden = !isOffered;
    button.title  = says;
    button.setAttribute("aria-label", says);
  }

  function show(placed, isTurned, isFocused, isAlone) {
    element.classList.toggle("away", !placed.shown);
    element.classList.toggle("focused", isFocused);
    element.classList.toggle("turned", isTurned);
    element.classList.toggle("sticker", placed.shown && placed.sticker !== null);
    if (placed.shown) {
      element.style.width  = placed.title.width + "px";
      element.style.height = placed.title.height + "px";
      offer(larger, placed.canEnlarge, Module.largerText(placed.largest));
      offer(smaller, placed.canReduce, Module.smallerText(isAlone));
      stickOn(placed);
      showWhatFits(isTurned ? placed.title.height : placed.title.width, isTurned);
    }
  }

  function placeArrow(button, placed, arrow) {
    var icon                      = button.firstChild;
    button.style.insetInlineStart = arrow === null ? "" : arrow.place.x - placed.title.x + "px";
    icon.style.left               = arrow === null ? "" : arrow.icon.x - arrow.place.x + "px";
    icon.style.top                = arrow === null ? "" : arrow.icon.y - arrow.place.y + "px";
    icon.style.width              = arrow === null ? "" : arrow.icon.width + "px";
    icon.style.height             = arrow === null ? "" : arrow.icon.height + "px";
  }

  function stickOn(placed) {
    var sticker           = placed.sticker;
    text.style.top        = sticker === null ? "" : sticker.label.y - placed.title.y + "px";
    text.style.maxWidth   = sticker === null ? "" : sticker.label.width + "px";
    text.style.lineHeight = sticker === null ? "" : sticker.label.height + "px";
    text.style.fontSize   = sticker === null ? "" : sticker.textSize + "px";
    element.classList.toggle("withoutArrows", sticker !== null && !sticker.hasArrows);
    placeArrow(larger, placed, sticker === null ? null : sticker.enlarge);
    placeArrow(smaller, placed, sticker === null ? null : sticker.reduce);
  }

  function showWhatFits(length, isTurned) {
    element.classList.toggle("brief", length <= BRIEF);
    element.classList.toggle("speedless", length <= SPEEDLESS);
    element.classList.toggle("tiny", length <= TINY);
    var arrows = larger.hidden || smaller.hidden ? 0 : ARROW;
    speed.fitIn(0);
    speed.fitIn(length - arrows - (isTurned ? text.offsetTop + text.scrollHeight : text.offsetLeft + text.scrollWidth) - BESIDE_THE_BARS);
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
  text.append(started);
  name.append(Icon("card"), text, speed.element);
  element.append(name, smaller, larger);
  name.setAttribute("aria-controls", "altoCard" + machine);
  showCard(false);
  name.addEventListener("click", function() { toggleCard(machine); });
  return { element: element, show: show, showCard: showCard, showSpeed: speed.show, clearSpeed: speed.clear };
}
