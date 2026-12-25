#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// The interface is a source-independent replay of preprocessed tokens.
// File indices preserve diagnostics without repeating the path per token.
Json freeze(const ModuleUnit &unit) {
  Json::Array files, tokens, edges;
  Map<int> ids;
  for (auto &t : unit.tokens) {
    auto [it, added] = ids.emplace(t.loc.file, int(files.size()));
    if (added)
      files.push_back(t.loc.file);
    tokens.push_back(Json::Array{int(t.kind), t.text, it->second, t.loc.line,
                                 t.loc.column, t.space});
  }
  for (auto &d : unit.directives)
    if (d.provider)
      edges.push_back({{"name", d.name},
                       {"unit", d.provider->name},
                       {"reexport", d.exported},
                       {"lookup", d.lookup}});
  return {{"name", unit.name},           {"path", unit.path},
          {"header", unit.header},       {"files", std::move(files)},
          {"tokens", std::move(tokens)}, {"imports", std::move(edges)}};
}

ModuleUnit thaw(const Json &stored, Loc loc) {
  ModuleUnit unit;
  unit.path = stored.at("path").str();
  unit.location = {unit.path, 1, 1};
  auto name = stored.at("name").str();
  unit.header = stored.at("header").boolean();
  if (unit.header) {
    if (!name.starts_with('@') && name != "std" && name != "std.compat")
      fail(loc, "invalid header unit identity", "E.module.image");
    unit.name = name;
  }
  auto &files = stored.at("files").array();
  for (auto &entry : stored.at("tokens").array()) {
    auto &row = entry.array();
    if (row.size() != 6)
      fail(loc, "malformed module token", "E.module.image");
    int kind = row[0].integer(), file = row[2].integer();
    int line = row[3].integer(), column = row[4].integer();
    if (kind < 0 || kind > int(Kind::Punct) || file < 0 ||
        size_t(file) >= files.size() || line < 0 || column < 0 ||
        row[1].str().empty())
      fail(loc, "invalid module token or source location", "E.module.image");
    unit.tokens.push_back({Kind(kind),
                           row[1].str(),
                           {files[file].str(), line, column},
                           row[5].boolean()});
  }
  unit.describe();
  if (!unit.provides() || name != unit.name)
    fail(loc, "interface does not declare the recorded module",
         "E.module.image");
  return unit;
}
} // namespace

Json ModuleGraph::image(const ModuleUnit &root) const {
  if (!root.provides() || root.header)
    fail(root.location, "expected a module interface or partition",
         "E.module.interface");
  Json::Array sources;
  std::unordered_set<const ModuleUnit *> seen;
  auto freeze_unit = [&](auto &&visit, const ModuleUnit &unit) -> void {
    if (!seen.insert(&unit).second)
      return;
    for (auto &d : unit.directives)
      if (d.provider)
        visit(visit, *d.provider);
    auto stored = freeze(unit);
    if (&unit != &root && !unit.header)
      stored["exports"] = observed_exports.at(&unit);
    sources.push_back(std::move(stored));
  };
  freeze_unit(freeze_unit, root);
  return opt.dialect.describe({{"format", "cfcpp.bmi/1"},
                               {"target", opt.target.name()},
                               {"freestanding", opt.freestanding},
                               {"module", root.name},
                               {"export_format", "cfcpp.exports/1"},
                               {"exports", observed_exports.at(&root)},
                               {"units", std::move(sources)}});
}

ModuleUnit &ModuleGraph::read_interface(const fs::path &path,
                                        string_view expected) {
  Loc loc{path.string(), 1, 1};
  auto data = opt.project.json(path);
  if (!data)
    fail(loc, data.error().what(), "E.module.image");
  try {
    auto &image = *data;
    if (image.at("format").str() != "cfcpp.bmi/1")
      fail(loc, "unsupported module interface format", "E.module.image");
    if (image.at("target").str() != opt.target.name())
      fail(loc, "interface target does not match this compilation",
           "E.module.target");
    auto dialect = Dialect::from_ir(image);
    if (!dialect || *dialect != opt.dialect || image.get("standard").null() ||
        image.at("freestanding").boolean() != opt.freestanding)
      fail(loc, "incompatible module language mode", "E.module.dialect");
    auto &root = image.at("module").str();
    if (!expected.empty() && expected != root)
      fail(loc,
           "expected module '" + string(expected) + "', found '" + root + "'",
           "E.module.name");
    bool indexed = !image.get("export_format").null();
    if (indexed && image.at("export_format").str() != "cfcpp.exports/1")
      fail(loc, "unsupported export index format", "E.module.image");
    Map<ModuleUnit *> previous;
    std::unordered_set<string> imported;
    ModuleUnit *last = nullptr;
    for (auto &stored : image.at("units").array()) {
      auto unit = thaw(stored, loc);
      if (previous.contains(unit.name))
        fail(loc, "duplicate unit in interface", "E.module.image");
      auto &imports = stored.at("imports").array();
      size_t next = 0;
      for (auto &d : unit.directives) {
        if (d.kind != ModuleDirective::Import)
          continue;
        if (next >= imports.size())
          fail(loc, "missing dependency in module interface", "E.module.image");
        auto &entry = imports[next++];
        auto &name = entry.at("unit").str();
        auto found = previous.find(name);
        if (found == previous.end() || entry.at("name").str() != d.name ||
            (d.lookup.empty() ? d.name != name : !found->second->header))
          fail(loc, "inconsistent module dependency", "E.module.image");
        if (indexed && (entry.at("reexport").boolean() != d.exported ||
                        entry.at("lookup").str() != d.lookup))
          fail(loc, "inconsistent import kind", "E.module.image");
        imported.insert(name);
        d.provider = found->second;
        d.expected_provider = name;
      }
      if (next != imports.size())
        fail(loc, "unexpected dependency in module interface",
             "E.module.image");
      last = &register_unit(std::move(unit), true);
      if (indexed && !last->header) {
        auto &index = (last->name == root ? image : stored).at("exports");
        auto [it, added] = expected_exports.try_emplace(last, index);
        if (!added && it->second.dump() != index.dump())
          fail(loc, "conflicting export indices for '" + last->name + "'",
               "E.module.image");
      }
      previous.emplace(last->name, last);
    }
    if (!last || last->header || last->name != root)
      fail(loc, "missing primary unit in module interface", "E.module.image");
    // Edges only point backwards. Every unit except the root must be
    // referenced so a file cannot install an unrelated provider.
    if (imported.size() + 1 != previous.size())
      fail(loc, "unrelated unit in module interface", "E.module.image");
    return *last;
  } catch (const Error &) {
    throw;
  } catch (const std::runtime_error &e) {
    fail(loc, e.what(), "E.module.image");
  }
}
} // namespace cf::front
