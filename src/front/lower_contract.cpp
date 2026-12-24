#include "front/lower.hpp"

namespace cf::front {
// [expr.call] Place both sequences in the callee so that an indirect
// call and a direct call share the same checks and parameter objects.
void Lower::preconditions() {
  auto set = source->contracts;
  if (!set || ctx.opt.contracts == ContractMode::Ignore)
    return;
  for (size_t i = 0; i < set->parameters.size(); ++i)
    locals[set->parameters[i]] = locals.at(source->params[i]);
  if (set->self) {
    if (source->self)
      locals[set->self] = locals.at(source->self);
    else {
      // A defaulted function can lack a body-local this variable.
      int slot = locals[set->self] = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {slot, object});
    }
  }
  for (auto &c : set->list)
    if (c.assertion->bits == int(ContractKind::Pre))
      contract(c.assertion);
}

// [stmt.return] Destroy the remaining locals before the postconditions.
// A throw by the violation handler leaves the function, even for a
// return inside a try block. Keep the result on the rollback list until
// the postconditions and the parameter cleanup have completed.
void Lower::postconditions(int result) {
  auto set = source->contracts;
  if (source->dtor || !source->has_postconditions() ||
      ctx.opt.contracts == ContractMode::Ignore)
    return cleanup(0);

  cleanup(parameters_end);
  auto body = std::move(live);
  auto enclosing = std::move(handlers);
  live.assign(body.begin(), body.begin() + parameters_end);
  handlers.clear();
  auto type = source->result;
  int slot = type->ref() ? result : result_address;
  for (auto &c : set->list) {
    auto e = c.assertion;
    if (e->bits != int(ContractKind::Post))
      continue;
    if (e->var) {
      if (!slot) {
        slot = allocate(type);
        store(slot, result, type);
      }
      locals[e->var] = slot;
    }
    contract(e);
  }
  cleanup(0);
  live = std::move(body);
  handlers = std::move(enclosing);
}

// [class.dtor] The caller destroys the subobjects, so the destructor
// body cannot check its own postconditions on the return path. Provide
// a second entry point with the same linkage for the final sequence.
void Lower::destructor_post(Function &f) {
  source = &f;
  out.name = f.symbol + ".post";
  out.local = f.local;
  out.weak = f.weak;
  out.constant = f.constant;
  out.params.push_back(ir::Ptr);
  b.loc = f.loc;
  object = b.emit(ir::Arg, ir::Ptr, {}, 0);
  int slot = locals[f.contracts->self] = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, object});
  for (auto &c : f.contracts->list)
    if (c.assertion->bits == int(ContractKind::Post))
      contract(c.assertion);
  b.emit(ir::Ret);
}

void Lower::violation(Expr e, bool exception) {
  b.loc = e->loc;
  auto text = [&](const string &s) {
    auto name =
        ".Lcf.contract." + out.name + "." + to_string(module.data.size());
    module.data.push_back({name, s + '\0', 1, true, true});
    return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, name);
  };
  auto mode = ctx.opt.contracts;
  if (eval) {
    external("__cf_constexpr_error", ir::Void,
             {text(exception ? "exception evaluating contract predicate"
                             : "contract predicate evaluated to false")});
    b.emit(ir::Trap);
    return;
  }
  if (mode != ContractMode::QuickEnforce) {
    external("__cf_contract_dispatch", ir::Void,
             {b.literal(e->bits), b.literal(int(mode)),
              b.literal(exception ? 2 : 1), text(e->text), text(e->loc.file),
              text(source->name), b.literal(e->loc.line, ir::U32),
              b.literal(e->loc.column, ir::U32)});
    check_exception();
  }
  if (mode != ContractMode::Observe) {
    b.loc = e->loc;
    if (checked)
      external("__cf_contract_terminate", ir::Void, {});
    else if (!ctx.opt.freestanding && !ctx.opt.nostdlib)
      external("abort", ir::Void, {});
    b.emit(ir::Trap);
  }
}
} // namespace cf::front
