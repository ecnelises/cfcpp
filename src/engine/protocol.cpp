#include "engine/protocol.hpp"
#include "base/utf8.hpp"
#include <algorithm>
#include <charconv>

#ifndef CFCPP_REVISION
#define CFCPP_REVISION "unknown"
#endif

namespace cf::wire {
namespace {
using Array = Json::Array;
#ifdef __EMSCRIPTEN__
static_assert(sizeof(size_t) == 8 && sizeof(void *) == 8);
constexpr string_view provider = "wasm64-emscripten/1";
#else
constexpr string_view provider = "in-process/1";
#endif

[[noreturn]] void invalid(string reason) {
  fail({}, std::move(reason), "E.request");
}
void keys(const Json &object, std::initializer_list<string_view> allowed) {
  for (auto &[key, value] : object.object())
    if (std::ranges::find(allowed, key) == allowed.end())
      invalid("unknown field '" + key + "'");
}
bool has(const Json &o, string_view key) { return o.object().contains(key); }
const Json &section(const Json &o, string_view key) {
  static const Json empty = Json::Object{};
  return has(o, key) ? o.at(key) : empty;
}
string text(const Json &o, string_view key, string fallback = {}) {
  return has(o, key) ? o.at(key).str() : fallback;
}
int limit(const Json &o, string_view name, int fallback, int minimum,
          int maximum) {
  int value = has(o, name) ? o.at(name).integer() : fallback;
  if (value < minimum || value > maximum)
    invalid("out of range limit '" + string(name) + "'");
  return value;
}
uint64_t decimal(const string &s, bool allow_sign = false) {
  if (s.empty())
    invalid("expected a decimal string");
  uint64_t value;
  auto start = s.data(), end = start + s.size();
  bool negative = allow_sign && s.front() == '-';
  auto parsed = std::from_chars(start + negative, end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end ||
      (negative && value > uint64_t(INT64_MAX) + 1))
    invalid("invalid decimal value");
  return negative ? 0 - value : value;
}
string payload(const Json &o, string_view utf8, string_view hex) {
  if (has(o, utf8) == has(o, hex))
    invalid("supply exactly one of '" + string(utf8) + "' and '" + string(hex) +
            "'");
  if (has(o, utf8))
    return o.at(utf8).str();
  try {
    return unhex(o.at(hex).str());
  } catch (const Error &) {
    invalid("invalid hex byte string");
  }
}
void stream(Json &report, string name, string data) {
  if (valid_utf8(data))
    report[name + "_utf8"] = std::move(data);
  else
    report[name + "_hex"] = hex_bytes(data);
}

Json profile(const Dialect &d) {
  Array proposals, resolutions;
  for (auto &paper : d.proposals)
    proposals.emplace_back(paper);
  for (auto &id : d.resolutions)
    resolutions.emplace_back(id);
  return {{"schema", "cfcpp.profile/1"},
          {"edition", d.name()},
          {"draft", d.draft()},
          {"defect_policy", "implementation"},
          {"proposals", std::move(proposals)},
          {"resolutions", std::move(resolutions)},
          {"target", "vm"},
          {"execution", "checked"},
          {"abi", "lp64-le-checked"},
          {"contracts", "enforce"},
          {"coverage", "partial"}};
}
Json resolve(const Json &input, Dialect &d) {
  keys(input, {"edition", "draft", "defect_policy", "proposals", "resolutions",
               "target", "execution"});
  auto parsed = Dialect::parse(text(input, "edition", "c++23"));
  if (!parsed)
    invalid(parsed.error().what());
  d = *parsed;
  if (text(input, "draft", d.draft()) != d.draft())
    invalid("draft and edition disagree");
  if (text(input, "target", "vm") != "vm" ||
      text(input, "execution", "checked") != "checked")
    invalid("only checked VM execution is available");
  if (has(input, "proposals"))
    for (auto &paper : input.at("proposals").array())
      if (auto status = d.enable(paper.str()); !status)
        invalid(status.error().what());
  if (has(input, "resolutions"))
    for (auto &id : input.at("resolutions").array())
      if (auto status = d.apply_resolution(id.str()); !status)
        invalid(status.error().what());
  auto p = profile(d);
  auto policy = text(input, "defect_policy", "implementation");
  if (policy == "as-written") {
    if (!d.resolutions.empty())
      invalid("as-written conflicts with explicit issue resolutions");
    p["requested_defect_policy"] = policy;
    p["unresolved"] =
        Array{"the full set of backported defects cannot be disabled"};
  } else if (policy != "implementation")
    invalid("unsupported defect policy");
  return p;
}
Json value(const Execution &run) {
  Json result{{"type", ir::name(run.type)}};
  if (ir::floating(run.type)) {
    string bits;
    for (int i = ir::size(run.type) - 1; i >= 0; --i)
      bits += char(*run.value >> (8 * i));
    result["bits"] = "0x" + hex_bytes(bits);
  } else if (run.type != ir::Void)
    result["decimal"] = ir::sign(run.type) ? to_string(int64_t(*run.value))
                                           : to_string(*run.value);
  return result;
}

RunOptions run_options(const Json &args, const Json &limits) {
  RunOptions run;
  run.steps = limit(limits, "vm_steps", 1000000, 1, 100000000);
  run.depth = limit(limits, "vm_depth", 512, 1, 1024);
  run.memory = limit(limits, "vm_memory", 64 << 20, 1, 256 << 20);
  run.output_limit = limit(limits, "output_bytes", 1 << 20, 0, 4 << 20);
  keys(args, {"entry", "args", "stdin_utf8", "stdin_hex", "seed"});
  run.entry = text(args, "entry", "main");
  if (run.entry.empty() || run.entry.contains('\0'))
    invalid("invalid entry name");
  if (has(args, "args"))
    for (auto &arg : args.at("args").array())
      run.args.push_back(decimal(arg.str(), true));
  if (has(args, "stdin_utf8") || has(args, "stdin_hex"))
    run.input = payload(args, "stdin_utf8", "stdin_hex");
  auto seed = decimal(text(args, "seed", "1"));
  if (seed > UINT32_MAX)
    invalid("seed exceeds uint32");
  run.seed = uint32_t(seed);

  return run;
}

MemoryProject snapshot(const Json &project, const CancelCheck *cancel) {
  keys(project, {"roots", "files", "include", "resources", "module_paths"});
  const auto &files = project.at("files").array();
  if (files.size() > 4096)
    invalid("too many project files");
  MemoryProject::Files sources;
  for (auto &file : files) {
    poll(cancel, "project");
    keys(file, {"path", "utf8", "hex"});
    if (!sources.emplace(file.at("path").str(), payload(file, "utf8", "hex"))
             .second)
      invalid("duplicate input path");
  }
  return MemoryProject(std::move(sources));
}

CompileRequest configure(const MemoryProject &memory, const Json &project) {
  CompileRequest request{memory, {}};
  for (auto &root : project.at("roots").array()) {
    if (!memory.contains(root.str()))
      invalid("missing project root");
    request.inputs.push_back(root.str());
  }
  if (request.inputs.empty())
    invalid("no project roots");
  auto paths = [&](string_view key, vector<fs::path> &out) {
    if (has(project, key))
      for (auto &path : project.at(key).array()) {
        if (memory.identity(fs::path(path.str()) / "probe").empty())
          invalid("invalid project search path");
        out.emplace_back(path.str());
      }
  };
  paths("include", request.include);
  paths("module_paths", request.module_paths);
  request.resources = text(project, "resources");
  if (memory.identity(request.resources / "probe").empty())
    invalid("invalid resource directory");
  return request;
}

void render(Json &report, RunReport &outcome, const SourceMap &sites,
            const Dialect &dialect, const LifetimeTrace *log) {
  auto &diagnostics = outcome.warnings;
  report["translation"] =
      Json{{"status", outcome.rejection ? "rejected" : "accepted"}};
  if (outcome.rejection)
    diagnostics.push_back(outcome.rejection->json());
  if (outcome.execution) {
    auto &execution = *outcome.execution;
    Json result{{"steps", to_string(execution.steps)},
                {"status", execution.trap ? "trapped" : "returned"}};
    if (execution.trap) {
      diagnostics.push_back(execution.trap->json());
      const auto &code = execution.trap->code;
      if (code == "E.vm.limit")
        report["job"] = "limit";
      else if (code.starts_with("E.vm.ub."))
        result["behavior"] = "undefined";
      else if (code.starts_with("E.vm.erroneous."))
        result["behavior"] = "erroneous";
    } else
      result["return"] = value(execution);
    stream(result, "stdout", std::move(execution.output));
    stream(result, "stderr", std::move(execution.errors));
    report["execution"] = std::move(result);
    report["evidence"] = Json{{"kind", "observed"},
                              {"paths", 1},
                              {"exhaustive", false},
                              {"trace_truncated", log && log->truncated()}};
    if (log) {
      auto events = log->json(dialect);
      sites.annotate(events);
      report["lifetime"] = std::move(events);
    }
  }
  Json list(std::move(diagnostics));
  sites.annotate(list);
  report["diagnostics"] = std::move(list);
}

struct Job {
  const Engine &engine;
  const CancelCheck *cancel;
  Json id;
  size_t max_result = result_bytes;
  Json terminal(string_view status, const Error &error) const {
    Json result{{"schema", "cfcpp.result/1"},
                {"id", id},
                {"job", status},
                {"diagnostics", Array{error.json()}}};
    if (error.code == "E.cancelled")
      result["stage"] = error.what();
    return result;
  }

