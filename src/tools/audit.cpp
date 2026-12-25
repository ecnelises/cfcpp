#include "front/modules.hpp"
#include "tools/options.hpp"

namespace cf {
namespace {
// This probe deliberately does not instantiate arbitrary library templates.
// A successful #include says nothing about the completeness of a header.
Json inspect(const Options &opt, front::ModuleGraph &graph,
             front::ModuleUnit &pp, bool lower) {
  graph.plan(&pp);
  front::Context ctx(opt);
  graph.translate(ctx, pp);
  if (lower)
    front::lower(ctx);
  Json result{{"status", "accepted"},
              {"warnings", pp.warnings},
              {"functions", int(ctx.functions.size())},
              {"records", int(ctx.records.size())},
              {"templates", int(ctx.templates.size())}};
  if (!pp.includes.empty())
    result["include"] = pp.includes.front().path;
  return result;
}

Json probe(const Options &opt, const string &path, string_view text,
           bool lower) {
  try {
    front::ModuleGraph graph(opt);
    return inspect(opt, graph, graph.add(path, text), lower);
  } catch (const Error &ex) {
    return {{"status", "rejected"}, {"diagnostic", ex.json()}};
  }
}

Json headers(const Options &opt, const Json &index) {
  if (index.at("draft").str() != opt.dialect.draft())
    fail("header inventory does not match language draft");
  Json::Array results;
  int missing = 0, rejected = 0, accepted = 0;
  for (auto group : {"cpp", "cxx_wrappers", "c_interop"}) {
    for (auto &name : index.at(group).array()) {
      const string &h = name.str();
      Json info;
      // Test the same search paths, sysroot and dialect gates as a user.
      auto has_include = "#if __has_include(<" + h + ">)\n1\n#endif\n";
      auto pp = front::Preprocessor(opt).run("<header-presence>", has_include);
      if (pp.parser_tokens().empty()) {
        info["status"] = "missing";
        ++missing;
      } else {
        auto include = "#include <" + h + ">\n";
        info = probe(opt, "<isolated-include>", include + include, true);
        if (info.at("status").str() == "accepted")
          ++accepted;
        else
          ++rejected;
      }
      info["name"] = name;
      info["category"] = group;
      results.push_back(std::move(info));
    }
  }
  return {
      {"format", "cfcpp.headers/1"},
      {"draft", opt.dialect.draft()},
      {"target", opt.target.name()},
      {"url", index.at("url")},
      {"sources", index.at("sources")},
      {"method",
       "isolated double inclusion followed by lowering and IR verification"},
      {"total", int(results.size())},
      {"accepted", accepted},
      {"missing", missing},
      {"rejected", rejected},
      {"headers", std::move(results)}};
}
} // namespace

Result<int> audit(const Options &opt) {
  if (opt.action == Action::Headers) {
    if (!opt.inputs.empty())
      return failure("--headers takes no input files");
    if (opt.resources.empty())
      return failure("cannot locate drafts.json, use --resource-dir");
    auto index = opt.project.json(opt.resources / "drafts.json");
    if (!index)
      return std::unexpected(std::move(index).error());
    return opt.send_json(
        opt.dialect.describe(headers(opt, index->at(opt.dialect.base()))));
  }
  if (opt.inputs.empty())
    return failure("--matrix expects at least one source file");
  vector<Dialect> versions{{20}, {23}, {26}};
  if (opt.dialect.future)
    versions.push_back(opt.dialect);
  // Read each file (including standard input) once. Within each dialect
  // resolve providers together and diagnose unrelated roots independently.
  vector<std::optional<string>> inputs;
  for (auto &path : opt.inputs) {
    if (path.ends_with(".cfmi")) {
      inputs.emplace_back();
      continue;
    }
    auto text = opt.project.read(path);
    if (!text)
      return std::unexpected(std::move(text).error());
    inputs.emplace_back(std::move(*text));
  }
  vector<Json::Array> results(inputs.size());
  for (auto &dialect : versions) {
    Options opts = opt;
    opts.dialect = dialect;
    SpecializationTrace trace;
    SemanticTrace semantics;
    if (opt.trace_semantics)
      opts.semantics = &semantics;
    if (opt.trace_specializations)
      opts.specializations = &trace;
    front::ModuleGraph graph(opts);
    vector<front::ModuleUnit *> units(inputs.size());
    auto record = [&](size_t index, Json info) {
      if (opts.specializations) {
        info["specializations"] = trace.json(dialect);
        trace.reset();
      }
      if (opts.semantics) {
        info["semantics"] = semantics.json(dialect);
        semantics.reset();
      }
      info["draft"] = dialect.draft();
      results[index].push_back(dialect.describe(std::move(info)));
    };
    auto reject = [&](size_t index, const Error &ex) {
      record(index, {{"status", "rejected"}, {"diagnostic", ex.json()}});
    };
    for (size_t i = 0; i < inputs.size(); ++i) {
      try {
        units[i] = &graph.add(opt.inputs[i], inputs[i]);
      } catch (const Error &ex) {
        reject(i, ex);
      }
    }
    for (size_t i = 0; i < inputs.size(); ++i)
      if (units[i]) {
        try {
          record(i, inspect(opts, graph, *units[i], false));
        } catch (const Error &ex) {
          reject(i, ex);
        }
      }
  }
  Json::Array sources;
  for (size_t i = 0; i < opt.inputs.size(); ++i)
    sources.push_back(
        {{"path", opt.inputs[i]}, {"modes", std::move(results[i])}});
  return opt.send_json({{"format", "cfcpp.matrix/1"},
                        {"target", opt.target.name()},
                        {"method", "front-end acceptance by language mode"},
                        {"sources", std::move(sources)}});
}
} // namespace cf
