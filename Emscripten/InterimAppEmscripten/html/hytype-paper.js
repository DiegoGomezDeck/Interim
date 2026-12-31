function HyTypePaper(layer) {
  var LINES   = 66;
  var COLUMNS = 85;
  var LETTER  = 0.7;
  var FEWEST  = 1;
  var INK     = "#33363b";
  var papers  = {};
  var groups  = [];
  var origin  = { x: 0, y: 0 };
  var asked   = "";

  function made(tag, className, rect, from) {
    var element = document.createElement(tag);
    element.className    = className;
    element.style.left   = rect.x - from.x + "px";
    element.style.top    = rect.y - from.y + "px";
    element.style.width  = rect.width + "px";
    element.style.height = rect.height + "px";
    return element;
  }

  function groupOf(place) {
    var element  = document.createElement("div");
    var opening  = made("div", "opening", place.opening, origin);
    var moving   = made("div", "moving", { x: 0, y: 0, width: 0, height: 0 }, { x: 0, y: 0 });
    var ink      = made("canvas", "", place.inked, place.opening);
    var carriage = made("div", "carriage", place.carriage, origin);
    ink.width    = Math.ceil(place.inked.width * window.devicePixelRatio);
    ink.height   = Math.ceil(place.inked.height * window.devicePixelRatio);
    moving.append(made("div", "sheet", place.sheet, place.opening), ink);
    opening.append(moving);
    element.append(opening, made("div", "slot", place.slot, origin), carriage);
    return { place: place, element: element, moving: moving, ink: ink, carriage: carriage };
  }

  function strike(group, strikes) {
    var paint  = group.ink.getContext("2d");
    var line   = group.ink.height / LINES;
    var column = group.ink.width / COLUMNS;
    paint.fillStyle = INK;
    strikes.forEach(function(letter) {
      paint.fillRect(letter.across * group.ink.width, letter.down * group.ink.height - line * LETTER, Math.max(FEWEST, column * LETTER), Math.max(FEWEST, line * LETTER * LETTER));
    });
  }

  function blank(group) {
    group.ink.getContext("2d").clearRect(0, 0, group.ink.width, group.ink.height);
  }

  function move(group, paper) {
    group.moving.style.transform   = "translateY(" + -paper.down * group.place.inked.height + "px)";
    group.carriage.style.transform = "translateX(" + Math.min(1, Math.max(0, paper.across)) * group.place.travel + "px)";
  }

  function show(group) {
    var paper = papers[group.place.machine];
    group.element.hidden = !paper;
    if (paper) {
      strike(group, paper.strikes);
      move(group, paper);
    }
  }

  function placePapers(asPlaced, from) {
    var now = JSON.stringify([asPlaced, from, window.devicePixelRatio]);
    if (now === asked) {
      return;
    }
    asked  = now;
    origin = from;
    groups = asPlaced.map(groupOf);
    layer.replaceChildren.apply(layer, groups.map(function(group) { return group.element; }));
    groups.forEach(show);
  }

  function groupsOf(machine) {
    return groups.filter(function(group) { return group.place.machine === machine; });
  }

  function type(machine, work) {
    var paper = papers[machine] || (papers[machine] = { strikes: [] });
    if (work.hasNewSheet) {
      paper.strikes = [];
    }
    paper.strikes = paper.strikes.concat(work.strikes);
    paper.across  = work.across;
    paper.down    = work.down;
    groupsOf(machine).forEach(function(group) {
      group.element.hidden = false;
      if (work.hasNewSheet) {
        blank(group);
      }
      strike(group, work.strikes);
      move(group, paper);
    });
  }

  function clear(machine) {
    delete papers[machine];
    groupsOf(machine).forEach(function(group) {
      blank(group);
      group.element.hidden = true;
    });
  }

  return { place: placePapers, type: type, clear: clear };
}
