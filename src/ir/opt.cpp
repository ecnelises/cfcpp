#include "ir/ir.hpp"
#include <algorithm>
#include <cfenv>
#include <map>

namespace cf::ir {
namespace {
// Directed rounding brackets the exact result. Matching bit patterns
// also rule out a mode-dependent zero sign after exact cancellation.
std::optional<uint64_t> exact_result(Op op, Type from, Type to, uint64_t a,
                                     uint64_t b) {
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
}
bool pure(const Inst &x, const vector<Type> &types) {
  return x.dst && x.op != Call && x.op != Indirect && x.op != VaArg &&
         x.op != SaveContext && !atomic(x.op) && !x.vol &&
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

// Only direct non-volatile loads/stores of a uniform type can participate in
// stack forwarding. Any address escape, including offset arithmetic, opts out.
void simplify(Function &f, int level) {
  auto types = f.types();
  vector<bool> local(types.size());
  vector<Type> access(types.size(), Void);
  vector<int> sizes(types.size());
  for (auto &x : f.code)
    if (x.op == Alloc) {
      local[x.dst] = true;
      sizes[x.dst] = int(x.imm);
    }
  for (auto &x : f.code)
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
    }
  std::unordered_map<int, int> slot, last_store;
  vector<int> alias(types.size());
  vector<std::optional<uint64_t>> known(types.size());
  using Key = std::tuple<Op, Type, int64_t, int, int, string>;
  std::map<Key, int> cse;
  auto root = [&](int r) {
    while (alias[r])
      r = alias[r];
    return r;
  };
  for (size_t i = 0; i < f.code.size(); ++i) {
    auto &x = f.code[i];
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
    if (x.op == Const)
      known[x.dst] = normalize(x.imm, x.type);
    else if (effect)
      continue;
    if (level >= 2 && binary(x.op) && known[s] && !floating(x.type) &&
        x.type == types[r]) {
      if ((*known[s] == 0 && (x.op == Add || x.op == Sub || x.op == BitOr ||
                              x.op == BitXor || x.op == Shl || x.op == Shr)) ||
          (*known[s] == 1 && (x.op == Mul || x.op == Div)))
        alias[x.dst] = r;
    }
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
}
} // namespace
void optimize(Module &m, int level) {
  m.verify();
  // In the checked target, even an otherwise dead arithmetic or memory
  // operation can trap. Keep all observations until a proof of safety exists.
  if (level <= 0 || m.target.arch == Target::VM)
    return;
  for (auto &f : m.functions) {
    prune(f);
    for (int round = 0; round < (level == 1 ? 2 : 6); ++round) {
      auto n = f.code.size();
      simplify(f, level);
      prune(f);
      if (f.code.size() == n)
        break;
    }
  }
  m.verify();
}
} // namespace cf::ir
