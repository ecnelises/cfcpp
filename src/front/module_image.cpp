#include "base/image_target.hpp"
#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
namespace {
bool has_private(const ModuleUnit &unit) {
  return std::ranges::any_of(unit.directives, [](const auto &d) {
    return d.kind == ModuleDirective::Private;
  });
}

Json imports(const ModuleUnit &unit, size_t limit) {
  Json::Array edges;
  for (auto &d : unit.directives)
    if (d.provider && d.end <= limit)
      edges.push_back({{"name", d.name},
                       {"unit", d.provider->name},
                       {"reexport", d.exported},
                       {"lookup", d.lookup}});
  return edges;
}

// The interface is a source-independent replay of preprocessed tokens.
// File indices preserve diagnostics without repeating the path per token.
Json freeze(const ModuleUnit &unit, size_t limit) {
  Json::Array files, tokens;
  tokens.reserve(limit);
  // Each expansion gets its own file index. Repeated paths are legal
  // and an older image simply has one group per source file.
  Map<std::unordered_map<unsigned, int>> ids;
  for (size_t i = 0; i < limit; ++i) {
    const auto &t = unit.tokens[i];
    auto [it, added] = ids[t.loc.file].emplace(t.inclusion, int(files.size()));
    if (added)
      files.push_back(t.loc.file.str());
    Json::Array row{int(t.kind), t.text,       it->second,
                    t.loc.line,  t.loc.column, t.space};
    if (t.packing)
      row.push_back(int(t.packing));
    tokens.push_back(std::move(row));
  }
  // An initializer_list has const elements. Putting the token table
  // into one would deep-copy every row after the move.
  Json stored{
      {"name", unit.name}, {"path", unit.path}, {"header", unit.header}};
  stored["files"] = std::move(files);
  stored["tokens"] = std::move(tokens);
  stored["imports"] = imports(unit, limit);
  return stored;
}

Json freeze(const ModuleUnit &unit, const ModuleDeclarations &declarations) {
  Json stored{{"name", unit.name}, {"path", unit.path}, {"header", false}};
  stored["imports"] = imports(unit, unit.import_limit());
  stored["declarations"] = declarations.json();
  return stored;
}

ModuleUnit thaw(const Json &stored, Loc loc, const Dialect &dialect) {
  ModuleUnit unit;
  unit.path = stored.at("path").str();
  unit.location = {unit.path, 1, 1};
  auto name = stored.at("name").str();
  unit.header = stored.at("header").boolean();
  if (!stored.get("declarations").null()) {
    if (unit.header || !stored.get("files").null() ||
        !stored.get("tokens").null() || !stored.get("private_omitted").null() ||
        unit.path.empty() || unit.path.contains('\0'))
      fail(loc, "mixed replay and semantic module data", "E.module.image");
    unit.declarations =
        ModuleDeclarations::read(stored.at("declarations"), name, dialect);
    unit.location = unit.declarations->location;
    unit.interface = true;
    unit.name = name;
    unit.check_name();
    unit.directives.push_back(
        {ModuleDirective::Named, 0, 0, unit.location, true, name});
    for (auto &edge : unit.declarations->imports)
      unit.directives.push_back({ModuleDirective::Import, 0, 0, edge.location,
                                 edge.reexport, edge.name});
    return unit;
  }
  if (unit.header) {
    if (!name.starts_with('@') && name != "std" && name != "std.compat")
      fail(loc, "invalid header unit identity", "E.module.image");
    unit.name = name;
  }
  vector<SourceName> files;
  for (auto &path : stored.at("files").array())
    files.emplace_back(path.str());
  auto &tokens = stored.at("tokens").array();
  unit.tokens.reserve(tokens.size());
  for (auto &entry : tokens) {
    auto &row = entry.array();
    if (row.size() != 6 &&
        (row.size() != 7 || !valid_packing(row[6].integer())))
      fail(loc, "malformed module token", "E.module.image");
    int kind = row[0].integer(), file = row[2].integer();
    int line = row[3].integer(), column = row[4].integer();
    if (kind < 0 || kind > int(Kind::Punct) || file < 0 ||
        size_t(file) >= files.size() || line < 0 || column < 0 ||
        row[1].str().empty())
      fail(loc, "invalid module token or source location", "E.module.image");
    unit.tokens.push_back({Kind(kind),
                           row[1].str(),
                           {files[file], line, column},
                           row[5].boolean()});
    unit.tokens.back().inclusion = unsigned(file);
    if (row.size() == 7)
      unit.tokens.back().packing = uint8_t(row[6].integer());
  }
  unit.describe();
  if (!unit.provides() || name != unit.name)
    fail(loc, "interface does not declare the recorded module",
         "E.module.image");
  return unit;
}
} // namespace

