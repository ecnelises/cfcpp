#include "front/lower.hpp"
#include "front/parser.hpp"
#include <climits>
#include <limits>

namespace cf::front {
namespace {
constexpr uint64_t cookie_bytes = 16;
uint64_t max_count(Ty type) {
  return (std::numeric_limits<int64_t>::max() - cookie_bytes) / type->size();
}
} // namespace

// A new-expression keeps the number of elements, the repeated initializer,
// optional storage and any individually written initializers distinct.
Expr Parser::allocation(Loc loc, bool construct_at) {
  Expr placement = nullptr;
  bool nothrow = false;
  Ty type = nullptr;
  if (take("(")) {
    type = enclosed_type();
    if (!type) {
      auto arg = expression(2);
      if (arg->type && arg->type->plain->name == "std::nothrow_t")
        nothrow = true;
      else
        placement = convert(arg, ty.ptr(ty[K::Void]));
    }
    need(")");
  }
  if (!type) {
    if (take("(")) {
      type = type_id();
      need(")");
    } else {
      Spec spec;
      type = pointer_ops(specifiers(spec));
    }
  }
  if (type->incomplete() || type->ref())
    diagnostic(loc, "invalid allocated type", "E.new.type");
  if (type->object() && type->record->abstract)
    diagnostic(loc, "cannot allocate abstract class", "E.class.abstract");
  if (construct_at && !placement)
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
  Args children{count, nullptr, placement};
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
    if (known &&
        (known->bits > max_count(type) || known->bits < elements.size()))
      diagnostic(loc, "invalid array bound in new-expression", "E.new.bound");
    if (!known || known->bits != elements.size()) {
      if (braces || parens)
        children[1] = initialize(type, ctx.make(N::Init, loc), braces);
      else if (type->aggregate())
        children[1] = default_initialize(type, loc);
    }
    for (auto element : elements)
      children.push_back(initialize(type, element, braces));
  } else if (is("{") || is("("))
    children[1] = initializer(type, true);
  else if (type->aggregate())
    children[1] = default_initialize(type, loc);
  else if (type->is_const)
    diagnostic(loc, "uninitialized const object", "E.new.const");
  if (!placement && !nothrow && ctx.names.contains("std::bad_alloc"))
    ctx.exceptions = true;
  auto node = ctx.make(N::New, loc, ty.ptr(type), std::move(children),
                       construct_at ? "construct_at"
                       : placement  ? "placement"
                       : nothrow    ? "nothrow"
                                    : "");
  node->bits = array;
  return node;
}

Expr Parser::storage_operation(Loc loc, bool release) {
  need("(");
  if (release) {
    auto p = decay(expression(2));
    if (!p->type || !p->type->ptr() || p->type->elem->incomplete())
      diagnostic(loc, "deallocate requires storage for complete objects",
                 "E.delete.type");
    need(",");
    auto count = convert(expression(2), ty.size_type());
    need(")");
    return ctx.make(N::Delete, loc, ty[K::Void], {p, count}, "storage");
  }
  auto type = type_id();
  if (type->incomplete() || type->ref())
    diagnostic(loc, "invalid storage element type", "E.new.type");
  need(",");
  auto count = convert(expression(2), ty.size_type());
  need(")");
  ctx.exceptions |= ctx.names.contains("std::bad_alloc");
  auto allocation =
      ctx.make(N::New, loc, ty.ptr(type), {count, nullptr, nullptr}, "storage");
  allocation->bits = 1;
  return allocation;
}

