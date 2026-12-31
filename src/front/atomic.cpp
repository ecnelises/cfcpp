#include "front/builtin.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
Expr Parser::parse_bit_cast(Loc loc) {
  need("(");
  Ty type = type_id();
  need(",");
  auto operand = expression(2);
  need(")");
  auto valid = [](Ty t) {
    if (!t || t->incomplete() || t->ref())
      return false;
    return t->aggregate() ||
           (t->scalar() && t->size() == ir::size(t->ir_type()));
  };
  Ty from = operand->type;
  if (!valid(type) || !valid(from) || type->array() ||
      type->size() != from->size())
    diagnostic(loc, "bit_cast requires equal-size complete objects",
               "E.bit_cast");
  auto permitted = [](auto &&self, Ty t) -> bool {
    if (t->is_volatile || t->ptr() || t->ref() || t->k == K::Null)
      return false;
    if (t->array())
      return self(self, t->elem);
    if (t->object()) {
      if (t->record->is_union)
        return false;
      for (auto member : t->record->fields)
        if (!self(self, member->type))
          return false;
    }
    return true;
  };
  auto result = ctx.make(N::BitCast, loc, type, {operand});
  // Aggregate and pointer representations go through storage, preserving
  // shadow initialization and pointer provenance in the checked machine.
  if (type->aggregate() || from->aggregate() || type->ir_type() == ir::Ptr ||
      from->ir_type() == ir::Ptr)
    result->bits = 1;
  if (!permitted(permitted, type) || !permitted(permitted, from)) {
    result->text = "runtime";
    result->bits = 1;
  }
  return result;
}
Expr Parser::atomic_expression(Loc loc) {
  auto builtin = pop();
  need("(");
  if (padding_builtin(builtin.text)) {
    auto pointer = decay(expression(2));
    need(")");
    auto type = pointer->type->ptr() ? pointer->type->elem : nullptr;
    if (type)
      complete_class(type, loc);
    if (!type || type->incomplete() || type->k == K::Void || type->k == K::Fn ||
        const_object(type) || !trivially_copyable(type))
      diagnostic(loc,
                 builtin.text + " requires a pointer to a complete, "
                                "non-const, trivially copyable object",
                 "E.builtin.padding");
    return ctx.make(N::Atomic, loc, ty[K::Void], {pointer}, builtin.text);
  }
  if (!builtin.is("__builtin_cfcpp_atomic")) {
    if (builtin.is("__sync_synchronize")) {
      need(")");
      return ctx.make(N::Atomic, loc, ty[K::Void], {}, "fence");
    }
    auto pointer = decay(expression(2));
    if (!pointer->type->ptr())
      diagnostic(loc, "atomic operation requires an address", "E.atomic");
    auto value = pointer->type->elem;
    auto raw = value->plain;
    bool update = !sync_update(builtin.text).empty();
    if (value->is_const || (update && raw->k == K::Bool) ||
        !(raw->integral() || raw->ptr() || raw->k == K::Enum) ||
        raw->size() != ir::size(raw->ir_type()))
      diagnostic(loc, "invalid atomic object type '" + value->name + "'",
                 "E.atomic");
    bool release = builtin.is("__sync_lock_release");
    bool exchange = builtin.is("__sync_lock_test_and_set");
    bool success = builtin.is("__sync_bool_compare_and_swap");
    Args args{pointer};
    for (int i = 0; i < (release ? 0 : exchange || update ? 1 : 2); ++i) {
      need(",");
      auto operand = expression(2);
      Ty to = raw;
      if (update && raw->ptr()) {
        operand = decay(operand);
        if (!operand->type->ptr() && operand->type->k != K::Null) {
          if (!operand->type->integral() && operand->type->k != K::Enum)
            diagnostic(loc, "atomic pointer offset must be an integer",
                       "E.atomic");
          to = ty[K::ULLong];
        }
      } else if (update && raw->k == K::Enum && operand->type->plain != raw)
        to = raw->elem;
      args.push_back(convert(operand, to));
    }
    // The historical optional list of protected variables is ignored.
    while (take(","))
      expression(2);
    need(")");
    if (update)
      return ctx.make(N::Atomic, loc, raw, std::move(args), builtin.text);
    return ctx.make(N::Atomic, loc,
                    release   ? ty[K::Void]
                    : success ? ty[K::Bool]
                              : raw,
                    std::move(args),
                    release    ? "release"
                    : exchange ? "exchange"
                    : success  ? "compare_bool"
                               : "compare_value");
  }
  auto op = identifier().text;
  auto orders = [&](Args &args) {
    if (take(",")) {
      args.push_back(convert(expression(2), ty[K::Int]));
      if (op == "compare") {
        need(",");
        args.push_back(convert(expression(2), ty[K::Int]));
      }
    }
    need(")");
  };
  if (op == "fence" || op == "signal_fence") {
    Args args;
    orders(args);
    return ctx.make(N::Atomic, loc, ty[K::Void], std::move(args), op);
  }
  if (op == "snapshot") {
    need(",");
    auto source = expression(2);
    need(")");
    auto type = source->type;
    complete_class(type, loc);
    if (!type->object() || type->incomplete() || type->is_volatile ||
        !trivially_copyable(type))
      diagnostic(loc, "expected a non-volatile trivially copyable class",
                 "E.atomic");
    // [atomics.ref.ops] Materialize a same-type prvalue under the
    // caller's value lock. No reinterpretation is involved, even for
    // pointers. Use the storage copy to retain their VM provenance.
    auto result = ctx.make(N::BitCast, loc, type->plain, {source});
    result->bits = 1;
    return result;
  }
  if (op != "load" && op != "store" && op != "exchange" && op != "compare" &&
      op != "equal" && op != "copy")
    diagnostic(loc, "unsupported atomic operation", "E.atomic");
  need(",");
  auto pointer = decay(expression(2));
  if (!pointer->type->ptr())
    diagnostic(loc, "atomic operation requires an address", "E.atomic");
  auto value = pointer->type->elem;
  auto raw = value->plain;
  if (op == "equal" || op == "copy") {
    need(",");
    auto other = decay(expression(2));
    need(")");
    complete_class(raw, loc);
    if (!other->type->ptr() || other->type->elem->plain != raw ||
        raw->incomplete())
      diagnostic(loc, "expected pointers to the same complete object type",
                 "E.atomic");
    if (op == "copy" && value->is_const)
      diagnostic(loc, "cannot store into a const atomic object", "E.atomic");
    return ctx.make(N::Atomic, loc, ty[op == "copy" ? K::Void : K::Bool],
                    {pointer, other}, op);
  }
  if (!raw->scalar() || raw->size() != ir::size(raw->ir_type()) ||
      (value->is_const && op != "load"))
    diagnostic(loc, "invalid atomic object type '" + value->name + "'",
               "E.atomic");
  Args args{pointer};
  if (op == "compare") {
    need(",");
    args.push_back(convert(expression(2), ty.ptr(raw)));
  }
  if (op != "load") {
    need(",");
    args.push_back(convert(expression(2), raw));
  }
  orders(args);
  return ctx.make(N::Atomic, loc,
                  op == "store"     ? ty[K::Void]
                  : op == "compare" ? ty[K::Bool]
                                    : raw,
                  std::move(args), op);
}

