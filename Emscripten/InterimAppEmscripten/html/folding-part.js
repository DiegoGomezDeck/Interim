function FoldingPart(icon, name, className, content) {
  var element = document.createElement("details");
  var summary = document.createElement("summary");
  var title   = document.createElement("span");
  var note    = document.createElement("span");

  function rename(text) {
    title.textContent = text;
  }

  element.className = "part " + className;
  element.open      = true;
  title.className   = "partName";
  note.className    = "partNote";
  rename(name);
  content.classList.add("partBody");
  summary.append(Icon(icon), title, note, Icon("chevron"));
  element.append(summary, content);
  return { element: element, note: note, rename: rename };
}
