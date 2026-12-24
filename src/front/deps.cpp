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
    auto pp = Preprocessor(opt).run(path);
    auto ts = pp.parser_tokens();
    Json::Array supplies, needs, files, edges;
    std::set<string> seen, imports;
    files.emplace_back(path);
    seen.insert(path);
    for (auto &f : pp.includes) {
      if (seen.insert(f.path).second)
        files.emplace_back(f.path);
      edges.push_back({{"from", f.from},
                       {"to", f.path},
                       {"location", f.loc.json()},
                       {"system", f.system},
                       {"embedded", f.embedded}});
    }
    auto require = [&](const ModuleDirective &d) {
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
    if (!needs.empty())
      rule["requires"] = std::move(needs);
    if (full) {
      rule["source"] = path;
      rule["files"] = std::move(files);
      rule["includes"] = std::move(edges);
      rule["target"] = opt.target.name();
      rule = opt.dialect.describe(std::move(rule));
    }
    rules.push_back(std::move(rule));
  }
};
} // namespace
Json scan(const CompileRequest &opt, string_view format) {
  if (format != "p1689" && format != "full")
    fail("dependency format must be p1689 or full");
  Scan context{opt, format == "full"};
  if (opt.inputs.empty())
    fail("dependency scan needs at least one source");
  for (auto &path : opt.inputs) {
    auto name = fs::path(path).filename();
    name.replace_extension(opt.target.arch == Target::Wasm64  ? ".wasm"
                           : opt.target.arch == Target::VM    ? ".cfvm"
                           : opt.target.os == Target::Windows ? ".obj"
                                                              : ".o");
    context.unit(path, name.string());
  }
  Json report{
      {"version", 1}, {"revision", 0}, {"rules", std::move(context.rules)}};
  if (context.full)
    report["format"] = "cfcpp.deps/1";
  return report;
}
} // namespace cf::front
