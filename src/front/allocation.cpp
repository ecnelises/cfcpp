#include "front/allocation.hpp"
#include "front/calling.hpp"
#include "front/dispatch.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"
#include "front/union.hpp"
#include <climits>
#include <limits>

namespace cf::front {
namespace {
uint64_t max_count(Ty type, int prefix) {
  return (std::numeric_limits<int64_t>::max() - prefix) / type->size();
}
} // namespace

ArrayCookie::Bounds ArrayCookie::read(Lower &code, int first) const {
  auto &b = code.b;
  int storage = code.offset(first, -int64_t(bytes));
  int count = b.emit(ir::Load, ir::U64, {storage});
  int stride = b.literal(element->size(), ir::U64);
  int payload = b.emit(ir::Mul, ir::U64, {count, stride});
  int size = b.emit(ir::Add, ir::U64, {payload, b.literal(bytes, ir::U64)});
  return {storage, count, size};
}

// A new-expression keeps the number of elements, the repeated initializer,
// optional storage and any individually written initializers distinct.
Expr Parser::allocation(Loc loc, bool construct_at, bool global) {
  Args arguments;
  Ty type = nullptr;
  if (take("(")) {
    type = enclosed_type();
    if (type)
      need(")");
    else {
      arguments = list(")");
      if (arguments.empty())
        diagnostic(loc, "empty placement argument list", "E.new.placement");
    }
  }
  if (!type) {
    if (take("(")) {
      type = type_id();
      need(")");
    } else {
      Spec spec;
      type = pointer_ops(specifiers(spec, SpecifierUse::Type, true));
    }
  }
  complete_class(type, loc);
  if (type->incomplete() || type->ref())
    diagnostic(loc, "invalid allocated type", "E.new.type");
  if (type->object() && type->record->abstract)
    diagnostic(loc, "cannot allocate abstract class", "E.class.abstract");
  if (construct_at && arguments.size() != 1)
    diagnostic(loc, "construct_at requires storage", "E.new.placement");

  bool array = take("[");
  Expr count = nullptr;
  if (array) {
    if (!is("]")) {
      auto length = expression();
      if (!length->type ||
          !(length->type->integral() || length->type->k == K::Enum))
        diagnostic(loc, "array bound is not integral", "E.new.bound");
      count = convert(length, ty.size_type());
    }
    need("]");
    vector<int> dimensions;
    while (take("[")) {
      auto n = constant(ctx, expression());
      if (n == 0 || n > INT_MAX)
        diagnostic(loc, "invalid inner dimension", "E.new.bound");
      dimensions.push_back(int(n));
      need("]");
    }
    for (auto it = dimensions.rbegin(); it != dimensions.rend(); ++it)
      type = ty.array(type, *it, loc);
  }
  Variable *bytes = nullptr;
  Expr call = nullptr, placement = nullptr;
  Function *release = nullptr;
  if (construct_at)
    placement = convert(arguments.front(), ty.ptr(ty[K::Void]));
  else {
    call =
        allocation_call(type, loc, array, global, std::move(arguments), bytes);
    release = select_deallocation(type, loc, array, global, call, true);
    if (call && non_allocating(*call->fn, ty)) {
      placement = call->arg(1);
      call = nullptr;
      release = nullptr;
    }
  }
  bool cookie = array && !placement && array_cookie(type, loc);
  Args children{count, nullptr, placement ? placement : call};
  if (array) {
    require_destructor(type, loc);
    bool braces = is("{"), parens = is("(");
    Args elements;
    if (braces)
      elements = braced()->children;
    else if (take("("))
      elements = list(")");
    if (!count) {
      if (elements.empty())
        diagnostic(loc, "cannot deduce array bound", "E.new.bound");
      children[0] = count = ctx.literal(loc, ty.size_type(), elements.size());
    }
    auto known = try_constant(ctx, count);
    int prefix = cookie ? ArrayCookie(ctx.opt.target, type).bytes : 0;
    if (known && (known->bits > max_count(type, prefix) ||
                  known->bits < elements.size()))
      diagnostic(loc, "invalid array bound in new-expression", "E.new.bound");
    if (!known || known->bits != elements.size()) {
      if (braces || parens)
        children[1] = initialize(type, ctx.make(N::Init, loc), braces);
      else
        children[1] = default_initialize(type, loc);
    }
    for (auto element : elements)
      children.push_back(initialize(type, element, braces));
  } else if (is("{") || is("("))
    children[1] = initializer(type, true);
  else
    children[1] = default_initialize(type, loc);
  bool nothrow = call && call->fn->no_throw;
  if (!placement && !nothrow && ctx.names.contains("std::bad_alloc"))
    ctx.exceptions = true;
  auto node = ctx.make(N::New, loc, ty.ptr(type), std::move(children),
                       construct_at ? "construct_at"
                       : placement  ? "placement"
                       : nothrow    ? "nothrow"
                                    : "");
  node->bits = array;
  node->array_cookie = cookie;
  node->fn = release;
  node->var = call ? bytes : nullptr;
  return node;
}

Expr Parser::storage_operation(Loc loc, bool release) {
  need("(");
  if (release) {
    auto p = decay(expression(2));
    if (p->type && p->type->ptr())
      complete_class(p->type->elem, loc);
    if (!p->type || !p->type->ptr() || p->type->elem->incomplete())
      diagnostic(loc, "deallocate requires storage for complete objects",
                 "E.delete.type");
    need(",");
    auto count = convert(expression(2), ty.size_type());
    need(")");
    auto release = ctx.make(N::Delete, loc, ty[K::Void], {p, count}, "storage");
    release->fn = select_deallocation(p->type->elem, loc, false, true);
    return release;
  }
  auto type = type_id();
  if (type->incomplete() || type->ref())
    diagnostic(loc, "invalid storage element type", "E.new.type");
  need(",");
  auto count = convert(expression(2), ty.size_type());
  need(")");
  ctx.exceptions |= ctx.names.contains("std::bad_alloc");
  Variable *bytes = nullptr;
  auto call = allocation_call(type, loc, false, true, {}, bytes);
  auto allocation =
      ctx.make(N::New, loc, ty.ptr(type), {count, nullptr, call}, "storage");
  allocation->var = call ? bytes : nullptr;
  allocation->bits = 1;
  return allocation;
}

Expr Parser::explicit_destructor(Expr operand, bool arrow, Loc loc,
                                 const MemberId *qualified) {
  if (arrow)
    operand = deref(arrow_pointer(operand, loc), loc);
  auto elem = operand->type;
  if (elem && elem->object())
    complete_class(elem, loc);
  if (!elem || elem->incomplete())
    diagnostic(loc, "explicit destructor needs a complete type", "E.dtor.type");
  auto object = elem->plain;
  auto qualifier = qualified ? qualified->destructor : nullptr;
  auto target = qualifier ? qualifier->plain : object;
  Loc where = peek().loc;
  Ty written = nullptr;
  bool splice_specifier = is("[:") ||
                          ((is("typename") || is("template")) && is("[:", 1)) ||
                          (is("typename") && is("template", 1) && is("[:", 2));
  // [expr.prim.id.qual] Only an unqualified destructor name may use
  // a computed-type-specifier.
  if (qualified && (is("decltype") || splice_specifier ||
                    (is("...", 1) && is("[", 2) && pack(peek().text))))
    diagnostic(where, "qualified destructor needs a type-name", "E.dtor.type");
  if (is("decltype"))
    written = decltype_specifier();
  else if (splice_specifier) {
    take("typename");
    take("template");
    written = splice_type();
  } else {
    auto id = identifier();
    if (is("...") && is("[", 1) && pack(id.text))
      id.text = pack_index(id.text, id.loc);
    if (destructor_name(target, object->object() ? object->record : nullptr, id,
                        qualified))
      written = target;
  }
  need("(");
  need(")");
  return destructor_call(operand, written, qualifier, loc, where);
}

// A semantic module has already bound the destructor type. Keep the
// receiver adjustment, access check and lifetime effects on one path.
Expr Parser::destructor_call(Expr operand, Ty written, Ty qualifier, Loc loc,
                             Loc where) {
  auto elem = operand->type;
  if (!elem || elem->incomplete())
    diagnostic(loc, "explicit destructor needs a complete type", "E.dtor.type");
  auto object = elem->plain;
  auto target = qualifier ? qualifier->plain : object;
  if (!written || written->ref() || written->plain != target ||
      (!target->object() && !target->scalar()))
    diagnostic(where, "destructor name does not match object type",
               "E.dtor.type");
  if (target != object) {
    if (!object->object() || !target->object())
      diagnostic(loc, "invalid destructor qualifier", "E.dtor.type");
    auto delta = base_offset(object->record, target->record);
    if (delta < 0)
      diagnostic(loc, "ambiguous or inaccessible base member",
                 "E.class.conversion");
    auto base = ty.qualify(target, elem->is_const, elem->is_volatile);
    operand = base_cast(operand, base, delta);
  }
  require_destructor(target, where);
  // A scalar prvalue has no storage to retire. A bit-field shares its
  // addressable unit with other fields, which must remain alive.
  if (target->scalar() &&
      (operand->bit_field() || (!operand->lvalue && !operand->xvalue)))
    return ctx.make(N::Cast, loc, ty[K::Void], {operand});
  auto p = ctx.make(N::Address, loc, ty.ptr(operand->type), {operand}, "&");
  return ctx.make(N::Delete, loc, ty[K::Void], {p},
                  qualifier ? "qualified-destroy" : "destroy");
}

namespace {
int element_address(Lower &l, int base, int index, Ty element) {
  auto &b = l.b;
  auto bytes =
      b.emit(ir::Mul, ir::U64, {index, b.literal(element->size(), ir::U64)});
  return b.emit(ir::Add, ir::Ptr, {base, l.cast(bytes, ir::U64, ir::I64)});
}
} // namespace

int Lower::new_expression(Expr e) {
  auto type = e->type->elem;
  const bool array = e->bits;
  const bool raw = e->text == "storage";
  auto allocating = e->var ? e->arg(2) : nullptr;
  const bool placement = !allocating && e->arg(2);
  const bool custom_placement =
      allocating && placement_function(*allocating->fn);
  const bool nothrow = e->text == "nothrow" || placement;
  ArrayCookie layout(ctx.opt.target, type);
  int prefix = e->array_cookie ? layout.bytes : 0;
  const bool cookie = !checked && e->array_cookie;
  auto listed = e->children.size() - 3;
  int count = array ? value(e->arg()) : b.literal(1, ir::U64);
  int result = 0, end = 0;
  if (nothrow) {
    result = b.alloc(8, 8);
    end = b.label();
    b.emit(ir::Store, ir::Void, {result, b.literal(0, ir::Ptr)});
  }
  auto ensure = [&](int valid, string name) {
    int success = b.label(), failed = nothrow ? end : b.label();
    b.branch(valid, success, failed);
    if (!nothrow) {
      b.mark(failed);
      if (ctx.exceptions && ctx.names.contains(name))
        throw_standard(name, e->loc);
      else
        b.emit(ir::Trap);
    }
    b.mark(success);
  };
  if (array) {
    int fits = b.emit(ir::Le, ir::Bool,
                      {count, b.literal(max_count(type, prefix), ir::U64)});
    if (listed) {
      auto enough =
          b.emit(ir::Ge, ir::Bool, {count, b.literal(listed, ir::U64)});
      fits = b.emit(ir::BitAnd, ir::Bool, {fits, enough});
    }
    ensure(fits, "std::bad_array_new_length");
  }
  int n = b.literal(type->size(), ir::U64);
  if (array)
    n = b.emit(ir::Mul, ir::U64, {n, count});
  int storage = 0, p = 0;
  int bytes = n;
  vector<int> arguments;
  if (placement) {
    storage = p = value(e->arg(2));
    if (checked) {
      string op =
          e->text == "construct_at" ? "__cf_construct_at$" : "__cf_placement$";
      p = external(op + describe_type(module, type), ir::Ptr,
                   {p, n, b.literal(type->align(), ir::U64),
                    b.literal(array, ir::Bool),
                    b.literal(type->is_const, ir::Bool),
                    b.literal(type->size(), ir::U64)});
    }
  } else {
    if (cookie)
      bytes = b.emit(ir::Add, ir::U64, {n, b.literal(prefix, ir::U64)});
    if (allocating && !eval) {
      int slot = locals[e->var] = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {slot, bytes});
      storage = call(allocating, 0, custom_placement ? &arguments : nullptr);
      if (custom_placement)
        arguments.front() = storage;
    } else {
      // Constant evaluation omits calls to replaceable global operators.
      // Keep the check on the executed edge, including in constexpr functions
      // whose allocating branch is never taken.
      if (eval && allocating) {
        if (!replaceable_allocation(*allocating->fn))
          external("__cf_nonconstant_allocation", ir::Void, {});
        else if (custom_placement)
          place(allocating->children.back());
      }
      string name = raw     ? "__cf_allocate"
                    : array ? "__cf_new_array"
                            : "__cf_new";
      storage = external(checked ? name : "malloc", ir::Ptr, {bytes});
    }
    ensure(cast(storage, ir::Ptr, ir::Bool), "std::bad_alloc");
    p = storage;
    if (cookie) {
      auto stored = count;
      if (layout.element != type) {
        auto width = b.literal(type->size() / layout.element->size(), ir::U64);
        stored = b.emit(ir::Mul, ir::U64, {count, width});
      }
      b.emit(ir::Store, ir::Void, {storage, stored});
      p = offset(storage, prefix);
    }
    if (eval && raw) {
      // allocator<T>::allocate creates the array before any of its
      // elements start their lifetimes. Preserve it across construct_at.
      external("__cf_array_object$" + similar_type_id(type), ir::Void,
               {p, n, b.literal(type->size(), ir::U64)});
    } else if (checked && raw) {
      b.loc = e->loc;
      p = external("__cf_allocator_start$" + describe_type(module, type),
                   ir::Ptr,
                   {p, count, b.literal(type->size(), ir::U64),
                    b.literal(type->align(), ir::U64)});
    } else if (checked && !raw) {
      b.loc = e->loc;
      p = external("__cf_new_object$" + describe_type(module, type), ir::Ptr,
                   {p, n, b.literal(type->align(), ir::U64),
                    b.literal(array, ir::Bool),
                    b.literal(type->is_const, ir::Bool),
                    b.literal(type->size(), ir::U64)});
    }
  }
  auto repeated = e->arg(1);
  if (!raw && (repeated || listed)) {
    int completed = 0;
    if (array && (repeated || needs_destruction(type))) {
      completed = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {completed, b.literal(0, ir::U64)});
    }
    rollback.push_back(
        {temps.size(),
         Allocation{storage, p, type, array, placement, completed, bytes, e->fn,
                    std::move(arguments), custom_placement && !eval}});
    for (size_t i = 0; i < listed; ++i) {
      init(offset(p, int64_t(i) * type->size()), type, e->arg(i + 3));
      if (completed)
        b.emit(ir::Store, ir::Void, {completed, b.literal(i + 1, ir::U64)});
    }
    if (repeated && array) {
      int top = b.label(), body = b.label(), done = b.label();
      b.mark(top);
      auto i = b.emit(ir::Load, ir::U64, {completed});
      b.branch(b.emit(ir::Lt, ir::Bool, {i, count}), body, done);
      b.mark(body);
      auto start = temps.size();
      init(element_address(*this, p, i, type), type, repeated);
      auto next = b.emit(ir::Add, ir::U64, {i, b.literal(1, ir::U64)});
      b.emit(ir::Store, ir::Void, {completed, next});
      finish_temps(start);
      b.jump(top);
      b.mark(done);
    } else if (repeated)
      init(p, type, repeated);
    rollback.pop_back();
  }
  if (nothrow) {
    b.emit(ir::Store, ir::Void, {result, p});
    b.mark(end);
    return b.emit(ir::Load, ir::Ptr, {result});
  }
  return p;
}

