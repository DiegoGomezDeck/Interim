function PowerQuestion(question, powerOff) {
  var title        = question.querySelector("#powerTitle");
  var warning      = question.querySelector("#powerWarning");
  var confirmation = question.querySelector("#powerConfirmation");
  var asked        = null;

  function ask(machine, label) {
    var texts                = Module.powerOffQuestion(label);
    asked                    = machine;
    title.textContent        = texts.question;
    warning.textContent      = texts.warning;
    confirmation.textContent = texts.confirmation;
    question.showModal();
  }

  confirmation.addEventListener("click", function() { powerOff(asked); });
  return { ask: ask };
}
