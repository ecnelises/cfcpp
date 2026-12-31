#include "front/exception_pointer.hpp"
#include "front/lower.hpp"
#include "front/union.hpp"

namespace cf::front {
namespace {
// The private type descriptor stores complete class sizes at byte 16.
// Negative tags identify the non-class exceptions that can be converted.
// Byte 24 then names a pointer qualification profile instead of a cast index.
enum PointerKind {
  Null = -1,
  Member = -2,
  FunctionPointer = -3,
  ObjectPointer = -4,
  ClassPointer = -5,
  VoidPointer = -6
};

PointerKind kind_of(Ty t) {
  if (t->k == K::Null)
    return Null;
  if (t->member())
    return Member;
  if (t->void_pointer())
    return VoidPointer;
  if (t->elem->k == K::Fn)
    return FunctionPointer;
  if (t->elem->object())
    return ClassPointer;
  return ObjectPointer;
}

void word(ir::Data &data, int at, int64_t value) {
  for (int i = 0; i < 8; ++i)
    data.bytes.at(at + i) = char(uint64_t(value) >> (8 * i));
}

// [conv.qual] Store one row per level, independent of which handlers
// another translation unit declares. The key records the common shape.
// Each row records cv, whether a difference here would be unsafe, and
// an array bound. This avoids enumerating combinations of qualifiers.
constexpr int fixed = 8;
constexpr int rows = 24;
constexpr int stride = 16;

string pointer_shape(TypeSystem &types, Ty root, ir::Data &profile) {
  string key;
  bool allow = true;
  auto part = root;
  for (;;) {
    if (part->ptr())
      key += "p";
    else if (part->member())
      key += "m" + hex_bytes(part->record->name) + ".";
    else if (part->array())
      key += "a";
    else
      break;
    if (part != root && !part->array() && !part->is_const)
      allow = false;
    part = part->elem;
    int flags = int(part->is_const) + 2 * int(part->is_volatile);
    if (!allow)
      flags |= fixed;
    if (part == root->elem && part->k == K::Fn) {
      // [conv.fctptr] Only a direct pointer can drop noexcept.
      if (!part->no_throw)
        flags |= 4;
      part =
          types.signature(part, part->function_const, part->function_volatile,
                          part->function_ref, false);
    }
    int at = int(profile.bytes.size());
    profile.bytes.resize(at + stride);
    word(profile, at, flags);
    word(profile, at + 8, part->array() ? part->count : 0);
  }
  int end = int(profile.bytes.size());
  profile.bytes.resize(end + 8);
  word(profile, end, -1);
  return key + "." + to_string(root->size()) + "." + part->plain->name;
}
} // namespace

bool pointer_handler(Ty type) {
  if (type->ref()) {
    type = type->elem;
    if (!type->is_const || type->is_volatile)
      return false;
  }
  return type->ptr() || type->member();
}

void describe_pointer_exception(Context &ctx, ir::Module &module, Ty t,
                                ir::Data &descriptor, bool eval) {
  auto kind = kind_of(t);
  word(descriptor, 16, kind);
  if (kind == Null)
    return;
  ir::Data profile{descriptor.name + ".pointer", string(rows, 0), 8, true,
                   true};
  auto key = pointer_shape(ctx.types, t, profile);
  if (kind == ClassPointer) {
    key = t->elem->plain->name;
    profile.fixups.push_back({8, info_symbol(t->elem)});
  }
  auto add_key = [&](int offset, const string &name, const string &text) {
    module.data.push_back({name, text + '\0', 1, true, true});
    profile.fixups.push_back({offset, name});
  };
  add_key(0, profile.name + ".key", key);
  if (eval && (kind == ObjectPointer || kind == ClassPointer))
    add_key(16, profile.name + ".pointee", similar_type_id(t->elem));
  descriptor.fixups.push_back({24, profile.name});
  module.data.push_back(std::move(profile));
}

// Identical keys can share storage within a translation unit. Different
// addresses still require a comparison across translation units and DLLs.
void compare_type_keys(Lower &code, int left, int right, int found, int miss) {
  auto &b = code.b;
  int distinct = b.label();
  b.branch(b.emit(ir::Eq, ir::Bool, {left, right}), found, distinct);
  b.mark(distinct);
  if (!code.eval && !code.ctx.opt.freestanding && !code.ctx.opt.nostdlib) {
    int order = code.external("strcmp", ir::I32, {left, right});
    b.branch(b.emit(ir::Eq, ir::Bool, {order, b.literal(0, ir::I32)}), found,
             miss);
    return;
  }
  int position = b.alloc(8, 8);
  int compare = b.label(), match = b.label(), step = b.label();
  b.emit(ir::Store, ir::Void, {position, b.literal(0, ir::I64)});
  b.jump(compare);
  b.mark(compare);
  int i = b.emit(ir::Load, ir::I64, {position});
  int a = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {left, i})});
  int c = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {right, i})});
  b.branch(b.emit(ir::Eq, ir::Bool, {a, c}), match, miss);
  b.mark(match);
  b.branch(code.cast(a, ir::U8, ir::Bool), step, found);
  b.mark(step);
  b.emit(ir::Store, ir::Void,
         {position, b.emit(ir::Add, ir::I64, {i, b.literal(1, ir::I64)})});
  b.jump(compare);
}

