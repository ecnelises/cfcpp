#include "front/allocation.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"

namespace cf::front {
namespace {
Record *element_class(Ty type) {
  while (type->array())
    type = type->elem;
  return type->object() ? type->record : nullptr;
}
bool corresponding(const Function &allocate, const Function &deallocate) {
  if (allocate.params.size() != deallocate.params.size() ||
      allocate.variadic != deallocate.variadic)
    return false;
  for (size_t i = 1; i < allocate.params.size(); ++i)
    if (allocate.params[i]->type->plain != deallocate.params[i]->type->plain)
      return false;
  return true;
}
} // namespace

// [basic.stc.dynamic] The twelve global functions are visible even before
// any library header. Their types exist, but no standard-library names
// become visible until a declaration introduces them.
Ty allocation_alignment(TypeSystem &types) {
  for (auto &type : types.pool)
    if (type.k == K::Enum && type.name == "std::align_val_t")
      return &type;
  auto size = types.size_type();
  auto type =
      types.add({K::Enum, "std::align_val_t", size->size(), size->align()});
  type->elem = size;
  type->scoped = true;
  type->fixed_base = true;
  return type;
}

void declare_storage(Context &ctx) {
  if (ctx.overloads.contains("operator new"))
    return;
  auto &ty = ctx.types;
  auto alignment = allocation_alignment(ty);
  auto size = ty.size_type(), pointer = ty.ptr(ty[K::Void]);
  auto declare = [&](string name, Ty result, Types params) {
    auto &f = ctx.functions.emplace_back();
    f.loc = {"<implicit>", 1, 1};
    f.name = std::move(name);
    f.result = result;
    f.no_throw = result->k == K::Void;
    for (auto type : params)
      f.params.push_back(ctx.variable("", type, f.loc, Storage::Parameter));
    f.symbol = ctx.mangle(f);
    ctx.overloads[f.name].push_back(&f);
  };
  for (string suffix : {"", "[]"}) {
    auto allocate = "operator new" + suffix;
    declare(allocate, pointer, {size});
    declare(allocate, pointer, {size, alignment});
    auto release = "operator delete" + suffix;
    declare(release, ty[K::Void], {pointer});
    declare(release, ty[K::Void], {pointer, size});
    declare(release, ty[K::Void], {pointer, alignment});
    declare(release, ty[K::Void], {pointer, size, alignment});
  }
}

void Parser::check_storage_operator(const Function &method) {
  bool allocation = unqualified(method.name).starts_with("operator new");
  auto address = ty.ptr(ty[K::Void]);
  auto first = method.params.empty() ? nullptr : method.params[0]->type->plain;
  if (allocation) {
    if (method.result != address || first != ty.size_type())
      diagnostic(method.loc,
                 "operator new must return void* and take size_t first",
                 "E.new.signature");
    if (method.params[0]->has_initializer())
      diagnostic(method.loc, "allocation size cannot have a default argument",
                 "E.new.signature");
    return;
  }
  auto form = delete_form(&method, ty);
  if (form.destroying) {
    if (!method.owner || !form.usual ||
        unqualified(method.name) != "operator delete")
      diagnostic(method.loc,
                 "destroying delete must be a usual scalar member deallocation "
                 "function",
                 "E.delete.destroying");
    address = ty.ptr(method.owner->type);
  }
  if (method.result != ty[K::Void] || first != address)
    diagnostic(method.loc,
               "incorrect result or pointer parameter of operator delete",
               "E.delete.signature");
}

// [expr.new] Member lookup hides the entire global set. Only a failure to
// find a matching function retries with the opposite alignment convention.
Expr Parser::allocation_call(Ty type, Loc loc, bool array, bool global,
                             Args arguments, Variable *&bytes) {
  string name = array ? "operator new[]" : "operator new";
  auto record = global ? nullptr : element_class(type);
  auto scope = record ? member_owner(record, name, loc) : nullptr;
  if (scope)
    name = scope->name + "::" + name;
  if (!scope && arguments.empty() && !ctx.overloads.contains(name))
    return nullptr;
  bytes = ctx.variable(".allocation_size", ty.size_type(), loc, Storage::Local);
  auto amount = ctx.use(bytes, loc);
  amount->lvalue = false;
  arguments.insert(arguments.begin(), amount);
  bool extended = type->align() > 16;
  for (bool aligned : {extended, !extended}) {
    auto args = arguments;
    if (aligned) {
      args.insert(args.begin() + 1,
                  ctx.literal(loc, allocation_alignment(ty), type->align()));
    }
    auto candidates = functions(name, args, loc);
    auto selected = best_overload(candidates, args, nullptr);
    if (!selected && selected.error().kind == OverloadFailure::NoMatch)
      continue;
    auto op =
        selected ? *selected : resolve(candidates, args, nullptr, loc, name);
    return invoke(op, std::move(args), nullptr, loc);
  }
  if (!scope && arguments.size() == 1)
    return nullptr;
  diagnostic(loc, "no matching allocation function '" + name + "'",
             "E.new.overload");
}

Function *Parser::usual_deallocation(Ty type, const string &name, bool sized,
                                     bool cleanup) {
  Function *selected = nullptr;
  // [expr.delete] Prefer destroying delete, matching alignment, then
  // unsized class deallocation or sized global deallocation in that order.
  int best = -1;
  for (auto method : visible_functions(name)) {
    auto form = delete_form(method, ty);
    if (!form.usual || (cleanup && form.destroying) || !eligible(method))
      continue;
    int rank = 4 * form.destroying +
               2 * (form.aligned == (type->align() > 16)) +
               (form.sized == sized);
    if (rank > best) {
      best = rank;
      selected = method;
    }
  }
  return selected;
}

// Allocation and deletion must agree on the array prefix even when one
// is globally qualified or the allocation has placement arguments.
bool Parser::array_cookie(Ty type, Loc loc) {
  if (needs_destruction(type))
    return true;
  if (auto record = element_class(type))
    if (auto scope = member_owner(record, "operator delete[]", loc)) {
      auto release = usual_deallocation(
          type, scope->name + "::operator delete[]", false, false);
      return delete_form(release, ty).sized;
    }
  return false;
}

void Parser::select_virtual_deallocation(Record &r) {
  if (!r.virtual_destructor || r.abstract)
    return;
  // The Microsoft vfptr entry can be called by delete in a different
  // translation unit. The defining unit need not contain a new or delete
  // token, so the parser's lexical fast path may have skipped these.
  const auto &target = ctx.opt.target;
  bool scalar_slot = target.windows_x64() && target.abi == Target::MSVC;
  if (scalar_slot)
    declare_storage(ctx);
  r.deallocation = select_deallocation(r.type, r.loc, false, false);
  // A Microsoft caller can request ::delete through the same slot.
  // Resolve both operations while the defining scope is available.
  if (scalar_slot)
    r.global_deallocation =
        r.deallocation && r.deallocation->owner
            ? select_deallocation(r.type, r.loc, false, true)
            : r.deallocation;
  if (scalar_slot && !ctx.opt.source_run) {
    // Unlike scalar delete, the array form is not required to be
    // well-formed at a virtual destructor definition. Record the usual
    // candidates without diagnosing access or instantiating unused bodies.
    r.global_array_deallocation =
        usual_deallocation(r.type, "operator delete[]", true, false);
    try {
      auto scope = member_owner(&r, "operator delete[]", r.loc);
      r.array_deallocation =
          scope ? usual_deallocation(
                      r.type, scope->name + "::operator delete[]", false, false)
                : r.global_array_deallocation;
    } catch (const Error &e) {
      // An actual array new or delete still performs mandatory lookup.
      if (e.code != "E.class.ambiguous")
        throw;
    }
  }
  // Deletion through a base does not name the final overrider.
  // Keep its user-provided body available for dispatch. A synthesized
  // destructor has no independent body to emit here. Its subobject
  // destructors are requested by construction and destruction, not
  // merely by completing the class (e.g. a smart pointer to a forward
  // declaration in a class with out-of-line constructors).
  auto dtor = r.destructor.method;
  if (!r.destructor.deleted && dtor) {
    if (!dtor->defaulted_first()) {
      // An out-of-line definition will schedule itself when installed.
      // Selecting a deleting slot must not count as a source-level use.
      if (dtor->defined)
        schedule_member(dtor, r.loc);
    } else if (dtor->contracts)
      request_destruction(r, r.loc, true);
  }
}

Function *Parser::select_deallocation(Ty type, Loc loc, bool array, bool global,
                                      Expr allocation, bool cleanup) {
  string name = array ? "operator delete[]" : "operator delete";
  auto record = global ? nullptr : element_class(type);
  auto scope = record ? member_owner(record, name, loc) : nullptr;
  if (scope)
    name = scope->name + "::" + name;
  bool placement = allocation && placement_function(*allocation->fn);
  Function *selected = nullptr;
  if (placement) {
    // [expr.new] There must be exactly one matching parameter list.
    // Ranking the candidates by conversions would choose the wrong one.
    auto args = allocation->children;
    args[0] = ctx.literal(loc, ty.ptr(ty[K::Void]), 0);
    for (auto method : functions(name, args, loc)) {
      if (!corresponding(*allocation->fn, *method) || !eligible(method))
        continue;
      if (selected)
        return nullptr;
      selected = method;
    }
    if (delete_form(selected, ty).usual)
      diagnostic(loc,
                 "placement allocation matches a usual deallocation function",
                 "E.new.deallocation");
  } else {
    bool sized =
        !scope && !type->incomplete() && (!array || needs_destruction(type));
    selected = usual_deallocation(type, name, sized, cleanup);
    if (!selected && scope && !cleanup)
      diagnostic(loc, "no usual deallocation function in '" + scope->name + "'",
                 "E.delete.overload");
  }
  if (selected) {
    if (selected->is_deleted)
      diagnostic(loc, selected->deleted_diagnostic(name), "E.overload.deleted");
    require_access(*selected, loc, record);
    if (delete_form(selected, ty).destroying &&
        base_offset(record, selected->owner) < 0)
      diagnostic(loc,
                 "destroying delete requires an unambiguous accessible "
                 "base subobject",
                 "E.delete.destroying");
    if (!unevaluated)
      require_body(selected, loc);
  }
  return selected;
}
} // namespace cf::front
