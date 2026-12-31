#include "front/parser.hpp"

namespace cf::front {
Expr Parser::source_location(Ty type, const Loc &loc, string function) {
  auto &fields = type->record->fields;
  if (fields.size() != 4 || !fields[0]->type->integral() ||
      !fields[1]->type->integral() || !fields[2]->type->ptr() ||
      !fields[3]->type->ptr())
    diagnostic(loc, "invalid source location layout", "E.builtin.signature");
  auto text = [&](string bytes) {
    Quoted q;
    q.bytes = std::move(bytes);
    return decay(ctx.string_node({Kind::String, "", loc}, q));
  };
  return ctx.make(N::Init, loc, type,
                  {ctx.literal(loc, fields[0]->type, loc.line),
                   ctx.literal(loc, fields[1]->type, loc.column),
                   text(loc.file), text(std::move(function))},
                  "source_location");
}

// [support.srcloc.cons] Keep lookup, overload resolution, and all other
// declaration-site bindings. Only paths leading to current() need a copy.
// Sharing the original default between two callers must not share a site.
Expr Parser::default_at(Expr init, const Loc &loc, string_view function) {
  if (!unevaluated && !ctx.default_body_uses.empty()) {
    auto found = ctx.default_body_uses.find(init);
    if (found != ctx.default_body_uses.end())
      for (auto &[method, use] : found->second)
        require_body(method, use);
  }
  if (!init || !loc || !ctx.names.contains("std::source_location"))
    return init;
  std::unordered_map<Expr, Expr> seen;
  auto rebind = [&](auto &&visit, Expr expr) -> Expr {
    if (!expr)
      return nullptr;
    if (auto it = seen.find(expr); it != seen.end())
      return it->second;
    Expr result = expr;
    if (expr->kind == N::Init && expr->text == "source_location")
      result = source_location(expr->type, loc, unqualified(function));
    else {
      for (size_t i = 0; i < expr->children.size(); ++i) {
        auto old = expr->arg(i);
        auto next = visit(visit, old);
        if (next == old)
          continue;
        if (result == expr)
          result = &ctx.nodes.emplace_back(*expr);
        result->children[i] = next;
      }
    }
    if (result != expr && !ctx.used_defaults.empty()) {
      auto it = ctx.used_defaults.find(expr);
      if (it != ctx.used_defaults.end())
        ctx.used_defaults.emplace(result, it->second);
    }
    if (result != expr && !ctx.used_template_defaults.empty()) {
      auto it = ctx.used_template_defaults.find(expr);
      if (it != ctx.used_template_defaults.end())
        ctx.used_template_defaults.emplace(result, it->second);
    }
    if (result != expr && !ctx.used_transfers.empty()) {
      auto it = ctx.used_transfers.find(expr);
      if (it != ctx.used_transfers.end())
        ctx.used_transfers.emplace(result, it->second);
    }
    if (result != expr && !ctx.transfer_calls.empty()) {
      auto it = ctx.transfer_calls.find(expr);
      if (it != ctx.transfer_calls.end())
        ctx.transfer_calls.emplace(result, it->second);
    }
    seen.emplace(expr, result);
    return result;
  };
  return rebind(rebind, init);
}
} // namespace cf::front