void Lower::init_elements(int address, Ty type, uint64_t count, Expr repeated,
                          Expr binding) {
  // Use a counted loop even for a large constant bound. During unwinding
  // the cursor identifies exactly the prefix of completed elements.
  int source = binding ? place(binding->arg()) : 0;
  int cursor = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {cursor, b.literal(0, ir::U64)});
  int top = b.label(), body = b.label(), done = b.label();
  b.mark(top);
  int i = b.emit(ir::Load, ir::U64, {cursor});
  b.branch(b.emit(ir::Lt, ir::Bool, {i, b.literal(count, ir::U64)}), body,
           done);
  b.mark(body);
  auto start = temps.size();
  rollback.push_back(
      {start, Allocation{0, address, type, true, false, cursor, 0}});
  if (binding)
    locals[binding->var] = element_address(*this, source, i, type);
  init(element_address(*this, address, i, type), type, repeated);
  if (binding)
    locals.erase(binding->var);
  b.emit(ir::Store, ir::Void,
         {cursor, b.emit(ir::Add, ir::U64, {i, b.literal(1, ir::U64)})});
  finish_temps(start);
  rollback.pop_back();
  b.jump(top);
  b.mark(done);
}
void Lower::destroy_array(int address, Ty type, int count) {
  int pending = begin_destruction(type);
  int cursor = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {cursor, count});
  auto top = b.label(), body = b.label(), done = b.label();
  b.mark(top);
  auto n = b.emit(ir::Load, ir::U64, {cursor});
  b.branch(cast(n, ir::U64, ir::Bool), body, done);
  b.mark(body);
  auto last = b.emit(ir::Sub, ir::U64, {n, b.literal(1, ir::U64)});
  b.emit(ir::Store, ir::Void, {cursor, last});
  destroy_parts(element_address(*this, address, last, type), type, pending);
  b.jump(top);
  b.mark(done);
  finish_destruction(pending);
}

