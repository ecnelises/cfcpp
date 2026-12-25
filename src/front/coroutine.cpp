#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
// Form the promise specialization on first encountering a coroutine keyword.
// Parsing a nested lambda or a separately instantiated function sets fn to
// that definition, so it cannot turn its enclosing function into a coroutine.
Coroutine &Parser::start_coroutine(Loc loc) {
  if (in_contract)
    diagnostic(loc, "suspension in a contract predicate", "E.contract.suspend");
  if (!fn || unevaluated || fn->ctor || fn->dtor || fn->name == "main" ||
      fn->variadic || fn->constant || fn->immediate || fn->return_pattern)
    diagnostic(loc, "invalid coroutine context or function declaration",
               "E.coroutine.context");
  if (fn->ordinary_return)
    diagnostic(loc, "return in a coroutine", "E.coroutine.return");
  if (fn->coroutine)
    return *fn->coroutine;
  // Use the ordinary class template machinery, including user specializations
  // of coroutine_traits. A local name stands for each exact parameter type.
  auto specialize_type = [&](string name, const Types &types) {
    if (!ctx.generic.contains("std::" + name))
      diagnostic(loc, "std::" + name + " is unavailable, include <coroutine>",
                 "E.coroutine.traits");
    Tokens args{{Kind::Punct, "<", loc}};
    for (size_t i = 0; i < types.size(); ++i) {
      if (i)
        args.push_back({Kind::Punct, ",", loc});
      args.push_back({Kind::Id, "__cf_type" + to_string(i), loc});
    }
    args.push_back({Kind::Punct, ">", loc});
    Parser instance(ctx, std::move(args));
    instance.template_depth = template_depth;
    for (size_t i = 0; i < types.size(); ++i)
      instance.scopes.back().names["__cf_type" + to_string(i)] = types[i];
    return instance.template_type("::std::" + name, loc);
  };
  Types params{fn->result};
  if (fn->implicit_object())
    params.push_back(
        ty.ref(fn->self->type->elem, fn->ref_qualifier == K::RRef));
  for (auto v : fn->params)
    params.push_back(v->type);
  auto traits = specialize_type("coroutine_traits", params);
  auto found = traits->object()
                   ? member_owner(traits->record, "promise_type", loc)
                   : nullptr;
  Ty promise =
      found ? lookup_type("::" + found->name + "::promise_type") : nullptr;
  // A traits specialization can name a nested class without instantiating
  // its definition. Forming the coroutine frame now requires its layout.
  complete_class(promise, loc);
  if (!promise || !promise->object() || promise->incomplete())
    diagnostic(loc,
               "coroutine_traits must provide a complete class promise_type",
               "E.coroutine.promise");
  auto handle = specialize_type("coroutine_handle", {promise});
  bool has_void = member_owner(promise->record, "return_void", loc);
  if (has_void && member_owner(promise->record, "return_value", loc))
    diagnostic(loc, "promise declares both return_value and return_void",
               "E.coroutine.protocol");
  require_destructor(promise, loc);
  auto &info = fn->coroutine.emplace();
  info.promise = ctx.variable(".promise", promise, loc, Storage::Local);
  info.handle = ctx.variable(".handle", handle, loc, Storage::Local);
  info.return_void = has_void;
  return info;
}

Expr Parser::coroutine_call(string name, Args args, Loc loc) {
  auto p = ctx.use(fn->coroutine->promise, loc);
  return call(member(p, std::move(name), loc, false, false), std::move(args),
              loc);
}