namespace {
// Keep generated code independent of the bound even for nested arrays.
template <class F> void array_offsets(ir::Builder &b, Ty type, F visit) {
  if (!type->count)
    return;
  int cursor = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {cursor, b.literal(0, ir::I64)});
  int top = b.label(), done = b.label();
  b.mark(top);
  int i = b.emit(ir::Load, ir::I64, {cursor});
  visit(i);
  int step = b.literal(type->elem->size(), ir::I64);
  int next = b.emit(ir::Add, ir::I64, {i, step});
  b.emit(ir::Store, ir::Void, {cursor, next});
  int size = b.literal(type->size(), ir::I64);
  b.branch(b.emit(ir::Lt, ir::Bool, {next, size}), top, done);
  b.mark(done);
}

// [atomics.types.operations] The caller holds the lock for the object.
// Compare the bits that can participate in a value, skipping unnamed
// bit-fields, alignment gaps and tail padding. For unions this visits the
// union of the value bits of all alternatives.
struct Representation {
  Lower &lower;
  ir::Builder &b;
  int mismatch;

  void compare(int lhs, int rhs) {
    int next = b.label();
    b.branch(b.emit(ir::Eq, ir::Bool, {lhs, rhs}), next, mismatch);
    b.mark(next);
  }

  void visit(int lhs, int rhs, Ty type) {
    if (type->array()) {
      array_offsets(b, type, [&](int i) {
        int x = b.emit(ir::Add, ir::Ptr, {lhs, i});
        int y = b.emit(ir::Add, ir::Ptr, {rhs, i});
        visit(x, y, type->elem);
      });
      return;
    }
    if (type->object()) {
      for (auto field : type->record->fields) {
        int x = lower.field_address(lhs, field);
        int y = lower.field_address(rhs, field);
        if (field->is_bit_field()) {
          int left = lower.load_bits(x, field->type, field);
          int right = lower.load_bits(y, field->type, field);
          compare(left, right);
        } else
          visit(x, y, field->type);
      }
      return;
    }
    // Integer loads preserve NaN payloads and distinguish signed zeros.
    auto t = type->ir_type();
    if (t == ir::Bool)
      t = ir::U8;
    else if (ir::floating(t))
      t = t == ir::F32 ? ir::U32 : ir::U64;
    // Keep load order independent of the host's function argument order.
    int left = b.emit(ir::Load, t, {lhs});
    int right = b.emit(ir::Load, t, {rhs});
    compare(left, right);
    if (type->member_function() && type->size() > 8) {
      // The final four bytes are padding under multiple inheritance
      // on Microsoft x64. They do not participate in value comparison.
      auto tail = type->ms_member ? ir::U32 : ir::U64;
      left = b.emit(ir::Load, tail, {lower.offset(lhs, 8)});
      right = b.emit(ir::Load, tail, {lower.offset(rhs, 8)});
      compare(left, right);
    }
  }
};

