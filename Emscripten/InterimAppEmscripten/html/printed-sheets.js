var REVOKE_MILLIS = 60000;

function download(blob, name) {
  var link = document.createElement("a");
  link.href     = URL.createObjectURL(blob);
  link.download = name;
  link.click();
  setTimeout(function() { URL.revokeObjectURL(link.href); }, REVOKE_MILLIS);
}

function sheetFigure(pages, png, fileName) {
  var blob   = new Blob([png], { type: "image/png" });
  var figure = document.createElement("figure");
  var image  = document.createElement("img");
  var button = document.createElement("button");
  image.src          = URL.createObjectURL(blob);
  image.alt          = "Page " + pages;
  button.type        = "button";
  button.textContent = "Download PNG";
  button.addEventListener("click", function() { download(blob, fileName); });
  figure.append(image, button);
  return figure;
}
