#include "ir/atomic.hpp"
#include <algorithm>
#include <bit>
#include <climits>
#include <set>
#include <unordered_set>

namespace cf::ir {
Graph::Graph(const Function &fn) {
  if (fn.code.empty())
    return;
  int count = int(fn.code.size());
  for (int i = 0; i < count; ++i) {
    if (i == 0 || fn.code[i].op == Label || terminal(fn.code[i - 1].op))
      blocks.push_back({i});
    which.push_back(int(blocks.size()) - 1);
    blocks.back().end = i + 1;
  }
  auto labels = fn.labels();
  int n = int(blocks.size());
  for (int i = 0; i < n; ++i) {
    auto &last = fn.code[blocks[i].end - 1];
    auto edge = [&](int to) {
      blocks[i].succ.push_back(to);
      blocks[to].pred.push_back(i);
    };
    if (last.op == Jump || last.op == Branch)
      edge(which[labels.at(last.label())]);
    if (last.op == Branch && last.label() != last.extra)
      edge(which[labels.at(last.extra)]);
    if (!terminal(last.op) && i + 1 < n)
      edge(i + 1);
  }
  // Iterative DFS keeps the compiler stack independent of the input's CFG
  // depth.
  vector<int> order, rank(n, -1);
  vector<std::pair<int, size_t>> stack = {{0, 0}};
  blocks[0].live = true;
  while (!stack.empty()) {
    auto &[b, index] = stack.back();
    if (index == blocks[b].succ.size()) {
      order.push_back(b);
      stack.pop_back();
    } else {
      int to = blocks[b].succ[index++];
      if (!blocks[to].live) {
        blocks[to].live = true;
        stack.emplace_back(to, 0);
      }
    }
  }
  std::reverse(order.begin(), order.end());
  for (size_t i = 0; i < order.size(); ++i)
    rank[order[i]] = int(i);
  blocks[0].idom = 0;
  bool changed = true;
  while (changed) {
    changed = false;
    for (int b : order)
      if (b != 0) {
        int dom = -1;
        for (int p : blocks[b].pred)
          if (blocks[p].idom != -1) {
            if (dom == -1)
              dom = p;
            while (p != dom) {
              if (rank[p] > rank[dom])
                p = blocks[p].idom;
              else
                dom = blocks[dom].idom;
            }
          }
        if (blocks[b].idom != dom) {
          blocks[b].idom = dom;
          changed = true;
        }
      }
  }
}
bool Graph::dominates(int a, int b) const {
  while (b > 0 && a != b)
    b = blocks[b].idom;
  return a == b;
}

namespace {
[[noreturn]] void reject(string msg, Loc loc = {}) {
  fail(loc, std::move(msg), "E.ir.verify");
}
bool valid_exception_site(const Function &f, const Inst &x) {
  if (x.exception_site > f.exception_sites.size())
    return false;
  auto &site = f.exception_sites[x.exception_site - 1];
  using enum ExceptionAction;
  switch (site.action) {
  case Raise:
  case Handle:
    return x.op == Store && !site.type.empty();
  case Rethrow:
  case RethrowPointer:
    return x.op == Store || x.op == AtomicCompare;
  case Defer:
  case Dispatch:
  case Propagate:
    return x.op == Store;
  case Terminate:
    return x.op == Store || x.op == Load;
  case Release:
  case Leave:
  case DeferredCleanup:
  case Unwind:
    return x.op == Call && x.args.size() == 1;
  }
  return false;
}
void symbol(const string &s) {
  if (s.empty() || s.size() > 65535 ||
      s.find_first_of("\r\n\t ") != string::npos || s.contains('\0'))
    reject("invalid symbol name");
}
bool valid_hvas(const VectorCall &cc, Type result, size_t count, auto arg) {
  if (!cc.extended() && (cc.aggregates().size() != 1 || !cc.register_result() ||
                         cc.aggregates().front().count != 1 ||
                         !cc.aggregates().front().vector_bytes))
    return false;
  int previous = -1;
  for (auto &h : cc.aggregates()) {
    if (h.parameter <= previous || size_t(h.parameter) >= count ||
        arg(h.parameter) != Ptr || h.count < 1 || h.count > 4 ||
        (h.result && (h.parameter != 0 || result != Ptr)))
      return false;
    if (h.vector_bytes) {
      if (h.element != Void ||
          (h.vector_bytes != 16 && h.vector_bytes != 32 &&
           h.vector_bytes != 64) ||
          (h.positional && (h.result || h.count != 1)))
        return false;
    } else if (!floating(h.element) || h.positional)
      return false;
    previous = h.parameter;
  }
  return true;
}
} // namespace
void Module::verify() const {
  for (const auto &[type, ids] : occupants)
    if (target.arch != Target::VM || type.empty() || ids.empty() ||
        std::ranges::any_of(ids, [](auto &id) { return id.empty(); }))
      reject("invalid object type metadata");
  for (auto &[type, layout] : members) {
    if (!occupants.contains(type) || layout.size <= 0 || layout.fields.empty())
      reject("invalid object member layout");
    int next = 0;
    for (auto &field : layout.fields) {
      if (field.offset < next || field.size <= 0 ||
          field.offset > layout.size - field.size || field.stride <= 0 ||
          field.size % field.stride || (field.storage && field.stride != 1) ||
          !occupants.contains(field.type) || field.type == type)
        reject("invalid object member range");
      next = field.offset + field.size;
    }
  }
  for (auto &[type, layout] : unions) {
    if (target.arch != Target::VM || type.empty() || layout.size <= 0 ||
        layout.fields.empty())
      reject("invalid union layout");
    for (auto &field : layout.fields) {
      if (field.size <= 0 || field.size > layout.size || field.name.empty() ||
          (!field.common.empty() &&
           field.common.size() != layout.fields.size()))
        reject("invalid union field layout");
      if ((!field.type.empty() && !occupants.contains(field.type)) ||
          (!field.element_type.empty() && !field.element_size))
        reject("invalid union member type");
      if (!field.scalar_element.empty() &&
          (!field.implicit || !field.element_size ||
           field.element_type.empty()))
        reject("invalid union scalar element");
      if (field.element_size < 0 ||
          (field.element_size && field.size % field.element_size))
        reject("invalid union array stride");
      if (!field.common_tail.empty() &&
          field.common_tail.size() != field.common.size())
        reject("invalid common initial sequence tail");
      for (size_t i = 0; i < field.common.size(); ++i) {
        int bits = field.common_tail.empty() ? 0 : field.common_tail[i];
        auto limit = std::min(field.size, layout.fields[i].size);
        if (field.common[i] < 0 || field.common[i] > limit || bits < 0 ||
            bits > 7 || (bits && field.common[i] == limit))
          reject("invalid common initial sequence");
      }
    }
  }
  auto check_state = [&](const UnionState &state) {
    if (target.arch != Target::VM || state.offset < 0 || state.type.empty() ||
        state.extent <= 0 || state.index < 0)
      reject("invalid union state");
    if (auto it = unions.find(state.type);
        it == unions.end() || it->second.size != state.extent ||
        size_t(state.index) >= it->second.fields.size())
      reject("union state does not match layout");
  };
  // Resolve the address space of external references even when the
  // defining translation unit is unavailable. A static relocation
  // cannot name an object whose address depends on the running thread.
  std::unordered_set<string> tls;
  for (auto &d : data)
    if (d.thread_storage)
      tls.insert(d.name);
  for (auto &f : functions)
    for (auto &x : f.code)
      if (x.op == ThreadAddr)
        tls.insert(x.symbol);
  std::unordered_set<string> defs;
  std::unordered_map<string, const Function *> decls;
  if ((!dll_imports.empty() || !dll_exports.empty()) && !target.windows_x64())
    reject("DLL linkage requires a Windows x64 target");
  for (auto &name : dll_imports) {
    symbol(name);
    if (tls.contains(name))
      reject("DLL import cannot use thread storage");
  }
  auto define = [&](const string &s, bool local) {
    symbol(s);
    if (dll_imports.contains(s))
      reject("definition of DLL import '" + s + "'");
    if ((local || tls.contains(s)) && dll_exports.contains(s))
      reject("DLL export requires external, non-thread-local storage");
    if (!defs.insert(s).second)
      reject("duplicate definition of '" + s + "'");
  };
  for (auto &d : data) {
    define(d.name, d.local);
    if (d.thread_storage != tls.contains(d.name))
      reject("inconsistent thread storage for '" + d.name + "'");
    if (d.thread_storage && d.bytes.empty())
      reject("empty thread storage template");
    if (!d.inactive.empty() &&
        (target.arch != Target::VM || d.inactive.size() != d.bytes.size() ||
         !std::ranges::all_of(d.inactive,
                              [](char byte) { return uint8_t(byte) <= 2; })))
      reject("invalid subobject lifetime map");
    if (!d.mutable_bits.empty() &&
        (!d.readonly || d.mutable_bits.size() != d.bytes.size() ||
         target.arch != Target::VM))
      reject("invalid mutable bit mask");
    if (d.local && d.weak)
      reject("a local data definition cannot be weak");
    if (d.align < 1 || d.align > 4096 ||
        !std::has_single_bit(unsigned(d.align)))
      reject("invalid data alignment");
    std::set<std::pair<int, string_view>> members;
    for (auto &state : d.active) {
      check_state(state);
      if (size_t(state.offset) + state.extent > d.bytes.size() ||
          state.subobject || !members.emplace(state.offset, state.type).second)
        reject("invalid static union activity");
    }
    std::set<std::pair<int, int>> offsets;
    for (auto &r : d.fixups) {
      if (r.rva &&
          (target.os != Target::Windows || r.addend < INT_MIN ||
           r.addend > INT_MAX || r.lo || r.hi != -1 || !r.path.empty() ||
           r.packing || r.base_stride || !r.erased_type.empty()))
        reject("invalid image-relative relocation in '" + d.name + "'");
      // A compressed empty base has an address and a stride but no
      // readable storage, so its physical range can be empty.
      if (r.base_stride &&
          (r.lo < 0 || r.hi < r.lo || r.hi - r.lo >= r.base_stride ||
           r.addend < r.lo ||
           (r.addend != r.lo && r.addend - r.lo != r.base_stride)))
        reject("invalid base stride in '" + d.name + "'");
      for (auto &member : r.path) {
        check_state(member);
        auto start = r.base_stride ? r.lo : r.addend;
        auto end = r.base_stride ? r.hi : r.addend;
        if (start < member.offset ||
            end > int64_t(member.offset) + member.extent)
          reject("relocation outside its union path");
      }
      symbol(r.symbol);
      if (r.packing &&
          (target.arch != Target::VM || r.packing < 1 || r.packing > 16 ||
           !std::has_single_bit(unsigned(r.packing))))
        reject("invalid relocation packing in '" + d.name + "'");
      if (r.import_thunk) {
        if (!dll_imports.contains(r.symbol) || r.rva || r.addend || r.lo ||
            r.hi != -1 || !r.path.empty() || r.packing || r.base_stride ||
            !r.erased_type.empty())
          reject("invalid DLL function thunk in '" + d.name + "'");
      } else if (dll_imports.contains(r.symbol))
        reject("static relocation to DLL import '" + r.symbol + "'");
      if (tls.contains(r.symbol))
        reject("relocation to thread storage '" + r.symbol + "'");
      if (r.lo < 0 || r.hi < -1 || (r.hi < 0 && r.lo != 0) ||
          (r.hi >= 0 && !r.base_stride && (r.lo > r.addend || r.addend > r.hi)))
        reject("invalid relocation bounds in '" + d.name + "'");
      if (r.offset < 0 || size_t(r.offset) + r.width() > d.bytes.size() ||
          !offsets.emplace(r.offset, r.width()).second)
        reject("invalid relocation in '" + d.name + "'");
    }
    int64_t end = 0;
    for (auto [p, width] : offsets) {
      if (p < end)
        reject("overlapping relocations in '" + d.name + "'");
      end = int64_t(p) + width;
    }
  }
  for (auto &f : functions) {
    define(f.name, f.local);
    if (tls.contains(f.name))
      reject("function used as thread storage '" + f.name + "'");
    decls[f.name] = &f;
    if (f.vector_call &&
        (!target.windows_x64() || (f.vector_call.extended() && f.variadic) ||
         f.startup))
      reject("vectorcall requires a fixed-arity Windows x64 function");
    bool thread_init = f.startup == Function::thread_startup &&
                       target.windows_x64() && target.abi == Target::MSVC;
    if (f.startup && ((f.startup != 1 && f.startup != -1 && !thread_init) ||
                      f.result != Void || !f.params.empty() || f.variadic))
      reject("invalid static lifetime routine");
    if (f.local && f.weak)
      reject("a local definition cannot be weak");
    if (f.library_fallback && (!f.weak || target.os != Target::Windows))
      reject("a library fallback requires a weak COFF function");
    if (f.code.empty() || f.code.size() > 4000000)
      reject("invalid function size in '" + f.name + "'");
    if (f.params.size() > 4096 ||
        std::ranges::find(f.params, Void) != f.params.end())
      reject("invalid parameter list in '" + f.name + "'");
    if (f.vector_call && !valid_hvas(f.vector_call, f.result, f.params.size(),
                                     [&](int i) { return f.params[i]; }))
      reject("invalid vectorcall aggregate layout in '" + f.name + "'");
    int previous = -1;
    for (int i : f.indeterminate_params) {
      if (target.arch != Target::VM || dialect.year < 26 || i <= previous ||
          size_t(i) >= f.params.size() || f.params[i] != Ptr)
        reject("invalid indeterminate parameter in '" + f.name + "'");
      previous = i;
    }
  }
  for (auto &name : dll_exports) {
    // An export is written to a linker command line in .drectve.
    // Admit only one plain or decorated name, without option syntax.
    if (!defs.contains(name) ||
        name.find_first_not_of("abcdefghijklmnopqrstuvwxyz"
                               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                               "0123456789_.$?@") != string::npos)
      reject("invalid DLL export name or missing definition");
  }
  for (auto &f : functions) {
    int n = int(f.code.size());
    int max_id = f.max_id();
    if (max_id > n * 16 + 1024)
      reject("sparse register numbers in '" + f.name + "'");
    vector<int> defs_at(max_id + 1, -1);
    auto labels = f.labels();
    int label_count = 0;
    // Up to six argument lanes and four result lanes, each at most 64
    // bytes, with up to 48 bytes of padding per over-aligned home.
    uint64_t frame = f.vector_call && !f.vector_call.aggregates().empty()
                         ? 10 * 64 + 7 * 48
                         : 0;
    for (int i = 0; i < n; ++i) {
      auto &x = f.code[i];
      auto bad = [&](string msg) {
        reject(f.name + " at instruction " + to_string(i) + ": " + msg, x.loc);
      };
      if (x.exception_site &&
          (target.arch != Target::VM || !valid_exception_site(f, x)))
        bad("invalid exception observation site");
      if (x.dst < 0 || (x.dst == 0) != (x.type == Void))
        bad("invalid result register");
      if (x.dst && defs_at[x.dst] != -1)
        bad("duplicate register definition");
      if (x.dst)
        defs_at[x.dst] = i;
      if (x.op == Label || x.op == Jump || x.op == Branch) {
        if (x.label() < 1 || !labels.contains(x.label()))
          bad("invalid label");
        if (x.op == Label)
          ++label_count;
        if (x.op == Branch && !labels.contains(x.extra))
          bad("invalid false label");
      }
      if (x.op >= End && x.op <= Guard && target.arch != Target::VM)
        bad("checked operation requires the VM target");
      if (x.op == Addr || x.op == Call || x.op == AdjustThis ||
          x.op == ThreadAddr) {
        symbol(x.symbol);
        if (tls.contains(x.symbol) != (x.op == ThreadAddr))
          bad("inconsistent thread storage for '" + x.symbol + "'");
      } else if (x.op != UnionField && x.op != VaArg && x.op != Alloc &&
                 !x.symbol.empty())
        bad("unexpected symbol");
      if (!x.variadic_types.empty() && x.op != Call && x.op != Indirect)
        bad("variadic types require a call");
      if (x.vector_call &&
          (!target.windows_x64() || (x.op != Call && x.op != Indirect) ||
           (x.extra && x.vector_call.extended())))
        bad("vectorcall requires a fixed-arity Windows x64 call");
      if (x.op == Alloc) {
        if (x.imm <= 0 || x.imm > INT_MAX || x.extra < 1 || x.extra > 4096 ||
            !std::has_single_bit(unsigned(x.extra)))
          bad("invalid allocation");
        frame += align_up(x.imm, 16) + (x.extra > 16 ? x.extra - 16 : 0);
      }
      if ((x.op == Copy || x.op == Fill) && (x.imm <= 0 || x.imm > INT_MAX))
        bad("invalid memory span");
      if (x.vol && x.op != Load && x.op != Store && x.op != LoadBits &&
          x.op != StoreBits)
        bad("volatile requires a load or store");
      if (x.byte_transfer && (target.arch != Target::VM || x.type != U8 ||
                              (x.op != Load && x.op != LoadBits)))
        bad("byte transfer requires a checked unsigned byte load");
    }
    if (frame + 8ull * max_id > INT_MAX / 2)
      reject("frame too large in '" + f.name + "'");
    if (size_t(label_count) != labels.size())
      reject("duplicate labels in '" + f.name + "'");
    Graph g(f);
    if (g.blocks.back().live && !terminal(f.code.back().op))
      reject("control falls off end of IR function '" + f.name + "'");
    for (int i = 0; i < n; ++i) {
      auto &x = f.code[i];
      auto check = [&](bool ok, string_view msg) {
        if (!ok)
          reject(f.name + " at instruction " + to_string(i) + " (" +
                     string(name(x.op)) + "): " + string(msg),
                 x.loc);
      };
      for (auto a : x.args) {
        check(a > 0 && a <= max_id && defs_at[a] >= 0, "undefined register");
        int d = defs_at[a];
        if (g.blocks[g.which[i]].live) {
          check(g.which[d] == g.which[i] ? d < i
                                         : g.dominates(g.which[d], g.which[i]),
                "definition does not dominate use");
        }
      }
      auto arg = [&](size_t j) { return f.code[defs_at[x.args.at(j)]].type; };
      auto arity = [&](size_t k) {
        check(x.args.size() == k, "wrong operand count");
      };
      // [atomics.types.operations] The optional trailing operands name
      // the order (success and failure orders together for a compare).
      if (atomic(x.op)) {
        size_t first = atomic_operands(x.op);
        if (x.args.size() != first) {
          arity(first + (x.op == AtomicCompare ? 2 : 1));
          for (size_t i = first; i < x.args.size(); ++i)
            check(arg(i) == I32, "atomic memory order must be i32");
        }
        check(!x.extra && (!x.imm || (x.op == AtomicFence && x.imm == 1)),
              "invalid atomic operand");
      }
      Type t = x.type;
      switch (x.op) {
      case Nop:
      case Label:
      case Jump:
      case Breakpoint:
        arity(0);
        check(!t, "unexpected result");
        break;
      case Trap:
        // The Windows fast-fail trap carries a 32-bit failure code.
        check(!t && !x.imm && !x.extra &&
                  (x.args.empty() || (target.windows_x64() &&
                                      x.args.size() == 1 && arg(0) == U32)),
              "invalid trap operation");
        break;
      case Freeze:
        check(!t && (x.args.size() == 1 || x.args.size() == 2) &&
                  arg(0) == Ptr && (x.imm == 0 || x.imm == 1) &&
                  (x.args.size() == 1 || (x.imm == 0 && arg(1) == Ptr)),
              "invalid freeze operation");
        break;
      case End:
        arity(1);
        check(!t && arg(0) == Ptr, "expected lifetime address");
        break;
      case Bounds:
        arity(1);
        check(t == Ptr && arg(0) == Ptr && x.imm > 0 &&
                  (x.extra == 0 || x.extra == 1),
              "expected byte extent");
        break;
      case Packed:
        arity(1);
        check(t == Ptr && arg(0) == Ptr && x.imm >= 1 && x.imm <= 16 &&
                  std::has_single_bit(unsigned(x.imm)) && !x.extra,
              "invalid packed alignment");
        break;
      case UnionField: {
        if (x.args.size() == 2)
          check(arg(1) == I64 && !x.imm, "invalid union member index");
        else
          arity(1);
        auto it = unions.find(x.symbol);
        check(t == Ptr && arg(0) == Ptr && it != unions.end() && x.imm >= 0 &&
                  size_t(x.imm) < it->second.fields.size(),
              "invalid union field");
        break;
      }
      case UnionActivate:
        arity(1);
        check(!t && arg(0) == Ptr && x.imm >= 0 && x.imm <= INT_MAX,
              "invalid union lifetime transition");
        break;
      case Distance:
        arity(2);
        check(t == I64 && arg(0) == Ptr && arg(1) == Ptr,
              "expected pointer difference");
        break;
      case Guard:
        arity(1);
        check(!t && arg(0) == Bool, "invalid semantic check");
        break;
      case Branch:
        arity(1);
        check(!t && arg(0) == Bool, "expected boolean condition");
        break;
      case Ret:
        arity(f.result != Void);
        check(!t && (!f.result || arg(0) == f.result), "incorrect return type");
        break;
      case Arg:
        arity(0);
        check(uint64_t(x.imm) < f.params.size() && t == f.params[x.imm],
              "parameter mismatch");
        break;
      case FrameAddress:
        arity(0);
        check(t == Ptr && !x.imm && !x.extra && !x.vol,
              "invalid frame address");
        break;
      case X86Cpuid:
        arity(3);
        check(target.arch == Target::X64 && !t && arg(0) == Ptr &&
                  arg(1) == I32 && arg(2) == I32 && !x.imm && !x.extra &&
                  !x.vol,
              "invalid x86-64 CPUID operation");
        break;
      case X86Timestamp:
        check(target.arch == Target::X64 && t == U64 &&
                  (x.args.empty() || (x.args.size() == 1 && arg(0) == Ptr)) &&
                  !x.imm && !x.extra && x.symbol.empty(),
              "invalid x86-64 timestamp operation");
        break;
      case X86Hint:
        arity(0);
        check(target.arch == Target::X64 && !t &&
                  uint64_t(x.imm) <= uint64_t(X86HintKind::MFence) &&
                  !x.extra && x.symbol.empty(),
              "invalid x86-64 instruction hint");
        break;
      case Alloc:
        check(x.symbol.empty() || occupants.contains(x.symbol),
              "unknown automatic object type");
        [[fallthrough]];
      case Addr:
      case ThreadAddr:
        arity(0);
        check(t == Ptr, "expected pointer result");
        break;
      case Const:
        arity(0);
        check(t, "missing constant type");
        break;
      case BitCast:
        arity(1);
        check(t && size(t) == size(arg(0)) && t != Ptr && arg(0) != Ptr,
              "bitcast requires equal-width non-pointer representations");
        break;
      case VaStart:
      case VaArg:
      case VaEnd:
      case VaCopy:
        arity(x.op == VaCopy ? 2 : 1);
        check(arg(0) == Ptr && (x.op != VaCopy || arg(1) == Ptr),
              "va_list operand must be an address");
        check((x.op == VaArg) == (t != Void), "invalid variadic result");
        check(x.op != VaStart || f.variadic,
              "va_start in a fixed-arity function");
        check(!x.extra && (!x.imm ||
                           (x.imm == 1 && (x.op == VaStart ||
                                           (x.op == VaArg && t == Ptr &&
                                            (x.symbol == "char const*" ||
                                             x.symbol == "wchar_t const*"))))),
              "invalid variadic operand");
        break;
      case AtomicFence:
        check(!t, "atomic fence must not produce a value");
        break;
      case FenvGet:
      case FenvSet:
        arity(x.op == FenvGet ? 0 : 1);
        check(x.op == FenvGet ? t == U64 : (!t && arg(0) == U64),
              "floating-point environment requires a u64 image");
        break;
      case SaveContext:
        arity(1);
        check(t == I32 && arg(0) == Ptr, "invalid save_context types");
        break;
      case RestoreContext:
        arity(2);
        check(!t && arg(0) == Ptr && arg(1) == I32,
              "invalid restore_context types");
        break;
      case AtomicExchange:
      case AtomicCompare:
        check(t && arg(0) == Ptr && arg(1) == t &&
                  (x.op != AtomicCompare || arg(2) == t),
              "invalid atomic read-modify-write");
        break;
      case LoadBits:
      case StoreBits: {
        bool read = x.op == LoadBits;
        arity(read ? 1 : 2);
        Type unit = read ? t : arg(1);
        check(arg(0) == Ptr && (read || !t) && unit >= Bool && unit <= U64 &&
                  x.imm >= 1 && x.imm <= (unit == Bool ? 1 : 8 * size(unit)) &&
                  x.extra >= 0 && x.extra <= 8 * size(unit) - x.imm,
              "invalid bit-field access");
        break;
      }
      case Load:
        arity(1);
        [[fallthrough]];
      case AtomicLoad:
        check(t && arg(0) == Ptr, "invalid load");
        break;
      case Store:
        arity(2);
        [[fallthrough]];
      case AtomicStore:
        check(!t && arg(0) == Ptr, "invalid store");
        break;
      case Copy:
      case Fill:
        arity(2);
        check(!t && arg(0) == Ptr && arg(1) == (x.op == Copy ? Ptr : U8),
              "invalid memory operation");
        break;
      case Cast:
        arity(1);
        check(t, "missing cast type");
        break;
      case Clz:
      case Ctz:
      case Popcount:
        arity(1);
        check(unsigned_integer(t) && t == arg(0),
              "bit count requires a matching unsigned integer operand");
        break;
      case Sqrt:
        arity(1);
        check(floating(t) && t == arg(0),
              "sqrt requires a matching floating operand");
        break;
      case Not:
      case Neg:
        arity(1);
        check(t == arg(0) && t != Ptr && (x.op != Not || !floating(t)),
              "invalid unary operand");
        break;
      case AdjustThis:
        arity(0);
        check(target.windows_x64() && target.abi == Target::MSVC && f.local &&
                  !f.startup && n == 1 && !t && !f.constant,
              "invalid this-adjusting thunk");
        check((x.extra == 0 || x.extra == 1) &&
                  size_t(x.extra) < f.params.size() && f.params[0] == Ptr &&
                  f.params[x.extra] == Ptr && x.imm &&
                  std::in_range<int>(x.imm),
              "invalid receiver adjustment");
        for (auto &h : f.vector_call.aggregates())
          check(h.parameter != x.extra,
                "vectorcall aggregate cannot be a receiver");
        check(x.symbol != f.name, "recursive receiver adjustment");
        if (auto it = decls.find(x.symbol); it != decls.end()) {
          const auto &callee = *it->second;
          check(callee.result == f.result && callee.params == f.params &&
                    callee.variadic == f.variadic &&
                    callee.vector_call == f.vector_call,
                "receiver thunk signature mismatch");
        } else
          check(!defs.contains(x.symbol), "cannot forward to a data object");
        break;
      case Call:
      case Indirect: {
        int first = x.op == Indirect;
        int argc = int(x.args.size()) - first;
        check(argc >= 0 && argc <= 4096 && (!first || arg(0) == Ptr),
              "invalid call");
        check(x.extra >= 0 && x.extra <= argc + 1, "invalid variadic boundary");
        if (x.vector_call)
          check(valid_hvas(x.vector_call, t, argc,
                           [&](int i) { return arg(i + first); }),
                "invalid vectorcall call aggregate layout");
        if (!x.variadic_types.empty()) {
          check(x.extra &&
                    x.variadic_types.size() == size_t(argc + 1 - x.extra),
                "variadic type count mismatch");
          for (const auto &type : x.variadic_types)
            check(!type.empty(), "missing variadic argument type");
        }
        if (x.op == Indirect)
          break;
        if (auto it = decls.find(x.symbol); it != decls.end()) {
          auto &fn = *it->second;
          check(fn.result == t && size_t(argc) >= fn.params.size() &&
                    (fn.variadic || size_t(argc) == fn.params.size()),
                "call signature mismatch");
          check(x.vector_call == fn.vector_call, "calling convention mismatch");
          check(x.extra == (fn.variadic ? int(fn.params.size()) + 1 : 0),
                "call variadic boundary mismatch");
          for (size_t k = 0; k < fn.params.size(); ++k)
            check(fn.params[k] == arg(k), "argument type mismatch");
        } else
          check(!defs.contains(x.symbol), "cannot call a data object");
        break;
      }
      default:
        arity(2);
        if (x.op == Add && arg(0) == Ptr) {
          check(t == Ptr && arg(1) == I64, "pointer offset must be i64");
          break;
        }
        check(arg(0) == arg(1) && t == (comparison(x.op) ? Bool : arg(0)),
              "type mismatch");
        check(!floating(arg(0)) || x.op < Mod || comparison(x.op),
              "invalid floating-point operation");
        check(arg(0) != Ptr || comparison(x.op), "invalid pointer operation");
      }
    }
  }
}
Json analyze(const Module &m) {
  Json::Array functions;
  for (auto &f : m.functions) {
    Graph g(f);
    Json::Array blocks, calls;
    int64_t storage = 0;
    for (auto &x : f.code) {
      if (x.op == Call || x.op == AdjustThis)
        calls.emplace_back(x.symbol);
      if (x.op == Alloc)
        storage += x.imm;
    }
    for (size_t i = 0; i < g.blocks.size(); ++i) {
      auto &b = g.blocks[i];
      Json::Array succ, back;
      for (int j : b.succ) {
        succ.emplace_back(j);
        if (b.live && g.dominates(j, int(i)))
          back.emplace_back(j);
      }
      blocks.push_back({{"id", int(i)},
                        {"begin", b.begin},
                        {"end", b.end},
                        {"reachable", b.live},
                        {"idom", b.idom},
                        {"successors", succ},
                        {"back_edges", back}});
    }
    functions.push_back({{"name", f.name},
                         {"blocks", blocks},
                         {"calls", calls},
                         {"local_bytes", storage},
                         {"instructions", int(f.code.size())}});
  }
  return m.dialect.describe({{"format", "cfcpp.analysis/1"},
                             {"functions", std::move(functions)},
                             {"target", m.target.name()}});
}
} // namespace cf::ir