// Collect occupied bit ranges rather than allocating a byte mask the size
// of the object. A base's tail padding can be reused by another subobject.
// The GNU operation preserves bits used by any union alternative. The
// Microsoft operation leaves the whole union representation untouched.
struct ClearPadding {
  Lower &lower;
  bool microsoft;
  using Ranges = vector<std::pair<int64_t, int64_t>>;

  void collect(Ranges &ranges, int ptr, Ty type, int64_t start,
               bool overlay = false) {
    int64_t size = int64_t(type->ref() ? 8 : type->size()) * 8;
    if (type->array() && type->count > 0) {
      auto elem = type->elem;
      if (overlay && elem->aggregate()) {
        // Only common padding may be cleared. All overlapping alternatives
        // must contribute their ranges before the first store.
        int64_t stride = int64_t(elem->size()) * 8;
        for (int i = 0; i < type->count; ++i)
          collect(ranges, ptr, elem, start + i * stride, true);
        return;
      }
      if (!overlay && (elem->aggregate() || elem->member_function())) {
        int base = lower.offset(ptr, start / 8);
        array_offsets(lower.b, type, [&](int i) {
          clear(lower.b.emit(ir::Add, ir::Ptr, {base, i}), elem);
        });
      }
    } else if (type->object()) {
      auto &record = *type->record;
      if (!record.is_union || !microsoft) {
        for (auto field : record.fields) {
          int64_t at = start + int64_t(field->offset) * 8;
          if (field->is_bit_field()) {
            at += field->bit_shift;
            ranges.emplace_back(at, at + field->value_bits());
          } else
            collect(ranges, ptr, field->type, at, overlay || record.is_union);
        }
        return;
      }
    } else if (type->member_function() && type->ms_member && type->size() > 8)
      size = 96;
    ranges.emplace_back(start, start + size);
  }

