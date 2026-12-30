#include "front/modules.hpp"
#include <algorithm>
#include <set>

namespace cf::front {
namespace {
struct Scan {
  const CompileRequest &opt;
  bool full;
  Json::Array rules;
  void unit(string path, string object) {
    HeaderCache headers;
    auto pp = Preprocessor(opt, &headers).primary(path);
    auto ts = pp.parser_tokens();
    Json::Array supplies, needs, files, edges, queries;
    std::set<string> seen, imports;
    auto collect = [&](const string &file, const Preprocessed &source) {
      if (seen.insert(file).second)
        files.emplace_back(file);
      for (auto &f : source.includes) {
        if (seen.insert(f.path).second)
          files.emplace_back(f.path);
        edges.push_back({{"from", f.from},
                         {"to", f.path},
                         {"location", f.loc.json()},
                         {"system", f.system},
                         {"embedded", f.embedded}});
      }
      queries.insert(queries.end(), source.queries.begin(),
                     source.queries.end());
    };
    auto require = [&](const ModuleDirective &d, const string &via = {}) {
      if (!imports.insert(d.name).second)
        return;
      Json req{{"logical-name", d.name}};
      if (!d.lookup.empty()) {
        req["lookup-method"] = d.lookup;
        req["unique-on-source-path"] = true;
        auto file = header_path(opt, d);
        if (!file.empty())
          req["source-path"] = file.string();
      }
      if (full) {
        req["location"] = d.loc.json();
        req["reexport"] = d.exported;
        if (!via.empty())
          req["via-header"] = via;
      }
      needs.push_back(std::move(req));
    };
    for (auto &d : module_directives(ts, false)) {
      if (d.kind == ModuleDirective::Named &&
          (d.exported || d.name.contains(':'))) {
        Json info{{"logical-name", d.name},
                  {"is-interface", d.exported},
                  {"source-path", path}};
        if (full)
          info["location"] = d.loc.json();
        supplies.push_back(std::move(info));
      } else if (d.kind == ModuleDirective::Import ||
                 d.kind == ModuleDirective::Named)
        require(d);
    }
    Json rule{{"primary-output", object}};
    if (!supplies.empty())
      rule["provides"] = std::move(supplies);
    if (full) {
      collect(path, pp);
      // Header units own separate preprocessing runs. Include the
      // transitive file and probe inputs in a stable order, even when
      // several imports share the same header.
      vector<string> units;
      for (const auto &[name, source] : headers.sources)
        units.push_back(name);
      std::ranges::sort(units);
      Json::Array imported;
      for (const auto &file : units) {
        auto &header = headers.sources.at(file);
        auto &source = header.source;
        collect(header.path, source);
        imported.emplace_back(file);
        for (const auto &d : module_directives(source.parser_tokens(), false))
          if (d.kind == ModuleDirective::Import)
            require(d, file);
      }
      rule["source"] = path;
      rule["header-units"] = std::move(imported);
      rule["queries"] = std::move(queries);
      rule["files"] = std::move(files);
      rule["includes"] = std::move(edges);
      rule["target"] = opt.target.name();
      rule = opt.dialect.describe(std::move(rule));
    }
    if (!needs.empty())
      rule["requires"] = std::move(needs);
    rules.push_back(std::move(rule));
  }
};
} // namespace
Json scan(const CompileRequest &opt, string_view format,
          string_view primary_output) {
  if (format != "p1689" && format != "full")
    fail("dependency format must be p1689 or full");
  Scan context{opt, format == "full"};
  if (opt.inputs.empty())
    fail("dependency scan needs at least one source");
  if (!primary_output.empty() && opt.inputs.size() != 1)
    fail("an explicit scan object requires exactly one source");
  for (auto &path : opt.inputs) {
    auto name = fs::path(path).filename();
    name.replace_extension(opt.target.arch == Target::Wasm64  ? ".wasm"
                           : opt.target.arch == Target::VM    ? ".cfvm"
                           : opt.target.os == Target::Windows ? ".obj"
                                                              : ".o");
    context.unit(path, primary_output.empty() ? name.string()
                                              : string(primary_output));
  }
  Json report{
      {"version", 1}, {"revision", 0}, {"rules", std::move(context.rules)}};
  if (context.full) {
    report["format"] = "cfcpp.deps/1";
    report["resource-dir"] = opt.resources.string();
  }
  return report;
}
} // namespace cf::front