Expr Parser::explicit_destructor(Expr operand, bool arrow, Loc loc) {
  auto p = arrow ? decay(operand) : address(operand, loc);
  if (!p->type || !p->type->ptr() || p->type->elem->incomplete())
    diagnostic(loc, "explicit destructor needs a complete type", "E.dtor.type");
  auto id = identifier();
  auto object = p->type->elem->plain;
  auto name = unqualified(object->name);
  auto t = lookup_type(id.text);
  if ((!t || t->plain != object) && name.substr(0, name.find('<')) != id.text)
    diagnostic(id.loc, "destructor name does not match object type",
               "E.dtor.type");
  need("(");
  need(")");
  require_destructor(object, id.loc);
  return ctx.make(N::Delete, loc, ty[K::Void], {p}, "destroy");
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
  const bool placement = e->arg(2) != nullptr;
  const bool nothrow = e->text == "nothrow";
  const bool cookie =
      !checked && !placement && !raw && array && needs_destruction(type);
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
    int fits =
        b.emit(ir::Le, ir::Bool, {count, b.literal(max_count(type), ir::U64)});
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
  if (placement) {
    storage = p = value(e->arg(2));
    if (checked) {
      string op =
          e->text == "construct_at" ? "__cf_construct_at$" : "__cf_placement$";
      p = external(op + hex_bytes(type->plain->name), ir::Ptr,
                   {p, n, b.literal(type->align(), ir::U64)});
    }
  } else {
    int bytes =
        cookie ? b.emit(ir::Add, ir::U64, {n, b.literal(cookie_bytes, ir::U64)})
               : n;
    string name = raw ? "__cf_allocate" : array ? "__cf_new_array" : "__cf_new";
    storage = external(checked ? name : "malloc", ir::Ptr, {bytes});
    ensure(cast(storage, ir::Ptr, ir::Bool), "std::bad_alloc");
    p = storage;
    if (cookie) {
      b.emit(ir::Store, ir::Void, {storage, count});
      p = offset(storage, cookie_bytes);
    }
  }
  auto repeated = e->arg(1);
  if (!raw && (repeated || listed)) {
    int completed = 0;
    if (array && (repeated || needs_destruction(type))) {
      completed = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {completed, b.literal(0, ir::U64)});
    }
    rollback.push_back({temps.size(), Allocation{storage, p, type, array,
                                                 placement, completed, n}});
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

void Lower::init_elements(int address, Ty type, int count, Expr repeated) {
  // Use a counted loop even for a large constant bound. During unwinding
  // the cursor identifies exactly the prefix of completed elements.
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
  init(element_address(*this, address, i, type), type, repeated);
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
  } else if (!allocation.placement)
    external(checked ? (allocation.array ? "__cf_delete_array" : "__cf_delete")
                     : "free",
             ir::Void, {allocation.storage});
}

int Lower::delete_expression(Expr e) {
  int p = value(e->arg());
  auto type = e->arg()->type->elem;
  if (e->text == "storage") {
    int count = value(e->arg(1));
    if (checked)
      return external("__cf_deallocate", ir::Void,
                      {p, count, b.literal(type->size(), ir::U64)});
    return external("free", ir::Void, {p});
  }
  bool explicit_call = e->text == "destroy";
  int end = b.label();
  if (!explicit_call) {
    int body = b.label();
    b.branch(cast(p, ir::Ptr, ir::Bool), body, end);
    b.mark(body);
  }
  int storage = p;
  if (e->bits) {
    if (needs_destruction(type)) {
      int count = 0;
      if (checked)
        count = external("__cf_array_size", ir::U64,
                         {p, b.literal(type->size(), ir::U64)});
      else {
        storage = offset(p, -int64_t(cookie_bytes));
        count = b.emit(ir::Load, ir::U64, {storage});
      }
      destroy_array(p, type, count);
    }
  } else if (type->object()) {
    if (type->record->virtual_destructor) {
      int table = b.emit(ir::Load, ir::Ptr, {p});
      int delta = b.emit(ir::Load, ir::I64, {table});
      storage = b.emit(ir::Add, ir::Ptr, {p, delta});
      int destructor = b.emit(ir::Load, ir::Ptr, {offset(table, 8)});
      b.emit(ir::Indirect, ir::Void, {destructor, storage});
    } else
      destroy(p, type);
  }
  if (explicit_call) {
    if (checked)
      external("__cf_object_end$" + hex_bytes(type->plain->name), ir::Void,
               {p, b.literal(type->size(), ir::U64)});
  } else
    external(checked ? (e->bits ? "__cf_delete_array" : "__cf_delete") : "free",
             ir::Void, {storage});
  // The deallocation function still runs when the destructor throws.
  if (ctx.exceptions && !destruction_of(type).no_throw)
    check_exception();
  b.mark(end);
  return 0;
}
} // namespace cf::front