void Lower::discard_allocation(const Allocation &allocation) {
  if (allocation.array && allocation.constructed &&
      needs_destruction(allocation.type)) {
    auto n = b.emit(ir::Load, ir::U64, {allocation.constructed});
    destroy_array(allocation.address, allocation.type, n);
  }
  if (!allocation.storage)
    return;
  if (allocation.placement && checked) {
    // A constructor that exits by throwing did not establish a live
    // object. Its caller still owns the storage and may try again.
    external("__cf_object_end$" + hex_bytes(allocation.type->plain->name),
             ir::Void, {allocation.address, allocation.bytes});
  } else if (!allocation.placement) {
    if (checked)
      external("__cf_abort_new", ir::Void,
               {allocation.address, allocation.bytes});
    if (allocation.custom_placement) {
      if (allocation.deallocate)
        external(allocation.deallocate->symbol, ir::Void, allocation.arguments);
    } else if (allocation.deallocate || eval)
      release_storage(allocation.deallocate, allocation.storage,
                      allocation.type, allocation.bytes, allocation.array);
  }
}

void Lower::release_storage(Function *function, int storage, Ty type, int bytes,
                            bool array) {
  if (!function || eval) {
    if (eval && function && function->owner)
      external("__cf_nonconstant_allocation", ir::Void, {});
    external(checked ? (array ? "__cf_delete_array" : "__cf_delete") : "free",
             ir::Void, {storage});
    return;
  }
  auto form = delete_form(function, ctx.types);
  vector<int> args{storage};
  if (form.destroying) {
    // [expr.delete] A destroying delete takes its declaring class pointer,
    // even when inherited by a larger object. Only the address is adjusted.
    if (function->owner != type->record) {
      int delta = type->record->offset_to(function->owner, false);
      args.front() =
          subobject_address(storage, type->record, delta, function->owner);
    }
    auto tag = function->params[1]->type;
    auto pt = CallingConvention{module.target}.parameter(tag);
    if (pt != ir::Ptr)
      args.push_back(b.literal(0, pt));
    else {
      int value = allocate(tag);
      if (checked)
        b.emit(ir::Store, ir::Void, {value, b.literal(0, ir::U8)});
      args.push_back(value);
    }
  }
  if (form.sized)
    args.push_back(bytes);
  if (form.aligned)
    args.push_back(b.literal(type->align(), ir::U64));
  external(function->symbol, ir::Void, std::move(args));
}