  Json manifest(const Json &input, Json resolved, const CompileRequest &request,
                const RunOptions &run, int events) const {
    // Keep the exact project and options inline. No reference depends on a
    // live engine, a filesystem cache, or a process-global artifact store.
    return Json{{"schema", "cfcpp.manifest/1"},
                {"revision", CFCPP_REVISION},
                {"profile", std::move(resolved)},
                {"provider", provider},
                {"request", input},
                {"resources", request.resources.generic_string()},
                {"epoch", "0"},
                {"clock", "fixed-utc"},
                {"entropy", "unavailable"},
                {"seed", to_string(run.seed)},
                {"entry", run.entry},
                {"limits", Json{{"vm_steps", int64_t(run.steps)},
                                {"vm_memory", int64_t(run.memory)},
                                {"vm_depth", run.depth},
                                {"trace_events", events},
                                {"output_bytes", int64_t(run.output_limit)},
                                {"result_bytes", int64_t(max_result)}}}};
  }

  Json process(const Json &input) {
    if (input.at("schema").str() != "cfcpp.request/1")
      invalid("unsupported request schema");
    if (has(input, "id")) {
      if (input.at("id").str().size() > 128)
        invalid("id exceeds 128 bytes");
      id = input.at("id");
    }
    Json report{{"schema", "cfcpp.result/1"},
                {"id", id},
                {"job", "completed"},
                {"diagnostics", Array{}}};
    poll(cancel, "request");
    const auto &op = input.at("operation").str();
    if (op == "capabilities") {
      keys(input, {"schema", "id", "operation"});
      report["capabilities"] = capabilities();
      return report;
    }
    Dialect dialect;
    auto resolved = resolve(section(input, "profile"), dialect);
    if (op == "profile.resolve") {
      keys(input, {"schema", "id", "operation", "profile"});
      report["profile"] = std::move(resolved);
      return report;
    }
    if (op != "check" && op != "run")
      invalid("unsupported operation");
    keys(input, {"schema", "id", "operation", "project", "profile", "limits",
                 "run", "observe", "overload_name"});
    if (op == "check" && has(input, "run"))
      invalid("run options require a run job");
    bool trace = false, selections = false, calls = false;
    if (has(input, "observe"))
      for (auto &item : input.at("observe").array()) {
        auto &kind = item.str();
        if (kind == "lifetime" && op == "run")
          trace = true;
        else if (kind == "overloads")
          calls = true;
        else if (kind == "specializations")
          selections = true;
        else if (kind != "diagnostics" && kind != "result")
          invalid("unsupported observation '" + kind + "'");
      }
    const auto &limits = section(input, "limits");
    keys(limits, {"vm_steps", "vm_depth", "vm_memory", "output_bytes",
                  "result_bytes", "trace_events"});
    max_result =
        limit(limits, "result_bytes", result_bytes, 1024, result_bytes);
    int events = limit(limits, "trace_events", 1000, 0, 10000);
    auto run = run_options(section(input, "run"), limits);
    auto &project = input.at("project");
    auto memory = snapshot(project, cancel);
    auto request = configure(memory, project);
    SourceMap sites;
    LifetimeTrace log(events);
    OverloadTrace overloads(events);
    if (has(input, "overload_name") && !calls)
      invalid("overload_name requires the overloads observation");
    overloads.name = text(input, "overload_name");
    SpecializationTrace specializations(events);
    request.dialect = dialect;
    request.sites = &sites;
    request.cancel = cancel;
    if (trace)
      request.lifetime = &log;
    if (calls)
      request.overloads = &overloads;
    if (selections)
      request.specializations = &specializations;
    report["manifest"] =
        manifest(input, std::move(resolved), request, run, events);
    RunReport outcome;
    if (op == "check") {
      auto checked = require_input(engine.check(request));
      outcome.warnings = std::move(checked.warnings);
      outcome.rejection = std::move(checked.rejection);
    } else
      outcome = require_input(engine.run(request, std::move(run)));
    render(report, outcome, sites, dialect, trace ? &log : nullptr);
    if (calls) {
      auto decisions = overloads.json(dialect);
      sites.annotate(decisions);
      report["overloads"] = std::move(decisions);
      if (outcome.execution && overloads.truncated())
        report["evidence"]["trace_truncated"] = true;
    }
    if (selections) {
      auto decisions = specializations.json(dialect);
      sites.annotate(decisions);
      report["specializations"] = std::move(decisions);
      if (outcome.execution && specializations.truncated())
        report["evidence"]["trace_truncated"] = true;
    }
    return report;
  }
};
} // namespace

Json capabilities() {
  Array profiles;
  for (auto name : {"20", "23", "26", "future"})
    profiles.push_back(profile(*Dialect::parse(name)));
  return {
      {"schema", "cfcpp.capabilities/1"},
      {"provider", provider},
#ifdef __EMSCRIPTEN__
      {"floating_environment", false},
#else
      {"floating_environment", true},
#endif
      {"revision", CFCPP_REVISION},
      {"request", "cfcpp.request/1"},
      {"result", "cfcpp.result/1"},
      {"operations", Array{"capabilities", "profile.resolve", "check", "run"}},
      {"profiles", std::move(profiles)},
      {"experiments", Dialect::available()},
      {"observations", Array{"diagnostics", "result", "lifetime",
                             "specializations", "overloads"}},
      {"request_bytes", int(request_bytes)},
      {"result_bytes", int(result_bytes)},
      {"resources", "project-only"}};
}
string submit(const Engine &engine, string_view bytes,
              const CancelCheck *cancel) {
  Job job{engine, cancel};
  Json result;
  try {
    if (bytes.size() > request_bytes)
      return job
          .terminal("limit", Error({}, "request too large", "E.request.limit"))
          .dump();
    result = job.process(Json::parse(bytes));
    poll(cancel, "result");
  } catch (const Cancelled &c) {
    result =
        job.terminal("cancelled", Error({}, string(c.stage), "E.cancelled"));
  } catch (const Error &e) {
    result = job.terminal(e.code == "E.cancelled"  ? "cancelled"
                          : e.code == "E.vm.limit" ? "limit"
                                                   : "failed",
                          e);
  } catch (const std::runtime_error &e) {
    result = job.terminal("failed", Error({}, e.what(), "E.request"));
  }
  auto encoded = result.dump();
  if (encoded.size() > job.max_result)
    return job
        .terminal("limit", Error({}, "result too large", "E.result.limit"))
        .dump();
  if (!valid_utf8(encoded))
    return job
        .terminal("failed", Error({}, "invalid UTF-8 in report", "E.result"))
        .dump();
  return encoded;
}

Result<string> replay(const Engine &engine, string_view bytes) {
  if (bytes.ends_with('\n'))
    bytes.remove_suffix(1);
  if (bytes.size() > result_bytes)
    return failure("saved result too large", "E.replay.limit");
  try {
    auto saved = Json::parse(bytes);
    const auto &manifest = saved.at("manifest");
    if (saved.at("schema").str() != "cfcpp.result/1" ||
        manifest.at("schema").str() != "cfcpp.manifest/1" ||
        manifest.at("provider").str() != provider ||
        manifest.at("revision").str() != CFCPP_REVISION)
      return failure("incompatible result, provider or engine revision",
                     "E.replay.version");
    const auto &request = manifest.at("request");
    const auto &op = request.at("operation").str();
    if (op != "check" && op != "run")
      return failure("expected a check or run manifest", "E.replay.input");
    // A short escape in the submitted JSON may expand to six bytes when
    // recorded. Replay the decoded request under the saved-result byte cap.
    Job job{engine, nullptr};
    auto actual = job.process(request).dump();
    if (actual.size() > job.max_result || actual != saved.dump())
      return failure("recomputed result differs from saved result",
                     "E.replay.mismatch");
    return actual;
  } catch (const std::runtime_error &e) {
    return failure(e.what(), "E.replay.input");
  }
}
} // namespace cf::wire
