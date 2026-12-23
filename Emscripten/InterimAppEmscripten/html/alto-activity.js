function AltoActivity(tridents) {
  var DIABLO_LIGHTS  = ["read", "write", "seek"];
  var TRIDENT_LIGHTS = ["read", "write"];
  var element        = part("div", "activity", "");
  var state          = part("span", "state", "Idle");
  var bar            = part("div", "bar", "");
  var ether          = part("span", "cycles", "0");
  var tasks          = part("div", "tasks", "");
  var mpc            = part("code", "mpc", "-");
  var pc             = part("code", "pc", "-");
  var moving         = lightOf("moving");
  var dac            = part("span", "dac", "0");
  var drives         = {};
  var segments       = {};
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

  function heading() {
    var made = part("h3", "", "Hardware activity");
    made.append(state);
    return made;
  }

  function details() {
    var fold = part("details", "", "");
    fold.append(part("summary", "", "Details"),
                part("p", "note", "In each frame. An emulator aid: a real Alto has no such lamps."),
                tasks,
                row("Emulator MPC ", mpc),
                row("Nova PC ", pc, moving),
                row("DP0 ", drives.DP0.heads),
                row("DP1 ", drives.DP1.heads),
                row("DAC ", dac, " samples"));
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
      var made               = part("div", "task", "");
      var name               = part("span", "name", task.name);
      taskCycles[task.name]  = part("span", "cycles", "");
      made.dataset.task      = task.name;
      made.dataset.taskGroup = task.group;
      name.title             = task.title + " task (" + task.group + ")";
      made.append(name, taskCycles[task.name]);
      tasks.append(made);
    }
  }

  function addSegment(group) {
    if (segments[group] === undefined) {
      segments[group]                   = part("span", "", "");
      segments[group].dataset.taskGroup = group;
      bar.append(segments[group]);
    }
  }

  function cyclesOfTheGroups(ran) {
    return ran.reduce(function(groups, task) {
      groups[task.group] = (groups[task.group] || 0) + task.cycles;
      return groups;
    }, {});
  }

  function drawTheBar(activity) {
    var groups = cyclesOfTheGroups(activity.tasks);
    Object.keys(groups).forEach(addSegment);
    Object.keys(segments).forEach(function(group) {
      var cycles          = groups[group] || 0;
      var segment         = segments[group];
      var share           = (activity.cycles > 0 ? 100 * cycles / activity.cycles : 0).toFixed(1) + "%";
      segment.hidden      = cycles === 0;
      segment.style.width = share;
      segment.title       = group + ": " + grouped(cycles) + " cycles, " + share;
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
    drawTheBar({ cycles: 0, tasks: [] });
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
    drawTheBar(activity);
    drawTheTasks(activity.tasks);
    activity.drives.forEach(drawDiablo);
    activity.tridents.forEach(drawLights);
    setText(mpc, activity.mpc);
    setText(pc, activity.pc);
    moving.classList.toggle("lit", activity.pcMoving);
    setText(dac, String(activity.dac));
  }

  bar.setAttribute("role", "img");
  bar.setAttribute("aria-label", "Cycles of each group of tasks in the last frame");
  element.append(heading(), bar, diabloRow("DP0"), diabloRow("DP1"));
  element.append.apply(element, tridentRows());
  element.append(row(part("span", "name", "Ether"), ether, " cycles"), details());
  return { element: element, keep: keep, draw: draw, showOff: showOff };
}
