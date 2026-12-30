#include "tools/dependencies.hpp"
#include "tools/link.hpp"
#include <algorithm>
#include <iostream>
#include <set>

namespace cf {
namespace {
Result<void> bad(const string &message) {
  return failure(message, "E.driver.dependencies");
}

// Make consumes an extra backslash for each one immediately before a
// quoted blank. '$' is escaped by doubling it, including in prerequisites.
string make_quoted(string_view value) {
  string out;
  size_t slashes = 0;
  for (char c : value) {
    if (c == ' ' || c == '\t')
      out.append(slashes + 1, '\\');
    else if (c == '#')
      out += '\\';
    else if (c == '$')
      out += '$';
    out += c;
    slashes = c == '\\' ? slashes + 1 : 0;
  }
  return out;
}

string default_target(const Options &opt) {
  if (!opt.dep_only && !opt.output.empty() && opt.action != Action::Preprocess)
    return fs::path(opt.output).generic_string();
  auto source = fs::path(opt.inputs.front()).filename();
  return source
      .replace_extension(opt.target.os == Target::Windows ? ".obj" : ".o")
      .generic_string();
}

string dep_path(const Options &opt) {
  if (!opt.dep_file.empty())
    return opt.dep_file;
  if (opt.dep_only)
    return opt.output.empty() ? "-" : opt.output;
  return fs::path(default_target(opt)).replace_extension(".d").string();
}
} // namespace

Result<void> check_dependencies(Options &opt) {
  if (opt.action == Action::Scan && !opt.output.empty() && opt.output != "-") {
    auto same = [&](const string &p) {
      return same_path(opt.project, opt.output, p);
    };
    if (same(opt.scan_object) || std::ranges::any_of(opt.inputs, same) ||
        std::ranges::any_of(opt.response_files, same))
      return bad("conflicting scan output '" + opt.output + "'");
  }
  if (!opt.dep_generate &&
      (!opt.dep_file.empty() || !opt.dep_targets.empty() || opt.dep_phony))
    return bad("use -M, -MM, -MD or -MMD with dependency options");
  if (!opt.dep_generate && !opt.show_includes)
    return {};
  using enum Action;
  if (opt.dep_only) {
    if (!opt.output.empty() && !opt.dep_file.empty())
      return bad("choose -o or -MF for dependency-only output");
  }
  if (opt.action != Object && opt.action != Assembly && opt.action != Link &&
      opt.action != Check && opt.action != EmitBMI &&
      opt.action != Preprocess && opt.action != Scan)
    return bad("dependency reporting requires a source compilation");
  if (opt.show_includes &&
      (opt.json || opt.action == Scan || opt.action == Preprocess ||
       opt.action == EmitBMI || opt.output == "-"))
    return bad("/showIncludes requires a separate output stream");
  if (!opt.dep_generate)
    return {};
  if (opt.inputs.empty())
    return bad("expected a source for dependency generation");
  if (opt.inputs.size() != 1 &&
      ((opt.action != Object && opt.action != Assembly) ||
       !opt.dep_file.empty() || !opt.dep_targets.empty()))
    return bad("use one input per explicit dependency output");
  if (!opt.dep_only &&
      ((opt.action == Preprocess && opt.dep_file.empty()) ||
       (opt.dep_file == "-" &&
        (opt.action == Preprocess || opt.output == "-" ||
         (opt.action == Scan && opt.output.empty()) || opt.action == EmitBMI ||
         opt.json || opt.show_includes))))
    return bad("use a separate -MF file for dependency output");
  for (auto &src : opt.inputs) {
    if (src == "-" || src.ends_with(".obj") || src.ends_with(".o") ||
        src.ends_with(".a") || src.ends_with(".lib") ||
        src.ends_with(".cfir") || src.ends_with(".cfvm") ||
        src.ends_with(".cfodr"))
      return bad("dependency generation requires a source file");
    auto unit = opt;
    unit.inputs = {src};
    auto path = dep_path(unit);
    auto same = [&](const string &p) {
      return same_path(opt.project, path, p);
    };
    bool native =
        opt.action == Object || opt.action == Assembly || opt.action == Link;
    if ((!opt.dep_only &&
         same(native ? native_output(unit, unit.target) : opt.output)) ||
        same(opt.scan_object) || same(opt.module_output) || same(opt.implib) ||
        same(opt.odr_output) || same(opt.windows_manifest) ||
        std::ranges::any_of(opt.inputs, same) ||
        std::ranges::any_of(opt.response_files, same))
      return bad("conflicting dependency output '" + path + "'");
  }
  return {};
}

void DependencyOutput::observe(CompileRequest &request) {
  if (opt.dep_generate || opt.show_includes)
    request.dependencies = &inputs;
}

Result<void> DependencyOutput::emit() const {
  if (opt.show_includes)
    for (const auto &file : inputs)
      if (file.depth)
        std::cout << "Note: including file:" << string(file.depth, ' ')
                  << fs::absolute(file.path).string() << '\n';
  if (!opt.dep_generate)
    return {};
  string path = dep_path(opt);
  string rule;
  if (opt.dep_targets.empty())
    rule = make_quoted(default_target(opt));
  for (const auto &[name, escape] : opt.dep_targets) {
    if (!rule.empty())
      rule += ' ';
    rule += escape ? make_quoted(name) : name;
  }
  string source = fs::path(opt.inputs.front()).generic_string();
  if (rule.find_first_of("\r\n") != string::npos ||
      source.find_first_of("\r\n") != string::npos)
    return bad("newline in dependency rule");
  rule += ": " + make_quoted(source);
  string phony;
  std::set<string> seen{source};
  bool exists = path != "-" && opt.project.contains(path);
  for (const auto &file : inputs) {
    if (exists && same_path(opt.project, path, file.path.string()))
      return bad("dependency output aliases an input '" + path + "'");
    if (file.system && opt.dep_users)
      continue;
    string name = file.path.generic_string();
    if (!seen.insert(name).second)
      continue;
    if (name.find_first_of("\r\n") != string::npos)
      return bad("newline in dependency path");
    string escaped = make_quoted(name);
    rule += " \\\n  " + escaped;
    if (opt.dep_phony)
      phony += "\n" + escaped + ":\n";
  }
  return write_file(path, rule + "\n" + phony);
}
} // namespace cf
