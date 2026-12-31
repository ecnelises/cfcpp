#include "front/modules.hpp"
#include <algorithm>
#include <functional>
#include <span>

namespace cf::front {
vector<ModuleDirective> module_directives(const Tokens &ts, bool strict) {
  vector<ModuleDirective> result;
  auto is = [&](size_t i, string_view s) {
    return i < ts.size() && ts[i].is(s);
  };
  auto invalid = [&](Loc loc, string why) {
    fail(loc, std::move(why), strict ? "E.module.syntax" : "E.scan");
  };
  int braces = 0;
  bool start = true;
  string primary;
  for (size_t i = 0; i < ts.size(); ++i) {
    if (is(i, "{")) {
      ++braces;
      start = false;
      continue;
    }
    if (is(i, "}")) {
      --braces;
      start = true;
      continue;
    }
    if (braces)
      continue;
    if (is(i, ";")) {
      start = true;
      continue;
    }
    if (!start)
      continue;
    start = false;
    bool exported = is(i, "export");
    size_t cursor = i + exported;
    bool named = is(cursor, "module");
    if (!named && !is(cursor, "import"))
      continue;
    Loc loc = ts[cursor++].loc;
    ModuleDirective entry{named ? ModuleDirective::Named
                                : ModuleDirective::Import,
                          i, 0, loc, exported};
    if (cursor == ts.size())
      invalid(loc, "incomplete module directive");
    if (named && is(cursor, ";")) {
      entry.kind = ModuleDirective::Global;
    } else if (named && is(cursor, ":") && is(cursor + 1, "private")) {
      entry.kind = ModuleDirective::Private;
      cursor += 2;
    } else if (!named && ts[cursor].kind == Kind::String) {
      entry.lookup = "include-quote";
      entry.name = ts[cursor++].text;
    } else if (!named && is(cursor, "<")) {
      entry.lookup = "include-angle";
      while (cursor < ts.size() && !is(cursor, ">") && !is(cursor, ";"))
        entry.name += ts[cursor++].text;
      if (!is(cursor, ">"))
        invalid(loc, "unterminated header import");
      entry.name += ts[cursor++].text;
    } else {
      if (!named && is(cursor, ":")) {
        if (primary.empty())
          invalid(loc, "partition import outside a named module");
        entry.name = primary + ":";
        ++cursor;
      }
      // module and import are contextual. An ordinary declarator or a
      // call expression involving one of these names is not a directive.
      if (cursor >= ts.size() || !ts[cursor].id()) {
        if (exported || !entry.name.empty())
          invalid(loc, "expected a module name");
        continue;
      }
      auto component = [&]() {
        if (cursor == ts.size() || !ts[cursor].id() ||
            keyword(ts[cursor].text) || is(cursor, "module") ||
            is(cursor, "import"))
          invalid(loc, "invalid module name component");
        entry.name += ts[cursor++].text;
      };
      component();
      while (is(cursor, ".") || is(cursor, ":")) {
        if (is(cursor, ":") && (!named || entry.name.contains(':')))
          invalid(
              loc,
              "a partition is imported as ':partition' from the same module");
        entry.name += ts[cursor++].text;
        component();
      }
      if (named)
        primary = entry.name.substr(0, entry.name.find(':'));
    }
    while (is(cursor, "[") && is(cursor + 1, "[")) {
      int nesting = 0;
      do {
        if (cursor == ts.size())
          invalid(loc, "unterminated module attribute");
        if (is(cursor, "["))
          ++nesting;
        if (is(cursor, "]"))
          --nesting;
        ++cursor;
      } while (nesting);
    }
    if (!is(cursor, ";"))
      invalid(loc, "expected ';' after module directive");
    entry.end = cursor + 1;
    result.push_back(std::move(entry));
    i = cursor;
    start = true;
  }
  return result;
}

fs::path header_path(const CompileRequest &opt, const ModuleDirective &d) {
  if (d.name.size() < 3 || d.name.contains('\0'))
    return {};
  auto name = d.name.substr(1, d.name.size() - 2);
  auto paths = header_search(opt);
  if (d.lookup == "include-quote")
    paths.insert(paths.begin(), fs::path(d.loc.file.str()).parent_path());
  for (auto &directory : paths) {
    auto path = directory / name;
    if (opt.project.contains(path))
      return path.lexically_normal();
  }
  return {};
}

// Imported units stop at the private directive. Keep the directive
// itself so import still checks definitions required at that boundary.
size_t ModuleUnit::import_limit() const {
  for (const auto &d : directives)
    if (d.kind == ModuleDirective::Private)
      return d.end;
  return tokens.size();
}

void ModuleUnit::check_name() const {
  auto first = name.substr(0, name.find_first_of(".:"));
  if ((first.starts_with("std") &&
       first.find_first_not_of("0123456789", 3) == string::npos) ||
      name.contains("__"))
    fail(location, "module name reserved for the implementation",
         "E.module.reserved");
}

void ModuleUnit::describe() {
  directives = module_directives(tokens, true);
  bool global = false, private_part = false;
  size_t last = 0;
  for (auto &d : directives) {
    switch (d.kind) {
    case ModuleDirective::Global:
      if (d.begin || d.exported)
        fail(d.loc, "global module fragment must come first",
             "E.module.global");
      global = true;
      break;
    case ModuleDirective::Named: {
      if (header || !name.empty() || (!global && d.begin))
        fail(d.loc, "misplaced module declaration", "E.module.declaration");
      if (global)
        for (size_t i = last; i < d.begin; ++i)
          if (tokens[i].loc.file == path)
            fail(tokens[i].loc,
                 "only preprocessing directives are permitted "
                 "in the global module fragment",
                 "E.module.global");
      interface = d.exported;
      name = d.name;
      location = d.loc;
      check_name();
      break;
    }
    case ModuleDirective::Private:
      if (!interface || partition() || private_part || d.exported)
        fail(d.loc, "private fragment requires a primary interface unit",
             "E.module.private");
      private_part = true;
      break;
    case ModuleDirective::Import:
      if (d.exported && (!interface || private_part))
        fail(d.loc, "re-export requires a module interface", "E.module.export");
      if (global && name.empty())
        fail(d.loc, "import in global module fragment", "E.module.global");
      if (!name.empty() && !header && d.begin != last)
        fail(d.loc, "imports must precede declarations in module purview",
             "E.module.order");
      if (!name.empty() && (d.name == name || d.name == primary()))
        fail(d.loc, "module unit imports itself", "E.module.cycle");
      break;
    }
    last = d.end;
  }
  if (global && name.empty())
    fail(directives.front().loc, "missing named module declaration",
         "E.module.declaration");
}

Json ModuleUnit::summary() const {
  Json::Array dependencies;
  for (auto &d : directives)
    if (d.provider)
      dependencies.push_back({{"name", d.name},
                              {"exported", d.exported},
                              {"location", d.loc.json()}});
  return {{"name", name},
          {"interface", interface},
          {"partition", partition()},
          {"imports", std::move(dependencies)}};
}

namespace {
ModuleUnit source_unit(string path, Preprocessed pp, string header = {}) {
  ModuleUnit unit;
  unit.path = std::move(path);
  unit.header = !header.empty();
  unit.name = std::move(header);
  unit.location = {unit.path, 1, 1};
  unit.tokens = std::move(pp).parser_tokens();
  unit.warnings = std::move(pp.warnings);
  unit.includes = std::move(pp.includes);
  unit.describe();
  return unit;
}

bool same_source(const ModuleUnit &a, const ModuleUnit &b) {
  if (a.declarations || b.declarations)
    return a.declarations && b.declarations && a.path == b.path &&
           a.name == b.name &&
           a.declarations->json().dump() == b.declarations->json().dump();
  auto content = [&](const ModuleUnit &unit) {
    auto tokens = std::span(unit.tokens);
    return a.private_omitted || b.private_omitted
               ? tokens.first(unit.import_limit())
               : tokens;
  };
  auto left = content(a), right = content(b);
  if (a.name != b.name || a.header != b.header || a.interface != b.interface ||
      left.size() != right.size())
    return false;
  // File indices are local to each image. Number the inclusions of each
  // path in order of first use, so merging two paths through a diamond
  // cannot silently change which fragments are replayed together.
  struct Groups {
    Map<std::unordered_map<unsigned, unsigned>> files;
    unsigned number(const Token &token) {
      auto &ids = files[token.loc.file];
      return ids.try_emplace(token.inclusion, unsigned(ids.size()))
          .first->second;
    }
  } first, second;
  for (size_t i = 0; i < left.size(); ++i) {
    auto &x = left[i];
    auto &y = right[i];
    if (x.kind != y.kind || x.text != y.text || x.space != y.space ||
        x.packing != y.packing || x.loc.file != y.loc.file ||
        x.loc.line != y.loc.line || x.loc.column != y.loc.column)
      return false;
    if (i && x.inclusion == left[i - 1].inclusion &&
        y.inclusion == right[i - 1].inclusion &&
        x.loc.file == left[i - 1].loc.file)
      continue;
    if (first.number(x) != second.number(y))
      return false;
  }
  return true;
}
} // namespace

ModuleUnit &ModuleGraph::register_unit(ModuleUnit unit, bool dependency) {
  if (unit.provides()) {
    if (auto seen = providers.find(unit.name); seen != providers.end()) {
      auto &old = *seen->second;
      if ((dependency || !old.primary_input) && same_source(old, unit)) {
        // A dependency may have arrived before a complete source root.
        // Retain the full body in the stable, previously registered slot.
        if (old.private_omitted && !unit.private_omitted)
          std::swap(old, unit);
        // Identical import spellings can resolve to different header units.
        // Check a source provider again when its imports are resolved.
        for (size_t i = 0; i < unit.directives.size(); ++i) {
          auto &d = old.directives[i];
          auto &other = unit.directives[i];
          if (!other.provider)
            continue;
          auto &name = other.provider->name;
          if ((d.provider && d.provider->name != name) ||
              (!d.expected_provider.empty() && d.expected_provider != name))
            fail(d.loc, "inconsistent providers for '" + d.name + "'",
                 "E.module.duplicate");
          d.expected_provider = name;
        }
        return old;
      }
      Error error(unit.location, "duplicate provider of '" + unit.name + "'",
                  "E.module.duplicate");
      error.notes.emplace_back(old.location, "previous provider");
      throw error;
    }
  }
  auto &saved = units.emplace_back(std::move(unit));
  if (saved.provides())
    providers.emplace(saved.name, &saved);
  return saved;
}

ModuleUnit &ModuleGraph::add(string path, std::optional<string_view> source) {
  auto load = [&]() -> ModuleUnit & {
    if (!source && path.ends_with(".cfmi"))
      return read_interface(path, {}, true);
    auto pp = Preprocessor(opt, &headers).primary(path, source);
    return register_unit(source_unit(path, std::move(pp)));
  };
  auto &unit = load();
  if (unit.primary_input)
    fail(unit.location, "duplicate module input '" + unit.name + "'",
         "E.module.duplicate");
  unit.primary_input = true;
  roots.push_back(&unit);
  return unit;
}

ModuleUnit &ModuleGraph::resolve(ModuleDirective &d) {
  if (d.provider)
    return *d.provider;
  if (!d.lookup.empty()) {
    auto path = header_path(opt, d);
    if (path.empty())
      fail(d.loc, "header unit not found: " + d.name, "E.module.header");
    string name = "@" + opt.project.identity(path);
    if (auto it = providers.find(name); it != providers.end())
      return *it->second;
    auto found = headers.sources.find(name.substr(1));
    auto pp = found == headers.sources.end()
                  ? Preprocessor(opt, &headers).run(path)
                  : std::move(found->second.source);
    return register_unit(source_unit(path.string(), std::move(pp), name));
  }
  if (auto it = providers.find(d.name); it != providers.end())
    return *it->second;
  if (d.name == "std" || d.name == "std.compat") {
    if (opt.dialect.year < 23)
      fail(d.loc, "standard library modules require C++23",
           "E.module.standard");
    if (opt.nostdinc || opt.resources.empty())
      fail(d.loc, "no standard library module available", "E.module.missing");
    if (opt.dependencies)
      opt.dependencies->push_back({opt.resources / "drafts.json", true});
    auto index = require_input(opt.project.json(opt.resources / "drafts.json"));
    const auto &edition = index.at(opt.dialect.base());
    string text;
    for (auto group : {"cpp", "cxx_wrappers", "c_interop"}) {
      if (string_view(group) == "c_interop" && d.name == "std")
        continue;
      for (auto &entry : edition.at(group).array()) {
        auto header = entry.str();
        if (opt.project.contains(opt.resources / "c++/include" / header) ||
            opt.project.contains(opt.resources / "runtime/include" / header))
          text += "#include <" + header + ">\n";
      }
    }
    CompileRequest options = opt;
    options.include.clear();
    options.system_include.clear();
    options.after_include.clear();
    options.defines.clear();
    string label = "<module " + d.name + ">";
    return register_unit(
        source_unit(label, Preprocessor(options).run(label, text), d.name));
  }
  auto file = d.name + ".cfmi";
  std::ranges::replace(file, ':', '-');
  for (auto &dir : opt.module_paths)
    if (auto path = dir / file; opt.project.contains(path))
      return read_interface(path, d.name);
  fail(d.loc, "no provider for imported module '" + d.name + "'",
       "E.module.missing");
}

void ModuleGraph::visit(ModuleUnit &unit, const Loc &use) {
  if (completed.contains(&unit))
    return;
  if (visiting.size() >= 128)
    fail(use, "module dependency depth exceeded", "E.module.depth");
  if (!visiting.insert(&unit).second) {
    Error error(use, "cyclic import of '" + unit.name + "'", "E.module.cycle");
    error.notes.emplace_back(unit.location, "module declared here");
    throw error;
  }
  for (auto &d : unit.directives) {
    if (d.kind != ModuleDirective::Import &&
        !(d.kind == ModuleDirective::Named && !unit.provides()))
      continue;
    d.provider = &resolve(d);
    if (!d.expected_provider.empty() && d.provider->name != d.expected_provider)
      fail(d.loc, "stale dependency for '" + d.name + "'",
           "E.module.duplicate");
    if (d.exported && d.provider->partition() && !d.provider->interface)
      fail(d.loc, "cannot re-export an implementation partition",
           "E.module.export");
    visit(*d.provider, d.loc);
  }
  visiting.erase(&unit);
  completed.insert(&unit);
  // In a source-only VM run the driver also supplies the link step.
  // Translate complete providers once in their own context, preserving
  // TU-local names and avoiding duplicate initialization on diamond imports.
  if (unit.primary_input || (opt.source_run && !unit.header &&
                             !unit.declarations && !unit.private_omitted))
    ordered.push_back(&unit);
}

const vector<ModuleUnit *> &ModuleGraph::plan(ModuleUnit *only) {
  visiting.clear();
  for (auto &spec : opt.module_files) {
    auto equal = spec.find('=');
    if (equal == string::npos)
      read_interface(spec);
    else
      read_interface(spec.substr(equal + 1), spec.substr(0, equal));
  }
  for (auto root : roots)
    if (!only || only == root)
      visit(*root, root->location);
  return ordered;
}
} // namespace cf::front
