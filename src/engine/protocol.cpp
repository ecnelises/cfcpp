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

Json profile(const Dialect &d, bool as_written = false) {
  Array proposals, resolutions;
  for (auto &paper : d.proposals)
    proposals.emplace_back(paper);
  for (auto &id : d.resolutions)
    resolutions.emplace_back(id);
  return {{"schema", "cfcpp.profile/1"},
          {"edition", d.name()},
          {"draft", d.draft()},
          {"defect_policy", "implementation"},
          {"conflict_rule", ir::ConflictRule::select(d, as_written).source},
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
  auto policy = text(input, "defect_policy", "implementation");
  auto p = profile(d, policy == "as-written");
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
  keys(project, {"roots", "files", "include", "system_include", "after_include",
                 "resources", "module_paths"});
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
  paths("system_include", request.system_include);
  paths("after_include", request.after_include);
  paths("module_paths", request.module_paths);
  request.resources = text(project, "resources");
  if (memory.identity(request.resources / "probe").empty())
    invalid("invalid resource directory");
  return request;
}

Decision object_choice(const Json &choice) {
  keys(choice, {"site", "occurrence", "step", "thread", "element_type",
                "elements", "assigned", "created", "operation"});
  Decision result;
  result.site = text(choice, "site");
  result.occurrence = limit(choice, "occurrence", 0, 1, 64);
  result.step = limit(choice, "step", 0, 1, 100000000);
  result.thread = limit(choice, "thread", 0, 1, 100000001);
  auto &set = result.creation;
  auto operation = text(choice, "operation", "union-array");
  if (operation == "union-array")
    set.kind = CreationSet::Kind::UnionArray;
  else if (operation == "allocation")
    set.kind = CreationSet::Kind::Allocation;
  else if (operation == "byte-copy")
    set.kind = CreationSet::Kind::ByteCopy;
  else
    invalid("invalid object creation operation");
  set.element_type = text(choice, "element_type");
  int min_elements = set.kind == CreationSet::Kind::UnionArray ? 2 : 1;
  int max_elements = set.kind == CreationSet::Kind::UnionArray
                         ? int(CreationSet::max_elements)
                         : 1;
  set.elements = limit(choice, "elements", 0, min_elements, max_elements);
  set.assigned = limit(choice, "assigned", -1, 0, int(set.elements) - 1);
  int previous = -1;
  for (auto &value : choice.at("created").array()) {
    int index = value.integer();
    if (index <= previous || index >= int(set.elements))
      invalid("invalid or unordered array element");
    previous = index;
    set.mask |= 1u << index;
  }
  return result;
}

AnalysisOptions analysis_options(const Json &options) {
  keys(options,
       {"mode", "model", "quantum", "max_paths", "max_choices", "choices"});
  AnalysisOptions analysis;
  auto model = text(options, "model", "scalar-call-order/1");
  if (model == "thread-schedules/1") {
    analysis.model = AnalysisOptions::Model::Threads;
    analysis.quantum = limit(options, "quantum", 256, 1, 4096);
  } else {
    if (model == "implicit-objects/1")
      analysis.model = AnalysisOptions::Model::Objects;
    else if (model != "scalar-call-order/1")
      invalid("invalid analysis model");
    if (has(options, "quantum"))
      invalid("quantum requires thread schedules");
  }
  auto mode = text(options, "mode");
  using Mode = AnalysisOptions::Mode;
  if (mode == "replay")
    analysis.mode = Mode::Replay;
  else if (mode == "explore")
    analysis.mode = Mode::Explore;
  else if (mode != "record")
    invalid("invalid analysis mode");
  if (has(options, "max_paths") && analysis.mode != Mode::Explore)
    invalid("max_paths requires exploration");
  analysis.max_paths = limit(options, "max_paths", 1, 1, 16);
  analysis.max_choices = limit(options, "max_choices", 64, 1, 64);
  if (has(options, "choices") != (analysis.mode == Mode::Replay))
    invalid("a replay requires a choices array and only replay accepts it");
  if (analysis.mode == Mode::Replay) {
    auto &choices = options.at("choices").array();
    if (choices.size() > analysis.max_choices)
      invalid("too many replay choices");
    for (auto &choice : choices) {
      if (analysis.objects()) {
        analysis.choices.push_back(object_choice(choice));
        continue;
      }
      if (analysis.threads()) {
        keys(choice,
             {"site", "occurrence", "from", "step", "runnable", "thread"});
        Decision decision;
        decision.site = text(choice, "site");
        decision.occurrence = limit(choice, "occurrence", 0, 1, 64);
        decision.from = limit(choice, "from", 0, 1, 100000001);
        decision.step = limit(choice, "step", 0, 1, 100000000);
        decision.thread = limit(choice, "thread", 0, 1, 100000001);
        const auto &ids = choice.at("runnable").array();
        if (ids.size() < 2 || ids.size() > ir::RaceDetector::max_threads)
          invalid("invalid runnable thread count");
        for (auto &id : ids)
          decision.runnable.push_back(unsigned(id.integer()));
        analysis.choices.push_back(std::move(decision));
        continue;
      }
      keys(choice, {"site", "occurrence", "order"});
      auto name = text(choice, "site");
      if (name.empty())
        invalid("empty argument order site");
      const auto &value = choice.at("order");
      vector<unsigned> order;
      if (auto label = std::get_if<string>(&value.data)) {
        if (*label == "left-first")
          order = {1, 2};
        else if (*label == "right-first")
          order = {2, 1};
        else
          invalid("invalid argument order");
      } else {
        const auto &positions = value.array();
        if (positions.size() < 3 ||
            positions.size() > AnalysisOptions::max_arguments)
          invalid("invalid argument permutation size");
        for (auto &position : positions)
          order.push_back(unsigned(position.integer()));
      }
      auto occurrence = unsigned(limit(choice, "occurrence", 0, 1, 64));
      analysis.choices.push_back(
          {std::move(name), occurrence, std::move(order)});
    }
  }
  return analysis;
}

Json execution_result(Execution &execution) {
  Json result{{"steps", to_string(execution.steps)},
              {"status", execution.trap ? "trapped" : "returned"}};
  if (execution.trap) {
    const auto &code = execution.trap->code;
    if (code.starts_with("E.vm.ub."))
      result["behavior"] = "undefined";
    else if (code.starts_with("E.vm.erroneous."))
      result["behavior"] = "erroneous";
  } else
    result["return"] = value(execution);
  stream(result, "stdout", std::move(execution.output));
  stream(result, "stderr", std::move(execution.errors));
  return result;
}

Json argument_order(const vector<unsigned> &order) {
  if (order.size() == 2)
    return order[0] == 1 ? "left-first" : "right-first";
  Array positions;
  for (auto i : order)
    positions.emplace_back(i);
  return positions;
}

Json thread_limits() {
  using Detector = ir::RaceDetector;
  return {{"tracked_threads", int(Detector::max_threads)},
          {"tracked_bytes", int(Detector::max_bytes)},
          {"history_entries", int(Detector::max_entries)},
          {"atomic_addresses", int(Detector::max_atomics)},
          {"comparisons", int(Detector::max_checks)}};
}

Json schedule_result(const AnalysisPath &path) {
  auto &report = path.races;
  Array locations;
  for (auto &loc : path.switches)
    locations.push_back(loc.json());
  Json result{{"switch_locations", std::move(locations)},
              {"threads_created", int(report.threads - 1)},
              {"threads_finished", int(report.finished)},
              {"memory_accesses", to_string(report.accesses)}};
  if (!report.limit.empty())
    result["limit"] = report.limit;
  if (report.race) {
    auto access = [](const ir::MemoryAccess &entry) {
      Json item{{"location", entry.location.json()},
                {"thread", int(entry.thread)},
                {"step", int(entry.step)},
                {"epoch", to_string(entry.epoch)},
                {"operation", ir::name(entry.operation)},
                {"atomic", ir::atomic(entry.operation)},
                {"write", entry.write},
                {"address", to_string(entry.address)},
                {"bytes", to_string(entry.bytes)}};
      if (!entry.service.empty())
        item["service"] = entry.service;
      if (entry.lifetime != ir::LifetimeEffect::None)
        item["lifetime"] =
            entry.lifetime == ir::LifetimeEffect::Begin ? "begin" : "end";
      return item;
    };
    auto &race = *report.race;
    result["race"] = Json{{"rule", "intro.races"},
                          {"overlap", to_string(race.overlap)},
                          {"visible_epoch", to_string(race.visible_epoch)},
                          {"first", access(race.first)},
                          {"second", access(race.second)}};
  }
  return result;
}

Json creation_result(const ir::CreationReport &observed) {
  Array locations;
  for (auto &loc : observed.locations)
    locations.push_back(loc.json());
  return {{"locations", std::move(locations)},
          {"oversize", to_string(observed.oversize)},
          {"unsupported", to_string(observed.unsupported)}};
}

Json interpretations(const AnalysisReport &report) {
  unsigned returned = 0, undefined = 0, erroneous = 0, other = 0;
  for (auto &path : report.paths) {
    if (!path.execution.trap)
      ++returned;
    else if (path.execution.trap->code.starts_with("E.vm.ub."))
      ++undefined;
    else if (path.execution.trap->code.starts_with("E.vm.erroneous."))
      ++erroneous;
    else
      ++other;
  }
  return {
      {"scope", "union-array-assignment"},
      {"rule", report.object_edition == 20 ? "intro.object" : "basic.memobj"},
      {"member_rule",
       report.object_edition == 20 ? "class.union" : "class.union.general"},
      {"max_elements", CreationSet::max_elements},
      {"selected_path", int(report.representative)},
      {"returned", returned},
      {"undefined", undefined},
      {"erroneous", erroneous},
      {"other", other}};
}

Json analysis_result(AnalysisReport &report) {
  using Mode = AnalysisOptions::Mode;
  Array sites, paths, limits, excluded;
  for (const auto &call : report.excluded)
    excluded.emplace_back(Json{{"callee", call.callee},
                               {"location", call.location.json()},
                               {"arguments", int(call.arguments)},
                               {"reason", call.reason},
                               {"executions", to_string(call.executions)}});
  for (const auto &site : report.sites) {
    Array arguments, alternatives;
    for (const auto &arg : site.arguments)
      arguments.push_back(arg.location.json());
    auto order = source_order(arguments.size());
    do {
      alternatives.push_back(argument_order(order));
    } while (std::next_permutation(order.begin(), order.end()));
    sites.emplace_back(Json{{"id", site.id},
                            {"callee", site.callee},
                            {"kind", "argument-order"},
                            {"rule", "expr.call"},
                            {"behavior", "unspecified"},
                            {"location", site.location.json()},
                            {"arguments", std::move(arguments)},
                            {"alternatives", std::move(alternatives)}});
  }
  if (!report.stop.empty())
    limits.emplace_back(report.stop);
  if (report.unrecorded)
    limits.emplace_back("choice-bound");
  if (report.object_edition) {
    if (std::ranges::any_of(report.paths,
                            [](auto &p) { return p.creations.oversize != 0; }))
      limits.emplace_back("element-bound");
    if (std::ranges::any_of(
            report.paths, [](auto &p) { return p.creations.unsupported != 0; }))
      limits.emplace_back("element-type");
  }
  bool incomplete = !limits.empty() || report.remaining;
  unsigned violations = 0;
  for (auto &path : report.paths) {
    Array choices, diagnostics;
    for (auto &choice : path.choices) {
      Json item{{"site", choice.site}, {"occurrence", choice.occurrence}};
      if (report.quantum) {
        Array ready;
        for (auto id : choice.runnable)
          ready.emplace_back(id);
        item["from"] = choice.from;
        item["step"] = choice.step;
        item["thread"] = choice.thread;
        item["runnable"] = std::move(ready);
      } else if (report.object_edition) {
        auto &set = choice.creation;
        Array created;
        for (unsigned i = 0; i < set.elements; ++i)
          if (set.mask & (1u << i))
            created.emplace_back(i);
        item["step"] = choice.step;
        item["thread"] = choice.thread;
        if (set.kind != CreationSet::Kind::UnionArray)
          item["operation"] = set.kind == CreationSet::Kind::Allocation
                                  ? "allocation"
                                  : "byte-copy";
        item["element_type"] = set.element_type;
        item["elements"] = set.elements;
        item["assigned"] = set.assigned;
        item["created"] = std::move(created);
      } else
        item["order"] = argument_order(choice.order);
      choices.push_back(std::move(item));
    }
    string_view assessment = "no-violation-observed";
    if (path.creations.oversize || path.creations.unsupported)
      assessment = "incomplete";
    if (!path.races.limit.empty()) {
      assessment = "incomplete";
      incomplete = true;
      if (std::ranges::none_of(limits, [&](const Json &limit) {
            return limit.str() == path.races.limit;
          }))
        limits.emplace_back(path.races.limit);
    }
    if (auto &trap = path.execution.trap; trap) {
      diagnostics.push_back(trap->json());
      if (trap->code.starts_with("E.vm.ub.") ||
          trap->code.starts_with("E.vm.erroneous.")) {
        if (report.object_edition && !path.choices.empty()) {
          // A different set may allow the program to finish normally.
          assessment = trap->code.starts_with("E.vm.ub.")
                           ? "rejected-candidate"
                           : "erroneous-candidate";
        } else {
          assessment = "witnessed-violation";
          ++violations;
        }
      } else if (trap->code == "E.vm.limit") {
        assessment = "resource-limit";
        incomplete = true;
      } else if (trap->code == "E.vm.unresolved" ||
                 trap->code == "E.vm.clock") {
        assessment = "model-unavailable";
        incomplete = true;
      } else {
        assessment = "other-trap";
        incomplete = true;
      }
    }
    paths.emplace_back(Json{{"choices", std::move(choices)},
                            {"unrecorded", to_string(path.unrecorded)},
                            {"excluded_calls", to_string(path.excluded_calls)},
                            {"assessment", assessment},
                            {"execution", execution_result(path.execution)},
                            {"diagnostics", std::move(diagnostics)}});
    if (report.quantum)
      paths.back()["scheduling"] = schedule_result(path);
    if (report.object_edition)
      paths.back()["creation"] = creation_result(path.creations);
  }
  Json result{
      {"format", "cfcpp.analysis/1"},
      {"model", report.quantum          ? "thread-schedules/1"
                : report.object_edition ? "implicit-objects/1"
                                        : "scalar-call-order/1"},
      {"mode", report.mode == Mode::Record   ? "record"
               : report.mode == Mode::Replay ? "replay"
                                             : "explore"},
      {"max_paths", report.max_paths},
      {"max_choices", report.max_choices},
      {"steps", to_string(report.steps)},
      {"limits_hit", std::move(limits)},
      {"remaining_branches", int(report.remaining)},
      {"unrecorded", to_string(report.unrecorded)},
      {"modeled_orders_exhausted", report.mode == Mode::Explore && !incomplete},
      {"witnessed_violations", violations},
      {"excluded_sites", std::move(excluded)},
      {"unlisted_executions", to_string(report.unlisted)},
      {"sites", std::move(sites)},
      {"paths", std::move(paths)}};
  if (report.object_edition)
    result["interpretations"] = interpretations(report);
  if (report.quantum) {
    result["quantum"] = report.quantum;
    result["atomic_model"] = "cfir-memory-orders/1";
    result["conflict_rule"] = report.conflicts.source;
    result["lifetime_conflicts"] = report.conflicts.lifetimes;
    result["race_limits"] = thread_limits();
  }
  return result;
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
    if (execution.trap) {
      diagnostics.push_back(execution.trap->json());
      if (execution.trap->code == "E.vm.limit")
        report["job"] = "limit";
    }
    report["execution"] = execution_result(execution);
    report["evidence"] = Json{{"kind", "observed"},
                              {"paths", 1},
                              {"exhaustive", false},
                              {"trace_truncated", log && log->truncated()}};
    if (outcome.analysis) {
      auto analysis = analysis_result(*outcome.analysis);
      sites.annotate(analysis);
      report["analysis"] = std::move(analysis);
      report["evidence"]["paths"] = int(outcome.analysis->paths.size());
    }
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
                 "run", "observe", "overload_name", "analysis"});
    if (op == "check" && has(input, "run"))
      invalid("run options require a run job");
    std::optional<AnalysisOptions> analysis;
    if (has(input, "analysis")) {
      if (op != "run")
        invalid("analysis requires a run job");
      analysis = analysis_options(input.at("analysis"));
      analysis->draft_conflicts = has(resolved, "requested_defect_policy");
    }
    bool trace = false, selections = false, calls = false, semantic = false;
    if (has(input, "observe"))
      for (auto &item : input.at("observe").array()) {
        auto &kind = item.str();
        if (kind == "lifetime" && op == "run")
          trace = true;
        else if (kind == "overloads")
          calls = true;
        else if (kind == "specializations")
          selections = true;
        else if (kind == "semantics")
          semantic = true;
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
    SemanticTrace semantics(events);
    request.dialect = dialect;
    request.sites = &sites;
    request.cancel = cancel;
    if (trace)
      request.lifetime = &log;
    if (calls)
      request.overloads = &overloads;
    if (selections)
      request.specializations = &specializations;
    if (semantic)
      request.semantics = &semantics;
    report["manifest"] =
        manifest(input, std::move(resolved), request, run, events);
    RunReport outcome;
    if (op == "check") {
      auto checked = require_input(engine.check(request));
      outcome.warnings = std::move(checked.warnings);
      outcome.rejection = std::move(checked.rejection);
    } else
      outcome = require_input(
          engine.run(request, std::move(run), analysis ? &*analysis : nullptr));
    render(report, outcome, sites, dialect, trace ? &log : nullptr);
    auto observe = [&](string name, auto &log) {
      auto decisions = log.json(dialect);
      sites.annotate(decisions);
      report[std::move(name)] = std::move(decisions);
      if (outcome.execution && log.truncated())
        report["evidence"]["trace_truncated"] = true;
    };
    if (calls)
      observe("overloads", overloads);
    if (selections)
      observe("specializations", specializations);
    if (semantic)
      observe("semantics", semantics);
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
                             "specializations", "overloads", "semantics"}},
      {"analysis",
       Json{{"model", "scalar-call-order/1"},
            {"models", Array{"scalar-call-order/1", "thread-schedules/1",
                             "implicit-objects/1"}},
            {"max_elements", CreationSet::max_elements},
            {"race_limits", thread_limits()},
            {"max_quantum", 4096},
            {"modes", Array{"record", "replay", "explore"}},
            {"max_arguments", AnalysisOptions::max_arguments},
            {"max_excluded_sites", int(ir::ChoiceTrace::max_exclusions)},
            {"max_paths", 16},
            {"max_choices", 64}}},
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