Expr Parser::await_expression(Expr operand, Loc loc, string origin) {
  auto &info = *fn->coroutine;
  if (origin == "explicit" &&
      member_owner(info.promise->type->record, "await_transform", loc))
    operand = coroutine_call("await_transform", {operand}, loc);
  if (!operand->type)
    diagnostic(loc, "unresolved operand of co_await", "E.coroutine.await");
  // [expr.await] A failed search for a viable operator co_await leaves
  // the operand itself as the awaiter.
  if (operand->type->object() || operand->type->k == K::Enum) {
    auto type = operand->type;
    string op = "operator co_await";
    Expr converted = nullptr;
    if (type->object()) {
      complete_class(type, loc);
      auto r = member_owner(type->record, op, loc);
      if (r) {
        auto methods =
            functions(r->name + "::" + op, {}, loc, nullptr, nullptr, operand);
        auto best = best_overload(methods, {}, operand);
        if (best)
          converted = invoke(*best, {}, operand, loc);
        else if (best.error().kind != OverloadFailure::NoMatch)
          resolve(methods, {}, operand, loc, op);
      }
    }
    auto free = free_operators(op, {operand}, loc);
    auto selected = best_overload(free, {operand}, nullptr);
    if (selected) {
      if (converted)
        diagnostic(loc, "ambiguous operator co_await", "E.coroutine.await");
      converted = invoke(*selected, {operand}, nullptr, loc);
    } else if (selected.error().kind != OverloadFailure::NoMatch)
      resolve(free, {operand}, nullptr, loc, op);
    if (converted) {
      operand = converted;
      complete_class(operand->type, loc);
    }
  }
  if (!operand->type->object() || operand->type->incomplete())
    diagnostic(loc, "awaiter must be a complete class", "E.coroutine.await");
  require_destructor(operand->type, loc);
  // All three calls use the very same materialized object as an lvalue.
  auto awaiter = ctx.variable(".awaiter", operand->type, loc, Storage::Local);
  auto method = [&](string name, Args args) {
    auto object = ctx.use(awaiter, loc);
    return call(member(object, std::move(name), loc, false, false),
                std::move(args), loc);
  };
  auto ready = boolean(method("await_ready", {}));
  auto handle = ctx.use(info.handle, loc);
  handle->lvalue = false;
  auto suspend = method("await_suspend", {handle});
  auto type = suspend->type;
  bool transfer =
      type->object() && type->plain->name.starts_with("std::coroutine_handle<");
  if (suspend->lvalue || suspend->xvalue ||
      (type->k != K::Bool && type->k != K::Void && !transfer))
    diagnostic(
        loc,
        "await_suspend must return void, bool, or a coroutine_handle by value",
        "E.coroutine.suspend");
  auto resume = method("await_resume", {});
  if (origin == "final" && (can_throw(operand) || can_throw(ready) ||
                            can_throw(suspend) || can_throw(resume)))
    diagnostic(loc, "final await expression must not be potentially throwing",
               "E.coroutine.final");
  if (transfer)
    suspend = call(member(suspend, "address", loc, false, false), {}, loc);
  auto e = ctx.make(N::Await, loc, resume->type,
                    {operand, ready, suspend, resume}, std::move(origin));
  e->var = awaiter;
  e->lvalue = resume->lvalue;
  e->xvalue = resume->xvalue;
  return e;
}

Expr Parser::coroutine_return(Expr operand, Loc loc) {
  Args steps;
  bool value = operand && (!operand->type || operand->type->k != K::Void);
  if (operand && !value)
    steps.push_back(operand);
  auto complete = [&] {
    if (!value)
      return coroutine_call("return_void", {}, loc);
    auto moved = move_operand(operand);
    try {
      return coroutine_call("return_value", {moved}, loc);
    } catch (const Error &e) {
      if (ctx.opt.dialect.year >= 23 || moved == operand || !e.notes.empty() ||
          (e.code != "E.overload.none" && e.code != "E.overload.ambiguous"))
        throw;
      return coroutine_call("return_value", {operand}, loc);
    }
  };
  auto result = complete();
  if (result->type->k != K::Void)
    diagnostic(loc, "promise return operation must return void",
               "E.coroutine.protocol");
  steps.push_back(result);
  return ctx.make(N::CoReturn, loc, nullptr, std::move(steps));
}

