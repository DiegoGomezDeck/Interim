#include "Origin.hpp"


Origin::Origin(const std::string& path, const std::string& name, const std::string& site, const std::string& account, const std::string& link) :
  _path(path),
  _name(name),
  _site(site),
  _account(account),
  _link(link)
{
}

const std::string& Origin::path() const {
  return _path;
}

const std::string& Origin::name() const {
  return _name;
}

const std::string& Origin::site() const {
  return _site;
}

const std::string& Origin::account() const {
  return _account;
}

const std::string& Origin::link() const {
  return _link;
}
