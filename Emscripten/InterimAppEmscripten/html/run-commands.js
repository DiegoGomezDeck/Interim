function RunCommands(prefix, typeOnTheAlto) {
  var panel    = document.getElementById(prefix + "Commands");
  var label    = document.getElementById(prefix + "CommandLabel");
  var select   = document.getElementById(prefix + "Command");
  var button   = document.getElementById(prefix + "TypeCommand");
  var commands = [];

  function chosen() {
    return commands[select.selectedIndex] || commands[0];
  }

  function showChosen() {
    Module.showMarkedText(button, "Type `" + chosen().text + "`");
  }

  function optionOf(command) {
    var option         = document.createElement("option");
    option.textContent = command.label;
    return option;
  }

  function use(offered) {
    commands          = offered;
    panel.hidden      = commands.length === 0;
    label.hidden      = commands.length !== 1;
    label.textContent = commands.length === 1 ? commands[0].label : "";
    select.hidden     = commands.length < 2;
    select.replaceChildren.apply(select, commands.map(optionOf));
    if (commands.length > 0) {
      showChosen();
    }
  }

  function enable(running) {
    button.disabled = !running;
  }

  select.addEventListener("change", showChosen);
  button.addEventListener("click", function() { typeOnTheAlto(chosen().typed); });
  return { use: use, enable: enable };
}