  void partial(int ptr, int64_t at, int width) {
    auto &b = lower.b;
    int p = lower.offset(ptr, at / 8);
    int shift = int(at % 8);
    if (lower.checked) {
      // Do not read indeterminate bits from the rest of this storage unit.
      b.emit(ir::StoreBits, ir::Void, {p, b.literal(0, ir::U8)}, width, shift);
      return;
    }
    int old = b.emit(ir::Load, ir::U8, {p});
    unsigned mask = 255U ^ (((1U << width) - 1) << shift);
    int kept = b.emit(ir::BitAnd, ir::U8, {old, b.literal(mask, ir::U8)});
    b.emit(ir::Store, ir::Void, {p, kept});
  }

  void gap(int ptr, int64_t first, int64_t last) {
    if (first % 8) {
      int n = int(std::min(8 - first % 8, last - first));
      partial(ptr, first, n);
      first += n;
    }
    if (auto bytes = (last - first) / 8) {
      auto &b = lower.b;
      b.emit(ir::Fill, ir::Void,
             {lower.offset(ptr, first / 8), b.literal(0, ir::U8)}, bytes);
      first += 8 * bytes;
    }
    if (first < last)
      partial(ptr, first, int(last - first));
  }

  void clear(int ptr, Ty type) {
    Ranges ranges;
    collect(ranges, ptr, type, 0);
    std::ranges::sort(ranges);
    int64_t cursor = 0;
    for (auto [first, last] : ranges) {
      if (cursor < first)
        gap(ptr, cursor, first);
      cursor = std::max(cursor, last);
    }
    int64_t end = int64_t(type->size()) * 8;
    if (cursor < end)
      gap(ptr, cursor, end);
  }
};

// Compute the desired value from the observed bits, retrying only this
// computation on contention. Evaluate the address and operand exactly once.
// Both Interlocked and __sync arithmetic wrap at the width of the object.
int atomic_update(Lower &lower, int address, ir::Type t, int operand, ir::Op op,
                  bool after, bool invert = false) {
  auto &b = lower.b;
  auto bits = ir::size(t) == 1   ? ir::U8
              : ir::size(t) == 2 ? ir::U16
              : ir::size(t) == 4 ? ir::U32
                                 : ir::U64;
  if (t != ir::Ptr)
    operand = lower.cast(operand, t, bits);
  bool offset = t == ir::Ptr && (op == ir::Add || op == ir::Sub);
  if (offset) {
    if (op == ir::Sub)
      operand = b.emit(ir::Sub, bits, {b.literal(0, bits), operand});
    operand = lower.cast(operand, bits, ir::I64);
  }
  auto retry = b.label(), done = b.label();
  b.mark(retry);
  int old = b.emit(ir::AtomicLoad, t, {address});
  int next;
  if (offset) {
    // GNU atomics use byte offsets. Keep pointer provenance in the VM.
    next = b.emit(ir::Add, ir::Ptr, {old, operand});
  } else {
    next = b.emit(op, bits, {lower.cast(old, t, bits), operand});
    if (invert)
      next = b.emit(ir::BitXor, bits, {next, b.literal(-1, bits)});
    next = lower.cast(next, bits, t);
  }
  int observed = b.emit(ir::AtomicCompare, t, {address, old, next});
  b.branch(b.emit(ir::Eq, ir::Bool, {observed, old}), done, retry);
  b.mark(done);
  return after ? next : old;
}
} // namespace

