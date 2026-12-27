var REVOKE_MILLIS = 60000;

function download(blob, name) {
  var link = document.createElement("a");
  link.href     = URL.createObjectURL(blob);
  link.download = name;
  link.click();
  setTimeout(function() { URL.revokeObjectURL(link.href); }, REVOKE_MILLIS);
}

function sheetFigure(png, open, fileNameOf) {
  var blob   = new Blob([png], { type: "image/png" });
  var figure = document.createElement("figure");
  var image  = document.createElement("img");
  var sheet  = document.createElement("button");
  var button = document.createElement("button");
  image.src          = URL.createObjectURL(blob);
  sheet.type         = "button";
  sheet.className    = "openPDF";
  sheet.title        = "Open the PDF of all the sheets";
  button.type        = "button";
  button.className   = "downloadPNG";
  button.textContent = "PNG";
  button.title       = "Download the PNG of this sheet";
  button.addEventListener("click", function() { download(blob, fileNameOf(figure)); });
  sheet.addEventListener("click", open);
  sheet.append(image);
  figure.append(sheet, button);
  return figure;
}
