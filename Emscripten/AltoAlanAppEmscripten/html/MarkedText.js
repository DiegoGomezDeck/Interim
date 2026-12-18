function markedTextNodes(text) {
  return (text || "").split("`").map(function(part, index) {
    return index % 2 === 1 ? commandNode(part) : document.createTextNode(part);
  });
}

function commandNode(command) {
  var code         = document.createElement("code");
  code.textContent = command;
  return code;
}

function showMarkedText(element, text) {
  element.replaceChildren.apply(element, markedTextNodes(text));
}