// Return the address of the matching value, or null for a failed
// conversion. A null pointer value still lives at a non-null address.
// The caller provides storage initialized to the target's null value.
void emit_pointer_match(Context &ctx, ir::Module &module, bool eval) {
  Lower code(ctx, module, eval);
  auto &b = code.b;
  code.out.name = ".Lcf.eh.pointer";
  code.out.local = true;
  code.out.constant = true;
  code.out.params = {ir::Ptr, ir::Ptr, ir::Ptr, ir::Ptr};
  code.out.result = ir::Ptr;
  int thrown = b.emit(ir::Arg, ir::Ptr, {}, 0);
  int value = b.emit(ir::Arg, ir::Ptr, {}, 1);
  int handler = b.emit(ir::Arg, ir::Ptr, {}, 2);
  int storage = b.emit(ir::Arg, ir::Ptr, {}, 3);
  int miss = b.label(), converted = b.label(), original = b.label();
  auto literal = [&](int n) { return b.literal(n, ir::I64); };
  auto word_at = [&](int p, int at) {
    return b.emit(ir::Load, ir::I64, {code.offset(p, at)});
  };
  auto pointer_at = [&](int p, int at) {
    return b.emit(ir::Load, ir::Ptr, {code.offset(p, at)});
  };
  auto require = [&](int condition) {
    int good = b.label();
    b.branch(condition, good, miss);
    b.mark(good);
  };
  auto equal = [&](int a, int c) { return b.emit(ir::Eq, ir::Bool, {a, c}); };
  auto mask = [&](int value, int bits) {
    return b.emit(ir::BitAnd, ir::I64, {value, literal(bits)});
  };
  auto includes = [&](int source, int target) {
    require(equal(source, b.emit(ir::BitAnd, ir::I64, {source, target})));
  };

  int source = word_at(thrown, 16), target = word_at(handler, 16);
  int indirect = b.label();
  b.branch(equal(source, literal(Null)), converted, indirect);
  b.mark(indirect);
  require(b.emit(ir::Lt, ir::Bool, {source, literal(Null)}));
  int from = pointer_at(thrown, 24), to = pointer_at(handler, 24);
  int source_cv = mask(word_at(from, rows), 3);
  int target_cv = mask(word_at(to, rows), 3);
  includes(source_cv, target_cv);

  // Only object pointers and cv void pointers convert to cv void*.
  int to_void = b.label(), same_kind = b.label(), erase = b.label();
  b.branch(equal(target, literal(VoidPointer)), to_void, same_kind);
  b.mark(to_void);
  require(b.emit(ir::Le, ir::Bool, {source, literal(ObjectPointer)}));
  b.branch(equal(source, literal(VoidPointer)), original, erase);

  b.mark(same_kind);
  require(equal(source, target));
  int classes = b.label(), similar = b.label();
  b.branch(equal(target, literal(ClassPointer)), classes, similar);
  b.mark(classes);
  // Use the static pointee's public unambiguous base list, even when
  // the pointer designates a base of a more-derived object or is null.
  int info = pointer_at(from, 8);
  int object = pointer_at(value, 0);
  int key = pointer_at(to, 0);
  if (eval || code.checked) {
    // A qualification-only match retains the original array extent.
    int different = b.label();
    compare_type_keys(code, pointer_at(from, 0), key, original, different);
    b.mark(different);
  }
  int base = code.external(".Lcf.rtti.find", ir::Ptr, {info, object, key});
  require(code.cast(base, ir::Ptr, ir::Bool));
  int adjusted = b.label();
  b.branch(code.cast(object, ir::Ptr, ir::Bool), adjusted, converted);
  b.mark(adjusted);
  b.emit(ir::Store, ir::Void, {storage, base});
  b.jump(converted);

  // [conv.qual, conv.fctptr] The shape comparison fixes the number
  // and kinds of rows. Compare qualifiers and bounds one level at a time.
  b.mark(similar);
  int left = pointer_at(from, 0);
  int right = pointer_at(to, 0);
  int start = b.label();
  compare_type_keys(code, left, right, start, miss);
  b.mark(start);
  int index = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {index, literal(rows)});
  int loop = b.label(), check = b.label(), step = b.label(), done = b.label();
  b.jump(loop);
  b.mark(loop);
  int offset = word_at(index, 0);
  int a = b.emit(ir::Add, ir::Ptr, {from, offset});
  int c = b.emit(ir::Add, ir::Ptr, {to, offset});
  int src = word_at(a, 0), dst = word_at(c, 0);
  b.branch(equal(src, literal(-1)), done, check);
  b.mark(check);
  int x = mask(src, 7), y = mask(dst, 7);
  includes(x, y);
  int n = word_at(a, 8), m = word_at(c, 8);
  int same = equal(n, m);
  int locked = b.label(), change = b.label();
  b.branch(code.cast(mask(dst, fixed), ir::I64, ir::Bool), locked, change);
  b.mark(locked);
  require(equal(x, y));
  b.branch(same, step, miss);
  b.mark(change);
  int unknown = equal(m, literal(0));
  b.branch(b.emit(ir::BitOr, ir::Bool, {same, unknown}), step, miss);
  b.mark(step);
  int next = b.emit(ir::Add, ir::I64, {offset, literal(stride)});
  b.emit(ir::Store, ir::Void, {index, next});
  b.jump(loop);
  b.mark(done);
  if (eval)
    b.branch(equal(source, literal(ObjectPointer)), erase, original);
  else
    b.jump(original);

  b.mark(erase);
  if (eval) {
    // Retain the actual pointee (including a known array bound) for
    // a later static_cast from void* during constant evaluation.
    int address = pointer_at(value, 0);
    int name = pointer_at(from, 16);
    int erased = code.external("__cf_erase_type", ir::Ptr, {address, name});
    b.emit(ir::Store, ir::Void, {storage, erased});
    b.jump(converted);
  } else
    b.jump(original);
  b.mark(original);
  b.emit(ir::Ret, ir::Void, {value});
  b.mark(converted);
  b.emit(ir::Ret, ir::Void, {storage});
  b.mark(miss);
  b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Ptr)});
}

