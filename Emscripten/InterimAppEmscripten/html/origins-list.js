function OriginsList(list) {
  function part(tagName, className, text) {
    var created         = document.createElement(tagName);
    created.className   = className;
    created.textContent = text;
    return created;
  }

  function siteOf(origin) {
    var link    = part("a", "site", origin.site);
    link.href   = origin.link;
    link.target = "_blank";
    link.rel    = "noopener";
    return link;
  }

  function itemOf(origin) {
    var item = document.createElement("li");
    item.append(part("div", "name", origin.name), siteOf(origin), part("div", "account", origin.account));
    return item;
  }

  return {
    show: function(origins) { list.replaceChildren.apply(list, origins.map(itemOf)); }
  };
}
