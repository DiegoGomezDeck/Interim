function AltoCommands(commands, type) {
  var element = part("div", "commands", "");
  var choice  = part("div", "choice", "");
  var label   = part("span", "label", "");
  var text    = part("code", "", "");
  var list    = part("select", "", "");
  var button  = part("button", "type", "\u25B6\uFE0E");

  function part(tag, className, content) {
    var made         = document.createElement(tag);
    made.className   = className;
    made.textContent = content;
    return made;
  }

  function chosen() {
    return commands[list.selectedIndex];
  }

  function showTheChosen() {
    label.textContent = chosen().label;
    text.textContent  = chosen().text;
    text.title        = chosen().text;
  }

  function enable(isRunning) {
    button.disabled = !isRunning;
  }

  button.type = "button";
  button.setAttribute("aria-label", "Type the command");
  list.setAttribute("aria-label", "Command");
  list.append.apply(list, commands.map(function(command) { return part("option", "", command.label); }));
  list.addEventListener("change", showTheChosen);
  button.addEventListener("click", function() { type(chosen().typed); });
  choice.append(label, text, list);
  element.append(choice, button);
  element.hidden = commands.length === 0;
  enable(false);
  if (commands.length > 0) {
    showTheChosen();
  }
  return { element: element, enable: enable };
}
