function SaveSnapshot(question, take, snapshotToSave, log) {
  var EXTENSION = ".snapshot";
  var name      = question.querySelector("#saveName");
  var details   = question.querySelector("#saveDescription");
  var author    = question.querySelector("#saveAuthor");
  var disks     = question.querySelector("#saveDisks");
  var roms      = question.querySelector("#saveROMs");
  var problem   = question.querySelector("#saveProblem");
  var button    = question.querySelector("#saveDownload");
  var proposal  = "";
  var taken     = null;

  function twoDigits(number) {
    return String(number).padStart(2, "0");
  }

  function proposalOf(demo, date) {
    var file = demo.substring(demo.lastIndexOf("/") + 1).replace(/\.[^.]*$/, "");
    var day  = [date.getFullYear(), twoDigits(date.getMonth() + 1), twoDigits(date.getDate())].join("-");
    return file + "-" + day + " " + twoDigits(date.getHours()) + "." + twoDigits(date.getMinutes());
  }

  function fileName() {
    return (name.value.trim() || proposal).replace(/[/:]/g, "-") + EXTENSION;
  }

  function refuse(failure) {
    problem.textContent = "Not saved: " + failure.message;
    button.disabled     = taken === null;
    log().snapshotNotSaved(failure.message);
  }

  function ask(demo) {
    proposal            = proposalOf(demo, new Date());
    name.value          = proposal;
    details.value       = "";
    author.value        = "";
    disks.checked       = true;
    roms.checked        = true;
    problem.textContent = "";
    button.disabled     = true;
    question.showModal();
    take().then(function(lanes) {
      taken           = lanes;
      button.disabled = false;
    }).catch(refuse);
  }

  function save(event) {
    event.preventDefault();
    button.disabled     = true;
    problem.textContent = "";
    snapshotToSave(taken, { description: details.value, author: author.value }, disks.checked, roms.checked).then(function(bytes) {
      download(new Blob([bytes], { type: "application/octet-stream" }), fileName());
      log().snapshotSaved(fileName().slice(0, -EXTENSION.length));
      question.close();
    }).catch(refuse);
  }

  question.querySelector("form").addEventListener("submit", save);
  question.querySelector("#saveCancel").addEventListener("click", function() { question.close(); });
  question.addEventListener("close", function() { taken = null; });
  return { ask: ask };
}
