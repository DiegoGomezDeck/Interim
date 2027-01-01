function Setup(element, keptSetups, show) {
  var RETURN     = "Enter";
  var NOTHING    = function() {};
  var rows       = Array.from(element.querySelectorAll("[data-setting]"));
  var skipping   = element.querySelector("#roomSkipSetup");
  var back       = element.querySelector("#setupBack");
  var go         = element.querySelector("#setupGo");
  var offer      = element.querySelector("#setupOffer");
  var take       = element.querySelector("#setupTake");
  var origin     = element.querySelector("#setupOrigin");
  var background = element.querySelector("#roomBackgroundAndBorder");
  var demo       = null;
  var setup      = null;
  var atFirst    = "";
  var taken      = null;
  var notTaken   = null;
  var isEntering = false;
  var leave      = NOTHING;
  var goBack     = NOTHING;

  function isSwitch(row) {
    return row.classList.contains("switch");
  }

  function valueOf(row) {
    return isSwitch(row) ? row.querySelector("input").checked : row.querySelector("input:checked").value;
  }

  function values() {
    return Object.fromEntries(rows.map(function(row) { return [row.dataset.setting, valueOf(row)]; }));
  }

  function text() {
    return JSON.stringify(values());
  }

  function fillRow(row, value) {
    if (isSwitch(row)) {
      row.querySelector("input").checked = value;
    }
    else {
      row.querySelector("input[value='" + value + "']").checked = true;
    }
  }

  function fill(wanted) {
    rows.forEach(function(row) { fillRow(row, wanted[row.dataset.setting]); });
    showWhatIsChosen();
  }

  function showWhatIsChosen() {
    var chosen = values();
    rows.filter(function(row) { return !isSwitch(row); }).forEach(function(row) {
      row.querySelector(".chosen").textContent = row.querySelector("input:checked").getAttribute("aria-label");
    });
    element.querySelector("#roomFansAndMotors").disabled = !chosen.hardwareSound;
    show(chosen);
    showWhereTheyComeFrom();
  }

  function showWhereTheyComeFrom() {
    if (!isEntering) {
      origin.textContent = setup.yours;
    }
    else if (taken !== null && text() === taken) {
      origin.textContent = setup.proposed;
    }
    else {
      origin.textContent = text() === atFirst ? setup.origin : setup.yours;
    }
    take.textContent = taken === null ? setup.take : words().takeYoursBack;
  }

  function words() {
    return Module.setupWords(demo.hasStarts);
  }

  function takeOrGiveBack() {
    if (taken === null) {
      notTaken = values();
      fill(Object.assign({}, notTaken, JSON.parse(setup.proposal)));
      taken = text();
    }
    else {
      fill(notTaken);
      taken = null;
    }
    showWhereTheyComeFrom();
  }

  function noteOn(row, className, words) {
    var note         = document.createElement("span");
    note.className   = className;
    note.textContent = words;
    (row.querySelector(".switchName") || row).append(note);
  }

  function clearTheMarks() {
    element.querySelectorAll(".proposed, .keptOff").forEach(function(note) { note.remove(); });
    rows.forEach(function(row) { row.classList.remove("differs"); });
  }

  function markWhatDiffers() {
    rows.forEach(function(row) {
      var mark  = setup.marks[row.dataset.setting];
      var sound = setup.keptOff[row.dataset.setting];
      row.classList.toggle("differs", mark !== undefined);
      if (mark !== undefined) {
        noteOn(row, "proposed", mark);
      }
      if (sound !== undefined) {
        noteOn(row, "keptOff", sound);
      }
    });
    background.open = setup.marks.background !== undefined || setup.marks.border !== undefined;
  }

  function offerWhatIsProposed() {
    offer.hidden = setup.differences === "";
    element.querySelector("#setupComesWith").textContent    = setup.comesWith;
    element.querySelector("#setupDifferences").textContent  = setup.differences;
    element.querySelector("#setupYoursAreKept").textContent = ". " + setup.yoursAreKept;
  }

  function read(entered) {
    demo     = entered;
    setup    = Module.roomSetup(keptSetups.of(demo.file), keptSetups.last(), demo.file, demo.text, demo.isASnapshot);
    atFirst  = JSON.stringify(JSON.parse(setup.values));
    taken    = null;
    notTaken = null;
    element.querySelector("#roomButton").disabled                 = false;
    element.querySelector("[data-setting=cableAndDevices]").hidden = !setup.isWired;
  }

  function open(starting, label, action, startedFrom) {
    isEntering                       = starting;
    leave                            = action;
    skipping.checked                 = setup.skips;
    go.firstElementChild.textContent = label;
    go.classList.toggle("starts", starting);
    element.querySelector("#setupSkipping").textContent = words().aboutSkipping;
    element.querySelector("#setupRoom").textContent     = demo.name;
    element.querySelector("#setupStart").textContent    = startedFrom;
    clearTheMarks();
    offer.hidden                              = true;
    element.hidden                            = false;
    element.querySelector(".parts").scrollTop = 0;
  }

  function keepWhatChanged() {
    keptSetups.keep(demo.file, Module.setupChanged(keptSetups.of(demo.file), text(), skipping.checked));
    keptSetups.keepLast(text());
  }

  function keepWhatStarts() {
    keptSetups.keep(demo.file, Module.setupStarted(keptSetups.of(demo.file), keptSetups.last(), demo.file, demo.text, text(), skipping.checked));
    keptSetups.keepLast(text());
  }

  function enter(entered) {
    read(entered);
    return new Promise(function(start) {
      if (!setup.asks || demo.neverAsks) {
        fill(JSON.parse(setup.values));
        keptSetups.keepLast(text());
        start();
        return;
      }
      open(true, words().start, function() {
        keepWhatStarts();
        start();
      }, demo.startedFrom);
      markWhatDiffers();
      offerWhatIsProposed();
      goBack                                 = demo.back || demo.toTheLobby;
      back.hidden                            = false;
      back.querySelector("span").textContent = demo.back ? "Back" : "Lobby";
      fill(JSON.parse(setup.values));
      element.focus({ preventScroll: true });
    });
  }

  function change(edited, done) {
    read(edited);
    open(false, words().done, done, "");
    back.hidden     = true;
    background.open = false;
    fill(JSON.parse(setup.values));
    element.focus({ preventScroll: true });
  }

  function close() {
    element.hidden = true;
  }

  function isOpen() {
    return !element.hidden;
  }

  function finish() {
    isEntering = false;
    close();
    leave();
  }

  function takeTheChange() {
    showWhatIsChosen();
    if (!isEntering) {
      keepWhatChanged();
    }
  }

  function startWithReturn(event) {
    if (isOpen() && event.key === RETURN && !event.repeat && !event.metaKey && event.target.closest("button, a, summary") === null && document.querySelector("dialog[open]") === null) {
      event.preventDefault();
      event.stopPropagation();
      finish();
    }
  }

  element.addEventListener("change", takeTheChange);
  take.addEventListener("click", takeOrGiveBack);
  go.addEventListener("click", finish);
  back.addEventListener("click", function() {
    close();
    goBack();
  });
  window.addEventListener("keydown", startWithReturn, true);
  return { enter: enter, change: change, close: close, isOpen: isOpen, values: text };
}