Json ModuleGraph::image(const ModuleUnit &root, bool import_only) const {
  if (!root.provides() || root.header)
    fail(root.location, "expected a module interface or partition",
         "E.module.interface");
  Json::Array sources;
  std::unordered_set<const ModuleUnit *> seen;
  auto freeze_unit = [&](auto &&visit, const ModuleUnit &unit) -> void {
    if (!seen.insert(&unit).second)
      return;
    auto limit =
        (import_only || boundary) ? unit.import_limit() : unit.tokens.size();
    for (auto &d : unit.directives)
      if (d.provider && d.end <= limit)
        visit(visit, *d.provider);
    auto &declarations = &unit == &root ? boundary : unit.declarations;
    auto stored =
        declarations ? freeze(unit, *declarations) : freeze(unit, limit);
    if (!declarations &&
        (unit.private_omitted || (import_only && has_private(unit))))
      stored["private_omitted"] = true;
    if (&unit != &root && !unit.header)
      stored["exports"] = observed_exports.at(&unit);
    sources.push_back(std::move(stored));
  };
  freeze_unit(freeze_unit, root);
  auto format = boundary      ? "cfcpp.semantic/1"
                : import_only ? "cfcpp.import/1"
                              : "cfcpp.bmi/1";
  Json result{{"format", format},
              {"target", opt.target.name()},
              {"freestanding", opt.freestanding},
              {"module", root.name},
              {"export_format", "cfcpp.exports/1"}};
  result["exports"] = observed_exports.at(&root);
  result["units"] = std::move(sources);
  return opt.dialect.describe(std::move(result));
}

ModuleUnit &ModuleGraph::read_interface(const fs::path &path,
                                        string_view expected, bool primary) {
  Loc loc{path.string(), 1, 1};
  if (opt.dependencies)
    opt.dependencies->push_back({path});
  auto data = opt.project.json(path);
  if (!data)
    fail(loc, data.error().what(), "E.module.image");
  try {
    auto &image = *data;
    bool semantic = image.at("format").str() == "cfcpp.semantic/1";
    bool import_only = semantic || image.at("format").str() == "cfcpp.import/1";
    if (primary && import_only)
      fail(loc, "an import-only image cannot define a translation unit",
           "E.module.import_only");
    if (!import_only && image.at("format").str() != "cfcpp.bmi/1")
      fail(loc, "unsupported module interface format", "E.module.image");
    if (image_target_name(image) != opt.target.name())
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
    if (import_only && !indexed)
      fail(loc, "import-only image requires an export index", "E.module.image");
    if (indexed && image.at("export_format").str() != "cfcpp.exports/1")
      fail(loc, "unsupported export index format", "E.module.image");
    Map<ModuleUnit *> previous;
    std::unordered_set<string> imported;
    ModuleUnit *last = nullptr;
    for (auto &stored : image.at("units").array()) {
      auto unit = thaw(stored, loc, opt.dialect);
      if ((unit.name == root && semantic != bool(unit.declarations)) ||
          (unit.declarations && !indexed))
        fail(loc, "inconsistent semantic module image", "E.module.image");
      if (!stored.get("private_omitted").null())
        unit.private_omitted = stored.at("private_omitted").boolean();
      if ((import_only && !unit.private_omitted && has_private(unit)) ||
          (unit.private_omitted &&
           (!indexed || (!import_only && unit.name == root) ||
            unit.directives.empty() ||
            unit.directives.back().kind != ModuleDirective::Private ||
            unit.directives.back().end != unit.tokens.size())))
        fail(loc, "invalid private fragment in module image", "E.module.image");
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
        if (unit.declarations && !found->second->declarations)
          fail(loc, "replay dependency in semantic module", "E.module.image");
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
