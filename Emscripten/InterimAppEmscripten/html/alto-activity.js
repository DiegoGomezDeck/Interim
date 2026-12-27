function AltoActivity(tridents) {
  var DIABLO_LIGHTS  = ["read", "write", "seek"];
  var TRIDENT_LIGHTS = ["read", "write"];
  var GROUPS         = ["emulator", "display", "memory refresh", "disk", "Ethernet", "other"];
  var content        = part("div", "", "");
  var fold           = FoldingPart("activity", "Hardware activity", "activity", content);
  var element        = fold.element;
  var state          = part("span", "state", "Idle");
  var bars           = {};
  var ether          = part("span", "cycles ether", "0");
  var tasks          = part("div", "tasks", "");
  var mpc            = part("code", "mpc", "-");
  var pc             = part("code", "pc", "-");
  var moving         = lightOf("moving");
  var dac            = part("span", "dac", "0");
  var drives         = {};
  var taskCycles     = {};
  var latest         = null;

  function part(tag, className, text) {
    var made         = document.createElement(tag);
    made.className   = className;
    made.textContent = text;
    return made;
  }

  function lightOf(name) {
    var made           = part("span", "light", name);
    made.dataset.light = name;
    return made;
  }

  function row() {
    var made = part("div", "row", "");
    made.append.apply(made, arguments);
    return made;
  }

  function driveRow(name, lightNames, place) {
    var lights         = lightNames.map(lightOf);
    var made           = row.apply(null, [part("span", "name", name)].concat(lights, place));
    drives[name]       = { lights: lights, place: place, heads: part("span", "heads", place.textContent) };
    made.dataset.drive = name;
    return made;
  }

  function diabloRow(name) {
    return driveRow(name, DIABLO_LIGHTS, part("span", "place", "no pack"));
  }

  function tridentRows() {
    return tridents.map(function(trident, drive) { return trident.name ? driveRow("Trident " + drive, TRIDENT_LIGHTS, part("span", "place", "")) : null; }).filter(Boolean);
  }

  function groupRow(group) {
    var made               = part("div", "group", "");
    var track              = part("span", "bar", "");
    bars[group]            = { row: made, filled: part("span", "", ""), share: part("span", "share", "0%") };
    made.dataset.taskGroup = group;
    track.append(bars[group].filled);
    made.append(part("span", "name", group), track, bars[group].share);
    return made;
  }

  function cell(name, value) {
    var made = part("div", "cell", "");
    made.append(part("span", "name", name), value);
    return made;
  }

  function details() {
    var fold    = part("details", "details", "");
    var summary = part("summary", "", "Details");
    var counter = part("span", "", "");
    counter.append(moving, " ", pc);
    summary.prepend(Icon("chevron"));
    tasks.append(cell("Emulator MPC", mpc), cell("Nova PC", counter), cell("DAC samples", dac));
    fold.append(summary, tasks, cell("DP0", drives.DP0.heads), cell("DP1", drives.DP1.heads),
                part("p", "note", "In each frame. An emulator aid: a real Alto has no such lamps."));
    return fold;
  }

  function setText(shown, text) {
    if (shown.textContent !== text) {
      shown.textContent = text;
    }
  }

  function grouped(cycles) {
    return cycles.toLocaleString("en-US");
  }

  function addTask(task) {
    if (taskCycles[task.name] === undefined) {
      taskCycles[task.name] = part("span", "cycles", "");
      var made              = cell(task.name, taskCycles[task.name]);
      made.classList.add("task");
      made.dataset.task     = task.name;
      made.title            = task.title + " task (" + task.group + ")";
      tasks.insertBefore(made, tasks.querySelector(".cell:not(.task)"));
    }
  }

  function cyclesOfTheGroups(ran) {
    return ran.reduce(function(groups, task) {
      groups[task.group] = (groups[task.group] || 0) + task.cycles;
      return groups;
    }, {});
  }

  function drawTheBars(activity) {
    var groups = cyclesOfTheGroups(activity.tasks);
    GROUPS.forEach(function(group) {
      var cycles                     = groups[group] || 0;
      var share                      = activity.cycles > 0 ? 100 * cycles / activity.cycles : 0;
      bars[group].filled.style.width = share.toFixed(1) + "%";
      bars[group].row.title          = grouped(cycles) + " cycles, " + share.toFixed(1) + "%";
      setText(bars[group].share, Math.round(share) + "%");
    });
  }

  function drawTheTasks(ran) {
    var cycles = {};
    ran.forEach(function(task) {
      cycles[task.name] = task.cycles;
      addTask(task);
    });
    Object.keys(taskCycles).forEach(function(name) { setText(taskCycles[name], grouped(cycles[name] || 0)); });
    setText(ether, grouped(cycles.ETHER || 0));
  }

  function drawLights(drive) {
    drives[drive.name].lights.forEach(function(light) { light.classList.toggle("lit", drive[light.dataset.light]); });
  }

  function drawDiablo(drive) {
    drawLights(drive);
    setText(drives[drive.name].place, drive.place[0]);
    setText(drives[drive.name].heads, drive.place.join(" · "));
  }

  function keep(json) {
    latest = json;
  }

  function showOff() {
    latest = null;
    setText(state, "Off");
    content.classList.add("off");
    drawTheBars({ cycles: 0, tasks: [] });
    drawTheTasks([]);
    element.querySelectorAll(".light").forEach(function(light) { light.classList.remove("lit"); });
    setText(mpc, "-");
    setText(pc, "-");
    setText(dac, "0");
  }

  function draw() {
    if (latest === null) {
      return;
    }
    var activity = JSON.parse(latest);
    setText(state, activity.halted ? "Halted" : "Running");
    content.classList.remove("off");
    drawTheBars(activity);
    drawTheTasks(activity.tasks);
    activity.drives.forEach(drawDiablo);
    activity.tridents.forEach(drawLights);
    setText(mpc, activity.mpc);
    setText(pc, activity.pc);
    moving.classList.toggle("lit", activity.pcMoving);
    setText(dac, String(activity.dac));
  }

  fold.note.append(state);
  content.append(part("p", "isOff", "The Alto is off."));
  content.append.apply(content, GROUPS.map(groupRow));
  content.append(diabloRow("DP0"), diabloRow("DP1"));
  content.append.apply(content, tridentRows());
  content.append(row(part("span", "name", "Ether"), ether, part("span", "cycles", "cycles")), details());
  return { element: element, keep: keep, draw: draw, showOff: showOff };
}
