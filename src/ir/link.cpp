#include "ir/link.hpp"
#include <algorithm>
#include <unordered_set>

namespace cf::ir {
namespace {
using Names = std::unordered_set<string>;
[[noreturn]] void conflict(const string &name) {
  fail({}, "multiple definitions of '" + name + "'", "E.link.odr");
}
// A translation unit owns its private names, including address constants
// stored inside other data definitions. Keep external spellings untouched.
void privatize(Module &m, Names &used, size_t unit) {
  std::unordered_map<string, string> mapping;
  auto local = [&](auto &def) {
    if (!def.local)
      return;
    auto name = ".Lcf." + to_string(unit) + "." + def.name;
    while (!used.insert(name).second)
      name += "_";
    mapping[def.name] = name;
    def.name = std::move(name);
  };
  for (auto &f : m.functions)
    local(f);
  for (auto &d : m.data)
    local(d);
  auto rewrite = [&](string &symbol) {
    if (auto it = mapping.find(symbol); it != mapping.end())
      symbol = it->second;
  };
  for (auto &f : m.functions)
    for (auto &op : f.code)
      if (op.op == Call || op.op == AdjustThis || op.op == Addr ||
          op.op == ThreadAddr)
        rewrite(op.symbol);
  for (auto &d : m.data)
    for (auto &ref : d.fixups)
      rewrite(ref.symbol);
}
} // namespace
Module merge(vector<Module> modules) {
  if (modules.empty())
    fail("no input modules");
  if (modules.size() == 1)
    return std::move(modules.front());
  Module out;
  out.target = modules.front().target;
  out.dialect = modules.front().dialect;
  Names used;
  std::unordered_map<string, size_t> objects;
  for (auto &m : modules) {
    m.verify();
    if (m.target != out.target)
      fail("cannot link different targets");
    if (m.dialect != out.dialect)
      fail({}, "cannot merge IR from different language modes", "E.ir.dialect");
    used.insert(m.dll_imports.begin(), m.dll_imports.end());
    out.dll_imports.insert(m.dll_imports.begin(), m.dll_imports.end());
    out.dll_exports.insert(m.dll_exports.begin(), m.dll_exports.end());
    for (auto &d : m.data) {
      used.insert(d.name);
      for (auto &fix : d.fixups)
        used.insert(fix.symbol);
    }
    for (auto &f : m.functions) {
      used.insert(f.name);
      for (auto &x : f.code)
        if (!x.symbol.empty())
          used.insert(x.symbol);
    }
  }
  Names ambiguous_layouts;
  std::unordered_map<string, size_t> funcs;
  for (size_t unit = 0; unit < modules.size(); ++unit) {
    auto &m = modules[unit];
    privatize(m, used, unit);
    for (auto &[name, ids] : m.occupants) {
      auto [pos, fresh] = out.occupants.try_emplace(name, std::move(ids));
      // Unrelated translation-unit-local classes may share a spelling.
      // Preserve all possibilities before ruling out a matching type.
      if (!fresh && pos->second != ids)
        for (auto &id : ids)
          if (std::ranges::find(pos->second, id) == pos->second.end())
            pos->second.push_back(std::move(id));
    }
    // Translation-unit-local types can share a spelling. Drop conflicting
    // member evidence instead of choosing a layout by input order.
    for (auto &[name, layout] : m.members) {
      if (ambiguous_layouts.contains(name))
        continue;
      auto [pos, fresh] = out.members.try_emplace(name, std::move(layout));
      if (!fresh && pos->second != layout) {
        ambiguous_layouts.insert(name);
        out.members.erase(pos);
      }
    }
    for (auto &[name, layout] : m.unions) {
      auto [pos, fresh] = out.unions.try_emplace(name, std::move(layout));
      if (!fresh && pos->second != layout)
        conflict(name);
    }
    for (auto &d : m.data) {
      if (funcs.contains(d.name))
        conflict(d.name);
      auto [it, fresh] = objects.emplace(d.name, out.data.size());
      if (fresh) {
        out.data.push_back(std::move(d));
        continue;
      }
      auto &other = out.data[it->second];
      if ((!d.weak && !other.weak) || d.align != other.align ||
          d.thread_storage != other.thread_storage ||
          d.bytes.size() != other.bytes.size())
        conflict(d.name);
      if (!d.weak)
        other = std::move(d);
    }
    for (auto &f : m.functions) {
      if (objects.contains(f.name))
        conflict(f.name);
      auto [it, fresh] = funcs.emplace(f.name, out.functions.size());
      if (fresh) {
        out.functions.push_back(std::move(f));
        continue;
      }
      auto &other = out.functions[it->second];
      if ((!f.weak && !other.weak) || f.result != other.result ||
          f.params != other.params || f.variadic != other.variadic ||
          f.vector_call != other.vector_call || f.startup != other.startup)
        conflict(f.name);
      if (!f.weak || (other.library_fallback && !f.library_fallback))
        other = std::move(f);
    }
  }
  out.verify();
  return out;
}

std::unordered_set<string> select_definitions(Module &m, DefinitionScope scope,
                                              const vector<string> &roots) {
  Names used;
  vector<string> pending;
  std::unordered_map<string, const Function *> functions;
  std::unordered_map<string, const Data *> data;
  auto mark = [&](const string &name) {
    if (!name.empty() && used.insert(name).second)
      pending.push_back(name);
  };
  for (auto &f : m.functions) {
    functions[f.name] = &f;
    // Callbacks referenced by platform startup sections or the VM need
    // not have a call site or a relocation in the input program.
    if (f.startup || f.name == "__cf_tls_fini" ||
        f.name == "__cf_tls_callback" || f.name == "__cf_tls_sdk_callback" ||
        (scope == DefinitionScope::Unit && !f.local && !f.weak))
      mark(f.name);
  }
  for (auto &d : m.data) {
    data[d.name] = &d;
    if (scope == DefinitionScope::Unit && !d.local && !d.weak)
      mark(d.name);
  }
  for (auto &name : m.dll_exports)
    mark(name);
  for (auto &name : roots) {
    if (scope == DefinitionScope::Program && !functions.contains(name) &&
        !data.contains(name))
      fail({}, "missing IR root '" + name + "'", "E.link.root");
    mark(name);
  }
  // A data relocation can retain both a callable and more data (virtual
  // tables, exception metadata, initializer lists or pointer cycles).
  while (!pending.empty()) {
    auto name = std::move(pending.back());
    pending.pop_back();
    if (auto it = functions.find(name); it != functions.end())
      for (auto &op : it->second->code)
        mark(op.symbol);
    if (auto it = data.find(name); it != data.end()) {
      if (scope == DefinitionScope::Program && it->second->thread_storage &&
          !it->second->local) {
        auto hook = thread_init_symbol(name);
        if (functions.contains(hook))
          mark(hook);
      }
      for (auto &fix : it->second->fixups)
        mark(fix.symbol);
    }
  }
  auto unused = [&](const auto &def) { return !used.contains(def.name); };
  std::erase_if(m.functions, unused);
  std::erase_if(m.data, unused);
  if (scope == DefinitionScope::Program)
    std::erase_if(m.dll_imports,
                  [&](const string &name) { return !used.contains(name); });
  return used;
}

// Without an operating-system CRT or a dynamic loader, initialize around
// the program's main. Hosted objects retain platform startup sections.
void wrap_main(Module &m) {
  vector<string> before, after;
  bool thread_exit = false;
  Function *main = nullptr;
  for (auto &f : m.functions) {
    if (f.name == "__cf_tls_fini")
      thread_exit = true;
    if (f.name == "main")
      main = &f;
    if (f.startup == 1 || f.startup == Function::thread_startup)
      before.push_back(f.name);
    if (f.startup == -1)
      after.push_back(f.name);
  }
  if (!main || (!thread_exit && before.empty() && after.empty()))
    return;
  for (auto &f : m.functions)
    f.startup = 0;
  main->name = ".Lcf.main";
  main->local = true;
  Function entry;
  entry.name = "main";
  entry.result = main->result;
  entry.params = main->params;
  Builder b{entry};
  vector<int> args;
  for (size_t i = 0; i < entry.params.size(); ++i)
    args.push_back(b.emit(Arg, entry.params[i], {}, i));
  for (auto &name : before)
    b.emit(Call, Void, {}, 0, 0, name);
  int status = b.emit(Call, main->result, args, 0, 0, main->name);
  if (thread_exit)
    b.emit(Call, Void, {b.literal(0, Ptr)}, 0, 0, "__cf_tls_fini");
  for (auto it = after.rbegin(); it != after.rend(); ++it)
    b.emit(Call, Void, {}, 0, 0, *it);
  b.emit(Ret, Void, status ? vector<int>{status} : vector<int>{});
  m.functions.push_back(std::move(entry));
  m.verify();
}
} // namespace cf::ir