int Lower::delete_expression(Expr e) {
  int p = value(e->arg());
  auto type = e->arg()->type->elem;
  if (e->text == "storage") {
    int count = value(e->arg(1));
    auto stride = b.literal(type->size(), ir::U64);
    if (eval)
      return external("__cf_deallocate", ir::Void, {p, count, stride});
    if (checked)
      external("__cf_allocator_end$" + hex_bytes(type->plain->name), ir::Void,
               {p, count, stride});
    release_storage(e->fn, p, type, b.emit(ir::Mul, ir::U64, {count, stride}),
                    false);
    return 0;
  }
  bool qualified_call = e->text == "qualified-destroy";
  bool explicit_call = qualified_call || e->text == "destroy";
  bool array = e->bits;
  bool dynamic = !array && !qualified_call && type->object() &&
                 type->record->virtual_destructor;
  auto form = delete_form(e->fn, ctx.types);
  int end = b.label();
  if (!explicit_call) {
    int body = b.label();
    b.branch(cast(p, ir::Ptr, ir::Bool), body, end);
    b.mark(body);
  }
  int storage = p;
  int bytes = b.literal(type->size(), ir::U64);
  int table = 0;
  DispatchLayout dispatch{ctx};
  auto invoke_deleting = [&](Ty object, VirtualLocation slot, int flags) {
    // The caller may only rely on the public vfptr and vbtable. The
    // provider owns any construction tables used while destroying bases.
    int receiver = subobject_address(p, object->record, slot.offset);
    int vfptr = b.emit(ir::Load, ir::Ptr, {packed(receiver, object->align())});
    int entry = b.emit(ir::Load, ir::Ptr,
                       {offset(vfptr, dispatch.function(slot.index))});
    b.emit(ir::Indirect, ir::Ptr, {entry, receiver, b.literal(flags, ir::U32)});
    if (ctx.exceptions && !destruction_of(object).no_throw)
      check_exception();
  };
  if (dynamic) {
    auto slot = dispatch.deleting_slot(*type->record, eval);
    if (slot.index >= 0) {
      invoke_deleting(type, slot,
                      explicit_call         ? 0
                      : e->text == "global" ? 5
                                            : 1);
      b.mark(end);
      return 0;
    }
    int receiver =
        subobject_address(p, type->record, type->record->tables.front().offset);
    table = b.emit(ir::Load, ir::Ptr, {packed(receiver, type->align())});
    storage = virtual_address(receiver, table);
  }
  if (checked && !explicit_call) {
    b.loc = e->loc;
    bytes =
        external("__cf_delete_object$" + hex_bytes(type->plain->name), ir::U64,
                 {storage, b.literal(array, ir::Bool),
                  b.literal(dynamic || form.destroying, ir::Bool)});
  }
  if (array) {
    if (e->array_cookie || form.sized) {
      int count = 0;
      Ty element = type;
      if (checked) {
        auto stride = b.literal(type->size(), ir::U64);
        count = b.emit(ir::Div, ir::U64, {bytes, stride});
      } else {
        ArrayCookie layout(ctx.opt.target, type);
        element = layout.element;
        auto bounds = layout.read(*this, p);
        storage = bounds.storage;
        count = bounds.count;
        bytes = bounds.size;
      }
      if (needs_destruction(element)) {
        auto slot = element->object() && element->record->virtual_destructor
                        ? dispatch.deleting_slot(*element->record, eval)
                        : VirtualLocation{};
        if (slot.index < 0) {
          destroy_array(p, element, count);
        } else {
          // The vector deleting entry expects the first leaf element,
          // adjusted to the base owning the destructor. An empty array
          // has a cookie but no object from which to fetch a vfptr.
          int nonempty = b.label(), empty = b.label();
          b.branch(cast(count, ir::U64, ir::Bool), nonempty, empty);
          b.mark(nonempty);
          invoke_deleting(element, slot, e->text == "global" ? 7 : 3);
          b.jump(end);
          b.mark(empty);
        }
      }
    }
  } else if (dynamic) {
    // The complete-object destructor knows the dynamic size and any class
    // delete operator. A zero result means the thunk released storage too.
    int destructor = b.emit(ir::Load, ir::Ptr,
                            {offset(table, DispatchLayout{ctx}.header() + 8)});
    auto use_class = b.literal(!explicit_call && e->text != "global", ir::Bool);
    bytes = b.emit(ir::Indirect, ir::U64, {destructor, storage, use_class});
  } else if (type->object() && !form.destroying)
    destroy(p, type);
  if (explicit_call) {
    if (checked)
      external("__cf_object_end$" + hex_bytes(type->plain->name), ir::Void,
               {p, b.literal(type->size(), ir::U64)});
  } else {
    int done = 0;
    if (dynamic) {
      int release = b.label();
      done = b.label();
      b.branch(cast(bytes, ir::U64, ir::Bool), release, done);
      b.mark(release);
    }
    b.loc = e->loc;
    if (checked && !form.destroying)
      external("__cf_retire", ir::Void, {storage, bytes});
    release_storage(e->fn, storage, type, bytes, array);
    if (dynamic)
      b.mark(done);
  }
  // The deallocation function still runs when the destructor throws.
  if (ctx.exceptions && !destruction_of(type).no_throw)
    check_exception();
  b.mark(end);
  return 0;
}
} // namespace cf::front
