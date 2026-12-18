var SHOW_ALL_RUNS      = "Show all runs";
var SHOW_FEATURED_RUNS = "Show featured runs";

function isFeatured(source, run) {
  if (run.featured !== undefined && run.featured !== true && run.featured !== false) {
    throw new Error("the run " + source + " says featured " + JSON.stringify(run.featured) + ": it is true or false");
  }
  return run.featured === true;
}

function RunSelection(entries) {
  this.all      = entries;
  this.featured = entries.filter(function(entry) { return entry.featured; });
  this.showsAll = !this.canToggle();
}

RunSelection.prototype.canToggle = function() {
  return this.featured.length > 0 && this.featured.length < this.all.length;
};

RunSelection.prototype.shown = function() {
  return this.showsAll ? this.all : this.featured;
};

RunSelection.prototype.toggleTitle = function() {
  return this.showsAll ? SHOW_FEATURED_RUNS : SHOW_ALL_RUNS + " (" + this.all.length + ")";
};

RunSelection.prototype.toggle = function() {
  if (this.canToggle()) {
    this.showsAll = !this.showsAll;
  }
};