// [dcl.fct.def.coroutine] Class allocation may take references to the
// original arguments. The promise constructor instead sees their copies.
void Parser::coroutine_allocation(Coroutine &info, const Args &parameters,
                                  Loc loc) {
  auto promise = info.promise->type->record;
  auto size = ty.size_type();
  auto address = ty.ptr(ty[K::Void]);
  if (auto scope = member_owner(
          promise, "get_return_object_on_allocation_failure", loc)) {
    auto name = scope->name + "::get_return_object_on_allocation_failure";
    auto function = resolve(functions(name, {}, loc), {}, nullptr, loc, name);
    auto result = invoke(function, {}, nullptr, loc);
    if (fn->result->k != K::Void)
      result = initialize(fn->result, result);
    else if (result->type->k != K::Void)
      diagnostic(loc, "allocation failure result must have type void",
                 "E.coroutine.allocation");
    info.failure = ctx.make(N::Return, loc, nullptr, {result});
  }
  auto scope = member_owner(promise, "operator new", loc);
  string name = scope ? scope->name + "::operator new" : "operator new";
  auto bytes = info.frame_size =
      ctx.variable(".frame_size", size, loc, Storage::Local);
  auto size_value = ctx.use(bytes, loc);
  size_value->lvalue = false;
  Args args{size_value};
  if (scope)
    args.insert(args.end(), parameters.begin(), parameters.end());
  else if (info.failure && ctx.globals.contains("std::nothrow"))
    args.push_back(ctx.use(ctx.globals.at("std::nothrow"), loc));
  auto candidates = functions(name, args, loc);
  auto allocation = best_overload(candidates, args, nullptr);
  if (scope && args.size() > 1 && !allocation &&
      allocation.error().kind == OverloadFailure::NoMatch) {
    args.resize(1);
    candidates = functions(name, args, loc);
    allocation = best_overload(candidates, args, nullptr);
  }
  if (allocation && (scope || !info.failure || args.size() == 2)) {
    auto selected = *allocation;
    if (selected->result != address || selected->params.empty() ||
        selected->params.front()->type != size)
      diagnostic(loc, "invalid allocation function signature",
                 "E.coroutine.allocation");
    if (info.failure && !selected->no_throw)
      diagnostic(
          loc,
          "allocation failure hook requires a non-throwing allocation function",
          "E.coroutine.allocation");
    info.allocate = invoke(selected, std::move(args), nullptr, loc);
  } else if (!allocation &&
             (scope || allocation.error().kind != OverloadFailure::NoMatch))
    diagnostic(loc, "no usable coroutine allocation function",
               "E.coroutine.allocation");

  scope = member_owner(promise, "operator delete", loc);
  name = scope ? scope->name + "::operator delete" : "operator delete";
  auto ptr = ctx.literal(loc, address, 0);
  auto deallocations = functions(name, {ptr, size_value}, loc);
  for (auto method : deallocations) {
    auto &params = method->params;
    if (method->result->k != K::Void || method->variadic || params.empty() ||
        params.front()->type != address)
      continue;
    if ((params.size() == 1 && !info.deallocate) ||
        (params.size() == 2 && params.back()->type == size))
      info.deallocate = method;
  }
  if (auto method = info.deallocate) {
    if (method->is_deleted)
      diagnostic(loc, "coroutine deallocation function is deleted",
                 "E.coroutine.allocation");
    require_access(*method, loc, promise);
    require_body(method, loc);
  } else if (scope)
    diagnostic(loc, "no usual coroutine deallocation function",
               "E.coroutine.allocation");
}

void Parser::complete_coroutine(Function *f) {
  auto &info = *f->coroutine;
  auto loc = info.promise->loc;
  auto type = info.promise->type;
  Args copies;
  if (f->implicit_object())
    copies.push_back(deref(ctx.use(self, loc), loc));
  for (auto param : f->params) {
    if (param->type->object()) {
      prepare_transfer(param->type, false, true, param->type->is_const, loc,
                       f->body);
      require_destructor(param->type, loc);
    }
    copies.push_back(ctx.use(param, loc));
  }
  coroutine_allocation(info, copies, loc);
  auto name = type->record->name;
  auto constructors = functions(name + "::" + unqualified(name), copies, loc);
  auto selected = best_overload(constructors, copies, nullptr);
  if (selected)
    info.promise->init = invoke(*selected, copies, nullptr, loc);
  else if (selected.error().kind == OverloadFailure::NoMatch)
    info.promise->init = default_initialize(type, loc);
  else
    resolve(constructors, copies, nullptr, loc, name);
  auto declaration = ctx.make(N::Decl, loc, nullptr, {info.promise->init});
  declaration->var = info.promise;
  info.result = coroutine_call("get_return_object", {}, loc);
  if (f->result->k != K::Void)
    info.result = initialize(f->result, info.result);
  else if (info.result->type->k != K::Void)
    diagnostic(loc, "void coroutine requires a void return object",
               "E.coroutine.protocol");
  info.initial = await_expression(coroutine_call("initial_suspend", {}, loc),
                                  loc, "initial");
  info.body = f->body;
  info.unhandled = coroutine_call("unhandled_exception", {}, loc);
  info.final =
      await_expression(coroutine_call("final_suspend", {}, loc), loc, "final");
  info.fallthrough =
      info.return_void ? coroutine_return(nullptr, loc) : empty(loc);
  f->body = ctx.make(N::Coroutine, loc, nullptr,
                     {info.allocate, info.failure, declaration, info.result,
                      info.initial, info.body, info.unhandled, info.final,
                      info.fallthrough});
}
} // namespace cf::front