int Lower::atomic_expression(Expr e) {
  auto emit = [&](ir::Op op, ir::Type t, vector<int> args) {
    // Lower trailing order expressions once, in source order. Compare
    // carries distinct success and failure orders.
    for (size_t i = args.size(); i < e->children.size(); ++i)
      args.push_back(value(e->arg(i)));
    b.loc = e->loc;
    return b.emit(op, t, std::move(args), e->text == "signal_fence");
  };
  if (e->text == "fence" || e->text == "signal_fence")
    return emit(ir::AtomicFence, ir::Void, {});
  Ty type = e->arg()->type->elem->plain;
  auto t = type->ir_type();
  int pointer = value(e->arg());
  if (padding_builtin(e->text)) {
    b.loc = e->loc;
    ClearPadding{*this, e->text == "__builtin_zero_non_value_bits"}.clear(
        pointer, type);
    return 0;
  }
  if (e->text == "copy") {
    int from = value(e->arg(1));
    store(pointer, load(from, type), type);
    return 0;
  }
  if (e->text == "equal") {
    int other = value(e->arg(1));
    int result = b.alloc(1, 1);
    int mismatch = b.label(), done = b.label();
    Representation{*this, b, mismatch}.visit(pointer, other, type);
    b.emit(ir::Store, ir::Void, {result, b.literal(1, ir::Bool)});
    b.jump(done);
    b.mark(mismatch);
    b.emit(ir::Store, ir::Void, {result, b.literal(0, ir::Bool)});
    b.mark(done);
    return b.emit(ir::Load, ir::Bool, {result});
  }
  if (e->text == "load")
    return emit(ir::AtomicLoad, t, {pointer});
  if (e->text == "store")
    return emit(ir::AtomicStore, ir::Void, {pointer, value(e->arg(1))});
  if (e->text == "exchange")
    return emit(ir::AtomicExchange, t, {pointer, value(e->arg(1))});
  if (e->text == "release")
    return emit(ir::AtomicStore, ir::Void, {pointer, b.literal(0, t)});
  if (auto name = sync_update(e->text); !name.empty()) {
    auto op = name == "add"   ? ir::Add
              : name == "sub" ? ir::Sub
              : name == "or"  ? ir::BitOr
              : name == "xor" ? ir::BitXor
                              : ir::BitAnd;
    int operand = value(e->arg(1));
    if (t == ir::Ptr)
      operand = cast(operand, e->arg(1)->type->ir_type(), ir::U64);
    b.loc = e->loc;
    return atomic_update(*this, pointer, t, operand, op,
                         e->text.ends_with("_and_fetch"), name == "nand");
  }
  int expected = value(e->arg(1)), desired = value(e->arg(2));
  // GNU compare-and-swap takes the expected value by value. It
  // returns the observed value or a success flag, with no writeback.
  if (e->text == "compare_value" || e->text == "compare_bool") {
    int observed = emit(ir::AtomicCompare, t, {pointer, expected, desired});
    return e->text == "compare_value"
               ? observed
               : b.emit(ir::Eq, ir::Bool, {observed, expected});
  }
  int before = b.emit(ir::Load, t, {expected});
  int actual = emit(ir::AtomicCompare, t, {pointer, before, desired});
  // Compare value representations. IEEE zero signs and NaN payloads matter.
  auto bits = [&](int v) {
    if (!ir::floating(t))
      return v;
    return b.emit(ir::BitCast, t == ir::F32 ? ir::U32 : ir::U64, {v});
  };
  int observed = bits(actual);
  int same = b.emit(ir::Eq, ir::Bool, {observed, bits(before)});
  int update = b.label(), done = b.label();
  b.branch(same, done, update);
  b.mark(update);
  b.emit(ir::Store, ir::Void, {expected, actual});
  b.jump(done);
  b.mark(done);
  return same;
}