int convert_pointer_exception(Lower &code, Ty handler, int exact,
                              int descriptor, int payload, int hit, int next) {
  auto &b = code.b;
  auto type = (handler->ref() ? handler->elem : handler)->plain;
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, exact});
  int convert = b.label();
  b.branch(code.cast(exact, ir::Ptr, ir::Bool), hit, convert);
  b.mark(convert);
  int temp = code.allocate(type);
  b.emit(ir::Fill, ir::Void,
         {temp, b.literal(type->ms_data_member() ? 255 : 0, ir::U8)},
         type->size());
  int target = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, info_symbol(type));
  int result = code.external(".Lcf.eh.pointer", ir::Ptr,
                             {descriptor, payload, target, temp});
  if (code.checked && type->ptr() && type->elem->object()) {
    // A derived-to-base conversion has the same bounds as an ordinary
    // upcast. The temporary distinguishes it from a change of cv alone.
    int adjust = b.label(), resume = b.label();
    b.branch(b.emit(ir::Eq, ir::Bool, {result, temp}), adjust, resume);
    b.mark(adjust);
    int base = code.base_bounds(b.emit(ir::Load, ir::Ptr, {temp}), type->elem);
    b.emit(ir::Store, ir::Void, {temp, base});
    b.jump(resume);
    b.mark(resume);
  }
  if (handler->ref()) {
    // Bind a converted pointer to a temporary. Rethrow continues to
    // expose the original exception object, including its static type.
    int valid = b.label(), copy = b.label(), ready = b.label();
    b.branch(code.cast(result, ir::Ptr, ir::Bool), valid, next);
    b.mark(valid);
    b.branch(b.emit(ir::Eq, ir::Bool, {result, payload}), copy, ready);
    b.mark(copy);
    b.emit(ir::Copy, ir::Void, {temp, payload}, type->size());
    b.jump(ready);
    b.mark(ready);
    b.emit(ir::Store, ir::Void, {slot, temp});
    b.jump(hit);
  } else {
    b.emit(ir::Store, ir::Void, {slot, result});
    b.branch(code.cast(result, ir::Ptr, ir::Bool), hit, next);
  }
  b.mark(hit);
  return b.emit(ir::Load, ir::Ptr, {slot});
}
} // namespace cf::front
