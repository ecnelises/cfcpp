#include "front/parser.hpp"

namespace cf::front {
Expr Parser::throw_expression(Loc loc) {
  ctx.exceptions = true;
  auto result = ctx.make(N::Throw, loc, ty[K::Void]);
  if (!is(";") && !is(":") && !is(",") && !is(")") && !is("]") && !is("}")) {
    auto operand = expression(2);
    if (ctx.opt.dialect.year >= 23)
      operand = move_operand(operand, true);
    operand = decay(operand);
    auto type = operand->type->plain;
    // [except.throw] A pointer exception also requires the immediate
    // pointee to be complete, even when it has only appeared in aliases.
    complete_class(type->ptr() ? type->elem : type, loc);
    if (type->incomplete() || (type->object() && type->record->abstract) ||
        (type->ptr() && type->elem->k != K::Void && type->elem->k != K::Fn &&
         type->elem->incomplete()))
      diagnostic(loc, "invalid exception object type '" + type->name + "'",
                 "E.throw.type");
    if (type->object()) {
      if (operand->lvalue || operand->xvalue)
        operand = initialize_result(type, operand, true);
      // [except.throw] The exception must also be copyable as an
      // lvalue, even when a prvalue initializes it directly. N5050
      // requires a const source and an unrelated access context.
      bool unrelated = ctx.opt.dialect.year >= 26;
      auto copy =
          implicit_transfer(type, false, unrelated || operand->type->is_const);
      if (copy.deleted)
        diagnostic(loc, "exception object cannot be copied from an lvalue",
                   "E.copy.deleted");
      if (copy.selected) {
        if (unrelated) {
          Parser probe(ctx, {});
          probe.unrelated_access = true;
          probe.require_access(*copy.selected, loc);
        } else
          require_access(*copy.selected, loc);
      }
      if (unrelated && !unevaluated && !copy.trivial)
        require_transfer_parts(type, false, copy, loc, result);
    }
    require_destructor(type, loc);
    type->needs_info = true;
    result->children.push_back(operand);
  }
  return result;
}
Expr Parser::try_block(Loc function_try) {
  ctx.exceptions = true;
  bool function = bool(function_try);
  auto loc = function ? function_try : need("try").loc;
  auto outer = try_scope;
  try_scope = scopes.size();
  // Function parameters enclose both the protected body and each
  // handler. Locals in the protected body must not leak into a handler.
  push();
  scopes.back().substatement = function;
  auto attempt = ctx.make(N::Try, loc, nullptr, {compound(false)});
  if (function)
    attempt->text = "function";
  leave();
  try_scope = outer;
  do {
    auto at = need("catch").loc;
    need("(");
    push();
    scopes.back().substatement = function;
    auto handler = ctx.make(N::Handler, at);
    bool any = take("...");
    if (!any) {
      Spec spec;
      attributes(&spec.attrs);
      spec.attrs.check(DeclTarget::Automatic);
      auto base = specifiers(spec);
      if (spec.aligned)
        diagnostic(at, "alignas cannot apply to an exception declaration",
                   "E.align.target");
      auto decl = declarator(base, true);
      auto t = decl.type;
      if (t->array() || t->k == K::Fn)
        t = ty.decay(t);
      auto type = t->ref() ? t->elem : t;
      complete_class(type->ptr() ? type->elem : type, at);
      if (t->k == K::RRef || type->incomplete() ||
          (type->object() && !t->ref() && type->record->abstract) ||
          (type->ptr() && type->elem->k != K::Void && type->elem->k != K::Fn &&
           type->elem->incomplete()))
        diagnostic(at, "invalid exception handler type '" + t->name + "'",
                   "E.catch.type");
      require_destructor(t, at);
      auto v = ctx.variable(decl.name, t, at, Storage::Local);
      v->indeterminate = spec.attrs.indeterminate || decl.attrs.indeterminate;
      if (!decl.name.empty())
        declare(v);
      handler->var = v;
      Quoted q;
      q.bytes = type->plain->name;
      handler->children.push_back(ctx.string_node({Kind::String, "", at}, q));
      if (t->object()) {
        // [except.handle] The matched object (or its base subobject)
        // supplies an lvalue for copy-initialization. Bind the address
        // only after runtime matching succeeds.
        auto source = ctx.make(N::Unresolved, at, t->plain);
        source->lvalue = true;
        handler->children.push_back(source);
        handler->children.push_back(initialize(t, source));
      }
    }
    need(")");
    ++handler_depth;
    bool saved = constructor_handler;
    constructor_handler |= function && fn->ctor;
    auto body = compound(false);
    constructor_handler = saved;
    if (function && (fn->ctor || fn->dtor)) {
      // [except.handle] Reaching the end rethrows the current exception.
      // A return from a destructor handler bypasses this operation.
      auto rethrow = ctx.make(N::Throw, at, ty[K::Void]);
      body = ctx.make(N::Block, at, nullptr, {body, rethrow});
    }
    handler->children.insert(handler->children.begin(), body);
    --handler_depth;
    attempt->children.push_back(handler);
    leave();
    if (any && is("catch"))
      diagnostic(at, "a catch-all must be the last handler", "E.catch.order");
  } while (is("catch"));
  return attempt;
}
} // namespace cf::front