// Lower only direct calls to the C declarations from the Microsoft
// headers. The caller has already selected the overload and evaluated
// the converted arguments. A zero result still denotes a handled void
// operation, distinct from an unrecognized signature.
std::optional<int> Lower::windows_atomic(string_view symbol, Ty result,
                                         const Types &params,
                                         const vector<int> &args) {
  auto &types = ctx.types;
  if (symbol == "_ReadWriteBarrier" || symbol == "_ReadBarrier" ||
      symbol == "_WriteBarrier") {
    if (result == types[K::Void] && params.empty())
      return b.emit(ir::X86Hint, ir::Void, {}, int(ir::X86HintKind::Barrier));
    return std::nullopt;
  }
  if (symbol.starts_with("__iso_volatile_")) {
    symbol.remove_prefix(string_view("__iso_volatile_").size());
    bool read = symbol.starts_with("load");
    if (!read && !symbol.starts_with("store"))
      return std::nullopt;
    symbol.remove_prefix(read ? 4 : 5);
    auto k = symbol == "8"    ? K::Char
             : symbol == "16" ? K::Short
             : symbol == "32" ? K::Int
             : symbol == "64" ? K::LLong
                              : K::Void;
    if (k == K::Void || params.size() != (read ? 1u : 2u))
      return std::nullopt;
    auto t = types[k];
    auto cv = types.qualify(t, read, true);
    if (params[0] != types.ptr(cv))
      return std::nullopt;
    if (read && result == t)
      return load(args[0], cv);
    if (!read && result == types[K::Void] && params[1] == t) {
      store(args[0], args[1], cv);
      return 0;
    }
    return std::nullopt;
  }

  bool lower = symbol.starts_with("_interlocked");
  if ((!lower && !symbol.starts_with("_Interlocked")) || params.empty())
    return std::nullopt;
  symbol.remove_prefix(string_view("_Interlocked").size());
  // intrin.h also declares the lower-case 64-bit entry points.
  if (lower && !symbol.ends_with("64"))
    return std::nullopt;
  Ty type = types[K::Long];
  if (symbol.ends_with("Pointer")) {
    type = types.ptr(types[K::Void]);
    symbol.remove_suffix(7);
  } else if (symbol.ends_with("64") || symbol.ends_with("16")) {
    type = types[symbol.ends_with("64") ? K::LLong : K::Short];
    symbol.remove_suffix(2);
  } else if (symbol.ends_with("8")) {
    type = types[K::Char];
    symbol.remove_suffix(1);
  }
  if (result != type ||
      params.front() != types.ptr(types.qualify(type, false, true)))
    return std::nullopt;
  for (size_t i = 1; i < params.size(); ++i)
    if (params[i] != type)
      return std::nullopt;
  int address = args.front();
  auto t = type->ir_type();
  if (!lower && symbol == "CompareExchange" && args.size() == 3)
    // MSVC takes the exchange value before the comparand.
    return b.emit(ir::AtomicCompare, t, {address, args[2], args[1]});
  if (symbol == (lower ? "exchange" : "Exchange") && args.size() == 2)
    return b.emit(ir::AtomicExchange, t, args);
  if (type->ptr())
    return std::nullopt;

  bool increment = symbol == (lower ? "increment" : "Increment");
  bool decrement = symbol == (lower ? "decrement" : "Decrement");
  bool after = increment || decrement;
  ir::Op op;
  int operand;
  if (after && type->k != K::Char && args.size() == 1) {
    op = increment ? ir::Add : ir::Sub;
    operand = b.literal(1, t);
  } else if (args.size() == 2) {
    if (symbol == (lower ? "exchangeadd" : "ExchangeAdd"))
      op = ir::Add;
    else if (symbol == (lower ? "and" : "And"))
      op = ir::BitAnd;
    else if (symbol == (lower ? "or" : "Or"))
      op = ir::BitOr;
    else if (symbol == (lower ? "xor" : "Xor"))
      op = ir::BitXor;
    else
      return std::nullopt;
    operand = args[1];
  } else
    return std::nullopt;
  return atomic_update(*this, address, t, operand, op, after);
}
} // namespace cf::front
