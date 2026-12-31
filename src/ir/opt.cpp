#include "ir/ir.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cfenv>
#include <climits>
#include <map>
#include <unordered_map>

namespace cf::ir {
namespace {
// Directed rounding brackets the exact result. Matching bit patterns
// also rule out a mode-dependent zero sign after exact cancellation.
std::optional<uint64_t> exact_result(Op op, Type from, Type to, uint64_t a,
                                     uint64_t b) {
#ifdef __EMSCRIPTEN__
  // The host cannot bracket floating-point operations by directed rounding.
  return {};
#else
  std::fenv_t saved;
  if (std::feholdexcept(&saved))
    return {};
  std::optional<uint64_t> result;
  if (!std::fesetround(FE_DOWNWARD)) {
    auto down = evaluate(op, from, to, a, b);
    if (down && !std::fetestexcept(FE_ALL_EXCEPT) &&
        !std::fesetround(FE_UPWARD)) {
      auto up = evaluate(op, from, to, a, b);
      if (down == up && !std::fetestexcept(FE_ALL_EXCEPT))
        result = down;
    }
  }
  std::fesetenv(&saved);
  return result;
#endif
}
bool pure(const Inst &x, const vector<Type> &types) {
  return x.dst && x.op != Call && x.op != Indirect && x.op != VaArg &&
         x.op != SaveContext && x.op != X86Timestamp && !atomic(x.op) &&
         !x.vol &&
         (x.args.empty() || !floating_effect(x.op, types[x.args[0]], x.type));
}
void prune(Function &f) {
  Graph graph(f);
  auto types = f.types();
  vector<int> def(f.max_id() + 1, -1);
  vector<bool> keep(f.code.size());
  vector<int> work;
  for (int i = 0; i < int(f.code.size()); ++i) {
    auto &x = f.code[i];
    if (!graph.blocks[graph.which[i]].live)
      continue;
    if (x.dst)
      def[x.dst] = i;
    if (!pure(x, types) && x.op != Nop)
      work.push_back(i);
  }
  while (!work.empty()) {
    int i = work.back();
    work.pop_back();
    if (keep[i])
      continue;
    keep[i] = true;
    for (int r : f.code[i].args)
      work.push_back(def[r]);
  }
  vector<int> ids(def.size());
  int id = 0;
  for (size_t i = 0; i < f.code.size(); ++i)
    if (keep[i] && f.code[i].dst)
      ids[f.code[i].dst] = ++id;
  vector<Inst> code;
  for (size_t i = 0; i < f.code.size(); ++i)
    if (keep[i]) {
      auto &x = f.code[i];
      x.dst = ids[x.dst];
      for (auto &a : x.args)
        a = ids[a];
      code.push_back(std::move(x));
    }
  f.code = std::move(code);
}

// On native integer CFIR the result need only agree on defined inputs.
// Dropping a use still leaves the producer subject to the effect check in
// prune. In particular, evaluating a call or a volatile load remains visible.
void reduce_integer(Inst &x, Type from, std::optional<uint64_t> left,
                    std::optional<uint64_t> right, int &alias) {
  if (left && right)
    return;
  auto constant = [&](int64_t value) {
    x.op = Const;
    x.imm = value;
    x.args.clear();
  };
  if (x.args[0] == x.args[1]) {
    if (comparison(x.op))
      constant(x.op == Eq || x.op == Le || x.op == Ge);
    else if (x.op == Sub || x.op == BitXor || x.op == Mod)
      constant(0);
    else if (x.op == Div)
      constant(1);
    else if (x.op == BitAnd || x.op == BitOr)
      alias = x.args[0];
    return;
  }
  if (left && (x.op == Add || x.op == Mul || x.op == BitAnd || x.op == BitOr ||
               x.op == BitXor)) {
    std::swap(x.args[0], x.args[1]);
    right = left;
  }
  if (!right)
    return;
  auto ones = normalize(UINT64_MAX, from);
  if ((!*right && (x.op == Add || x.op == Sub || x.op == BitOr ||
                   x.op == BitXor || x.op == Shl || x.op == Shr)) ||
      (*right == 1 && (x.op == Mul || x.op == Div)) ||
      (*right == ones && x.op == BitAnd))
    alias = x.args[0];
  else if ((!*right && (x.op == BitAnd || x.op == Mul)) ||
           (*right == ones && x.op == BitOr))
    alias = x.args[1];
  else if (*right == 1 && x.op == Mod)
    constant(0);
}

// Shift counts and masks need their own definitions. The same multiplier
// can also reach a return, an ordinary store or a different reduction.
std::optional<uint64_t> reduce_power(Inst &x, uint64_t operand) {
  if (x.op != Mul && x.op != Div && x.op != Mod)
    return {};
  if (x.op != Mul && !unsigned_integer(x.type))
    return {};
  // Only the low bits of a product are observed, including when the
  // sign bit is the multiplier's only set bit.
  operand &= UINT64_MAX >> (64 - 8 * size(x.type));
  if (operand <= 1 || !std::has_single_bit(operand))
    return {};
  if (x.op == Mod) {
    x.op = BitAnd;
    return operand - 1;
  }
  x.op = x.op == Mul ? Shl : Shr;
  return std::countr_zero(operand);
}

// The producer and consumer operate at the same machine width. A round
// trip through a wider integer recovers the original low bits even when
// the intermediate signedness differs.
int cancel_integer(const Inst &x, const Inst &producer, int other,
                   const vector<Type> &types) {
  if (!sign(x.type) && !unsigned_integer(x.type))
    return 0;
  if (x.op == Cast || x.op == BitCast) {
    if (producer.op == x.op &&
        (sign(producer.type) || unsigned_integer(producer.type)) &&
        size(producer.type) >= size(x.type) &&
        types[producer.args[0]] == x.type)
      return producer.args[0];
  } else if ((x.op == Neg || x.op == Not) && producer.op == x.op) {
    return producer.args[0];
  } else if ((x.op == Sub && producer.op == Add) ||
             (x.op == BitXor && producer.op == BitXor)) {
    if (producer.args[0] == other)
      return producer.args[1];
    if (producer.args[1] == other)
      return producer.args[0];
  } else if (x.op == Add && producer.op == Sub && producer.args[1] == other)
    return producer.args[0];
  return 0;
}

// Only direct non-volatile loads/stores of a uniform type can participate in
// stack forwarding. Any address escape, including offset arithmetic, opts out.
void simplify(Function &f, int level) {
  auto types = f.types();
  vector<bool> local(types.size());
  vector<Type> access(types.size(), Void);
  vector<int> sizes(types.size());
  bool across_blocks = level >= 2;
  vector<int> single_store(types.size(), -1);
  for (const auto &x : f.code) {
    if (x.op == SaveContext)
      across_blocks = false;
    if (x.op == Alloc) {
      local[x.dst] = true;
      sizes[x.dst] = int(x.imm);
    }
  }
  for (int i = 0; i < int(f.code.size()); ++i) {
    const auto &x = f.code[i];
    for (size_t j = 0; j < x.args.size(); ++j) {
      int r = x.args[j];
      if (!local[r])
        continue;
      if (j || x.vol || (x.op != Load && x.op != Store)) {
        local[r] = false;
        continue;
      }
      Type t = x.op == Load ? x.type : types[x.args[1]];
      if ((access[r] != Void && access[r] != t) || size(t) != sizes[r])
        local[r] = false;
      access[r] = t;
      if (x.op == Store)
        single_store[r] = single_store[r] == -1 ? i : -2;
    }
  }
  // A single store to a private scalar can supply loads in dominated
  // blocks, even across calls and back edges. A saved context may resume
  // with different stack contents, outside the ordinary control-flow graph.
  std::optional<Graph> graph;
  auto reaching_value = [&](int r, size_t use) {
    int site = single_store[r];
    if (!across_blocks || site < 0)
      return 0;
    if (!graph)
      graph.emplace(f);
    int from = graph->which[site], to = graph->which[use];
    if (from == to || !graph->dominates(from, to))
      return 0;
    return f.code[site].args[1];
  };
  std::unordered_map<int, int> slot, last_store;
  vector<int> alias(types.size());
  vector<int> definition(types.size(), -1);
  vector<std::optional<uint64_t>> known(types.size());
  using Key = std::tuple<Op, Type, int64_t, int, int, string>;
  std::map<Key, int> cse;
  vector<std::pair<size_t, Inst>> literals;
  auto literal = [&](size_t at, Type type, uint64_t value) {
    Key key{Const, type, int64_t(value), 0, 0, {}};
    int id = int(types.size());
    auto [it, fresh] = cse.emplace(std::move(key), id);
    if (!fresh)
      return it->second;
    types.push_back(type);
    local.push_back(false);
    alias.push_back(0);
    definition.push_back(-1);
    known.push_back(value);
    Inst n{Const, type, id, {}, int64_t(value)};
    n.loc = f.code[at].loc;
    literals.emplace_back(at, std::move(n));
    return id;
  };
  auto root = [&](int r) {
    while (alias[r])
      r = alias[r];
    return r;
  };
  for (size_t i = 0; i < f.code.size(); ++i) {
    auto &x = f.code[i];
    if (x.dst)
      definition[x.dst] = int(i);
    for (int &a : x.args)
      a = root(a);
    int r = x.args.empty() ? 0 : x.args[0];
    int s = x.args.size() < 2 ? 0 : x.args[1];
    // The first execution of save_context falls through. A second
    // execution can arrive from a different function.
    if (x.op == Label || x.op == SaveContext || terminal(x.op)) {
      slot.clear();
      last_store.clear();
      cse.clear();
    }
    if (x.op == Store && local[r]) {
      if (last_store.contains(r))
        f.code[last_store.at(r)] = Inst{};
      slot[r] = s;
      last_store[r] = int(i);
    } else if (x.op == Load && local[r]) {
      if (slot.contains(r))
        alias[x.dst] = slot.at(r);
      else if (int value = reaching_value(r, i))
        slot[r] = alias[x.dst] = root(value);
      else
        slot[r] = x.dst;
      last_store.erase(r);
    }
    if (x.op == Branch && (known[r] || x.imm == x.extra)) {
      x.op = Jump;
      x.imm = known[r].value_or(1) ? x.imm : x.extra;
      x.extra = 0;
      x.args.clear();
    }
    if (x.op == Cast && types[r] == x.type)
      alias[x.dst] = r;
    if (level >= 2 && x.dst && !alias[x.dst]) {
      if (definition[r] >= 0)
        alias[x.dst] = cancel_integer(x, f.code[definition[r]], s, types);
      if (!alias[x.dst] && (x.op == Add || x.op == BitXor) &&
          definition[s] >= 0)
        alias[x.dst] = cancel_integer(x, f.code[definition[s]], r, types);
      if (alias[x.dst])
        continue;
    }
    bool effect = floating_effect(x.op, types[r], x.type);
    if (x.op >= Cast && x.op <= Ge && known[r] && (!s || known[s])) {
      auto v = effect ? exact_result(x.op, types[r], x.type, *known[r],
                                     s ? *known[s] : 0)
                      : evaluate(x.op, types[r], x.type, *known[r],
                                 s ? *known[s] : 0);
      if (v) {
        x.op = Const;
        x.imm = int64_t(*v);
        x.args.clear();
        r = s = 0;
      }
    }
    if (level >= 2 && binary(x.op)) {
      if (sign(types[r]) || unsigned_integer(types[r]) || types[r] == Bool) {
        reduce_integer(x, types[r], known[r], known[s], alias[x.dst]);
        r = x.args.empty() ? 0 : x.args[0];
        s = x.args.empty() ? 0 : x.args[1];
        if (known[s] && !known[r] && !alias[x.dst])
          if (auto value = reduce_power(x, *known[s]))
            x.args[1] = s = literal(i, x.type, *value);
      } else if (types[r] == Ptr && x.op == Add && known[s] == 0)
        alias[x.dst] = r;
    }
    if (x.op == Const)
      known[x.dst] = normalize(x.imm, x.type);
    else if (effect)
      continue;
    if (level >= 2 &&
        (x.op == Addr || x.op == ThreadAddr || x.op == Const || x.op == Arg ||
         (x.op >= Cast && x.op <= Ge)) &&
        !alias[x.dst]) {
      Key k{x.op, x.type, x.imm, r, s, x.symbol};
      auto [it, inserted] = cse.emplace(std::move(k), x.dst);
      if (!inserted)
        alias[x.dst] = it->second;
    }
  }
  vector<bool> read(types.size());
  for (auto &x : f.code) {
    for (int &a : x.args)
      a = root(a);
    if (x.op == Load && !alias[x.dst])
      read[x.args[0]] = true;
  }
  for (auto &x : f.code)
    if (x.op == Store && local[x.args[0]] && !read[x.args[0]])
      x = Inst{};
  // Delay insertion until stack forwarding no longer needs the original
  // instruction indices. At most one new literal precedes an instruction.
  if (!literals.empty()) {
    vector<Inst> code;
    code.reserve(f.code.size() + literals.size());
    auto it = literals.begin();
    for (size_t i = 0; i < f.code.size(); ++i) {
      if (it != literals.end() && it->first == i)
        code.push_back(std::move((it++)->second));
      code.push_back(std::move(f.code[i]));
    }
    f.code = std::move(code);
  }
}

// Small accessors often select a result in one of several blocks. Only
// substitute local or ODR-equivalent definitions. A COFF weak external
// can be replaced by a definition from another object or archive.
constexpr size_t leaf_limit = 24;
struct Leaf {
  const Function *fn;
  size_t cost;
  bool flow, multiple_returns;
};
using Leaves = std::unordered_map<string_view, Leaf>;

void consider(Leaves &leaves, const Function &f) {
  if (!f.inline_candidate || (!f.local && !f.weak) || f.library_fallback ||
      f.startup || f.variadic || f.vector_call || f.code.empty() ||
      f.code.size() > leaf_limit || f.code.back().op != Ret)
    return;
  size_t cost = 0;
  int branches = 0, returns = 0;
  bool flow = false;
  for (size_t i = 0; i < f.code.size(); ++i) {
    auto &x = f.code[i];
    auto op = x.op;
    if (op == Arg || op == Label) {
      flow |= op == Label;
      continue;
    }
    if (op == Ret) {
      ++returns;
      continue;
    }
    if (op == Jump || op == Branch) {
      // Require forward edges. Then every value precedes its uses even
      // when the original label numbers are sparse or out of order.
      for (size_t j = 0; j < i; ++j)
        if (f.code[j].op == Label &&
            (f.code[j].label() == x.label() ||
             (op == Branch && f.code[j].label() == x.extra)))
          return;
      if (op == Branch) {
        if (++branches > 2)
          return;
        cost += 2;
      }
      continue;
    }
    // No frame-dependent operations or further calls. Keep ordinary
    // and volatile memory effects on their original control paths.
    if (op != Trap && op != Const && op != Addr && op != ThreadAddr &&
        op != Load && op != Store && op != BitCast && !(op >= Cast && op <= Ge))
      return;
    ++cost;
  }
  if (cost > (branches ? 14u : 8u))
    return;
  // Charge for additional block boundaries and a possible return slot.
  if (flow)
    cost += 4;
  leaves.emplace(f.name, Leaf{&f, cost, flow, returns > 1});
}

// Multiple exits need a join in the caller. In tail position they
// already return directly to the right place. Otherwise a private
// scalar slot carries the value across the merge, just as for ?:.
void expand_leaf(vector<Inst> &out, const Inst &call, const Leaf &leaf,
                 int &next, int &last_label, bool tail) {
  std::array<int, leaf_limit + 1> values{};
  // Translate on first use. A branch can refer to a later label whose
  // original number is anywhere in the positive int range.
  std::array<std::pair<int, int>, leaf_limit> labels{};
  size_t count = 0;
  auto label = [&](int id) {
    for (size_t i = 0; i < count; ++i)
      if (labels[i].first == id)
        return labels[i].second;
    labels[count++] = {id, ++last_label};
    return last_label;
  };
  int join = leaf.multiple_returns && !tail ? ++last_label : 0;
  int slot = 0;
  if (join && call.dst) {
    slot = ++next;
    int width = size(call.type);
    out.push_back({Alloc, Ptr, slot, {}, width, width, {}, call.loc});
  }
  for (auto &x : leaf.fn->code) {
    if (x.op == Arg) {
      values[x.dst] = call.args[size_t(x.imm)];
      continue;
    }
    if (x.op == Ret && !tail) {
      if (join) {
        if (slot)
          out.push_back(
              {Store, Void, 0, {slot, values[x.args[0]]}, 0, 0, {}, call.loc});
        if (&x != &leaf.fn->code.back())
          out.push_back({Jump, Void, 0, {}, join, 0, {}, call.loc});
      } else if (call.dst) {
        // Keep uses in blocks stored before their dominator valid until
        // simplify() removes this identity cast.
        out.push_back({Cast,
                       call.type,
                       call.dst,
                       {values[x.args[0]]},
                       0,
                       0,
                       {},
                       call.loc});
      }
      continue;
    }
    auto &clone = out.emplace_back(x);
    for (auto &a : clone.args)
      a = values[a];
    if (x.dst)
      clone.dst = values[x.dst] = ++next;
    if (x.op == Label || x.op == Jump || x.op == Branch)
      clone.imm = label(x.label());
    if (x.op == Branch)
      clone.extra = label(x.extra);
  }
  if (join) {
    out.push_back({Label, Void, 0, {}, join, 0, {}, call.loc});
    if (slot)
      out.push_back({Load, call.type, call.dst, {slot}, 0, 0, {}, call.loc});
  }
}

bool inline_calls(Function &f, const Leaves &leaves, size_t &budget) {
  vector<Inst> expanded;
  size_t copied = 0;
  int next = 0, last_label = -1;
  for (size_t i = 0; i < f.code.size(); ++i) {
    auto &call = f.code[i];
    if (call.op != Call)
      continue;
    auto found = leaves.find(call.symbol);
    if (found == leaves.end() || found->second.cost > budget)
      continue;
    auto &leaf = found->second;
    if (leaf.flow) {
      if (last_label < 0) {
        last_label = 0;
        for (auto &x : f.code)
          if (x.op == Label)
            last_label = std::max(last_label, x.label());
      }
      if (last_label > INT_MAX - int(leaf_limit))
        continue;
    }
    if (!copied) {
      next = f.max_id();
      expanded.reserve(f.code.size() + budget);
    }
    budget -= leaf.cost;
    while (copied < i)
      expanded.push_back(std::move(f.code[copied++]));
    copied = i + 1;
    bool tail = leaf.multiple_returns && copied < f.code.size() &&
                f.code[copied].op == Ret && f.result == call.type &&
                (!call.dst || f.code[copied].args[0] == call.dst);
    expand_leaf(expanded, call, leaf, next, last_label, tail);
    if (tail)
      ++copied;
  }
  if (!copied)
    return false;
  while (copied < f.code.size())
    expanded.push_back(std::move(f.code[copied++]));
  f.code = std::move(expanded);
  return true;
}

void simplify_body(Function &f, int level) {
  prune(f);
  for (int round = 0; round < (level == 1 ? 2 : 6); ++round) {
    auto n = f.code.size();
    simplify(f, level);
    prune(f);
    if (f.code.size() == n)
      break;
  }
}

void inline_leaves(Module &m, int level) {
  Leaves leaves;
  vector<size_t> room;
  room.reserve(m.functions.size());
  for (const auto &f : m.functions) {
    consider(leaves, f);
    room.push_back(std::min<size_t>(512, 64 + f.code.size() / 4));
  }
  // A wrapper may become a new leaf after inlining. Publish it only to
  // the next round, so definition order cannot affect the result.
  for (int round = 0; round < 3 && !leaves.empty(); ++round) {
    Leaves fresh;
    for (size_t i = 0; i < m.functions.size(); ++i) {
      auto &f = m.functions[i];
      if (inline_calls(f, leaves, room[i])) {
        simplify_body(f, level);
        consider(fresh, f);
      }
    }
    leaves = std::move(fresh);
  }
}
} // namespace
void optimize(Module &m, int level) {
  m.verify();
  // In the checked target, even an otherwise dead arithmetic or memory
  // operation can trap. Keep all observations until a proof of safety exists.
  if (level <= 0 || m.target.arch == Target::VM)
    return;
  for (auto &f : m.functions)
    simplify_body(f, level);
  if (level >= 2 && m.target.arch != Target::Wasm64)
    inline_leaves(m, level);
  m.verify();
}
} // namespace cf::ir
