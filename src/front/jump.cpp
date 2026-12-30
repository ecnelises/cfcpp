#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [stmt.dcl] A point in a function is described by its active declarations
// in construction order. Try blocks and handlers are separate barriers.
// Markers refer to statements so lowering can find the real cleanup depth,
// including temporary objects whose lifetimes were extended by a reference.
struct Transfers {
  const std::unordered_map<Expr, Expr> &discarded;
  Args active;
  Map<Args> labels;
  struct Goto {
    Expr statement;
    Args from;
    bool emit;
  };
  vector<Goto> gotos;
  JumpPlan plan;
  std::unordered_set<Variable *> shared;

  void edge(Expr node, std::span<const Expr> from, std::span<const Expr> to,
            bool emit) {
    size_t common = 0;
    while (common < from.size() && common < to.size() &&
           from[common] == to[common])
      ++common;
    if (from.size() == common && to.size() == common)
      return;
    JumpPlan::Edge transfer;
    if (from.size() > common)
      transfer.leave = from[common];
    for (auto entry : to.subspan(common)) {
      if (entry->kind != N::Decl)
        fail(node->loc, "jump enters a try block or handler", "E.jump.enter");
      auto *v = entry->var;
      if (!v->vacuous_initialization)
        fail(node->loc, "jump bypasses initialization of '" + v->name + "'",
             "E.jump.init");
      if (emit) {
        transfer.enter.push_back(v);
        if (shared.insert(v).second)
          plan.shared.push_back(v);
      }
    }
    if (emit)
      plan.edges.emplace(node, std::move(transfer));
  }

  void walk(Expr e, size_t dispatch = 0, bool emit = true) {
    if (!e || e->type)
      return;
    auto start = active.size();
    switch (e->kind) {
    case N::Empty:
      if (auto it = discarded.find(e); it != discarded.end())
        walk(it->second, dispatch, false);
      break;
    case N::Decl:
      if (e->var->storage == Storage::Local)
        active.push_back(e);
      return;
    case N::Block:
      for (auto child : e->children)
        walk(child, dispatch, emit);
      if (e->text == "declarations")
        return;
      break;
    case N::Label:
      labels.emplace(e->text, active);
      return walk(e->arg(), dispatch, emit);
    case N::Goto:
      gotos.push_back({e, active, emit});
      return;
    case N::Switch:
      walk(e->arg(1), start, emit);
      break;
    case N::Case:
      // An enclosing switch is always an ancestor of its case labels.
      if (active.size() != dispatch)
        edge(e, {}, std::span(active).subspan(dispatch), emit);
      return walk(e->arg(), dispatch, emit);
    case N::If:
      walk(e->arg(1), dispatch, emit);
      active.resize(start);
      walk(e->arg(2), dispatch, emit);
      break;
    case N::For:
      walk(e->arg(), dispatch, emit);
      if (e->children.size() > 4)
        walk(e->arg(4), dispatch, emit);
      walk(e->arg(3), dispatch, emit);
      break;
    case N::While:
      if (e->children.size() > 2)
        walk(e->arg(2), dispatch, emit);
      walk(e->arg(1), dispatch, emit);
      break;
    case N::Do:
      walk(e->arg(1), dispatch, emit);
      break;
    case N::Try:
      for (auto branch : e->children) {
        active.resize(start);
        bool handler = branch->kind == N::Handler;
        active.push_back(handler ? branch : e);
        walk(handler ? branch->arg() : branch, dispatch, emit);
      }
      break;
    default:
      return;
    }
    active.resize(start);
  }
};
} // namespace

void Parser::StatementContext::check_labels(Function &f) const {
  if (jumps.empty())
    return;
  Map<size_t> labels;
  for (auto [node, scope] : jumps)
    if (node->kind == N::Label && !labels.emplace(node->text, scope).second)
      fail(node->loc, "duplicate label '" + node->text + "'", "E.jump");
  for (auto [node, scope] : jumps) {
    if (node->kind != N::Goto)
      continue;
    auto label = labels.find(node->text);
    if (label == labels.end())
      fail(node->loc, "undefined label '" + node->text + "'", "E.jump");
    // A jump can leave a control-flow-limited statement, never enter one.
    while (scope && scope != label->second)
      scope = parent[scope - 1];
    if (scope != label->second)
      fail(node->loc, "jump enters a control-flow-limited statement",
           "E.jump.enter");
  }
  Transfers flow{discarded_arms};
  flow.walk(f.body);
  for (auto &jump : flow.gotos)
    flow.edge(jump.statement, jump.from, flow.labels.at(jump.statement->text),
              jump.emit);
  if (!flow.plan.edges.empty())
    f.jumps = std::make_shared<JumpPlan>(std::move(flow.plan));
}
} // namespace cf::front
