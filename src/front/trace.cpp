#include "front/diagnostic.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include <algorithm>

namespace cf::front {
namespace {
struct Trace {
  ir::Module &module;
  std::unordered_map<string, string> strings;

  string text(const string &s) {
    auto &name = strings[s];
    if (name.empty()) {
      name = ".Lcf.trace.text." + to_string(strings.size());
      module.data.push_back({name, s + '\0', 1, true, true});
    }
    return name;
  }

  // The descriptor has static storage so an entry can outlive the
  // activation, including a thread that has already exited.
  string site(const Function &f, const Loc &where) {
    const auto &loc = where ? where : f.loc;
    string name = ".Lcf.trace.site." + to_string(module.data.size());
    ir::Data data{name, string(24, 0), 8, true, true};
    data.fixups = {{0, text(f.name)}, {8, text(loc.file)}};
    for (int i = 0; i < 4; ++i) {
      data.bytes[16 + i] = char(uint32_t(loc.line) >> (8 * i));
      data.bytes[20 + i] = char(uint32_t(loc.column) >> (8 * i));
    }
    module.data.push_back(std::move(data));
    return name;
  }

  void record(ir::Function &out, const Function &f) {
    auto call = [](const ir::Inst &x) {
      return x.op == ir::Call || x.op == ir::Indirect;
    };
    if (!std::ranges::any_of(out.code, call))
      return;
    ir::Builder b{out, out.max_id()};
    auto original = std::move(out.code);
    out.code.clear();
    b.loc = f.loc;
    auto top = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_trace_top");
    auto parent = b.emit(ir::Load, ir::Ptr, {top});
    auto frame = b.alloc(16, 8);
    auto link = b.emit(ir::Add, ir::Ptr, {frame, b.literal(8, ir::I64)});
    for (auto &x : original) {
      b.loc = x.loc;
      bool publish = call(x);
      bool restore = publish || x.op == ir::SaveContext;
      if (publish) {
        // A longjmp can leave the modified automatic frame indeterminate.
        // Rewrite both fields before publishing it again.
        auto p = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, site(f, x.loc));
        b.emit(ir::Store, ir::Void, {frame, p});
        b.emit(ir::Store, ir::Void, {link, parent});
        b.emit(ir::Store, ir::Void, {top, frame});
      }
      out.code.push_back(std::move(x));
      // Calls return through here even on exception propagation. A
      // nonlocal jump resumes immediately after save_context instead.
      if (restore)
        b.emit(ir::Store, ir::Void, {top, parent});
    }
  }
};
} // namespace

void attach_stacktrace(const Context &ctx, ir::Module &module) {
  std::unordered_map<string, const Function *> source;
  for (auto &f : ctx.functions) {
    if (!f.body || f.immediate || f.imported || !f.loc ||
        f.instantiation == Instantiation::Declaration ||
        f.loc.file == "<implicit>" || is_library_location(f.loc, ctx.opt))
      continue;
    // Instrument the active coroutine step, so resumption sees the
    // calling thread and no frame survives a suspension.
    source[f.symbol + (f.coroutine ? ".coro.step" : "")] = &f;
    if (auto complete = msvc_vbase_destructor(ctx, f))
      source[*complete] = &f;
    else if ((f.ctor || f.dtor) && !f.owner->virtual_bases.empty())
      source[f.symbol + ".base"] = &f;
  }
  Trace trace{module};
  for (auto &out : module.functions)
    if (auto it = source.find(out.name); it != source.end())
      trace.record(out, *it->second);
}
} // namespace cf::front
