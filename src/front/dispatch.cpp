#include "front/dispatch.hpp"
#include "front/allocation.hpp"
#include "front/calling.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include "front/msvc_rtti.hpp"
#include "front/union.hpp"
#include <algorithm>

namespace cf::front {
string dispatch_key(string_view name) {
  // Construction tables and covariant thunks can join two encoded
  // components. Leave room for the label, offsets and locator suffix
  // within CFIR's 65535-byte limit. 'h' cannot begin a hex encoding.
  constexpr size_t max_bytes = (65535 - 128) / 4;
  if (name.size() > max_bytes)
    return "h" + msvc_name_digest(name);
  return hex_bytes(name);
}

namespace {
void integer_at(string &bytes, size_t pos, int64_t n) {
  for (size_t i = 0; i < 8; ++i)
    bytes.at(pos + i) = char(uint64_t(n) >> (8 * i));
}
// [class.cdtor] A constructor or destructor dispatches as its own class,
// while virtual base addresses are determined by the most-derived object.
// Enumerate each embedded class once. Only the outer traversal visits
// the storage shared by virtual paths.
template <class F> void embedded(Record &top, F visit) {
  if (top.virtual_bases.empty())
    return;
  auto walk = [&](auto &&self, Record &r, int origin) -> void {
    if (r.virtual_bases.empty())
      return;
    visit(r, origin);
    for (auto base : r.bases)
      if (!base->is_virtual_base)
        self(self, *base->type->record, origin + base->offset);
  };
  walk(walk, top, 0);
  for (auto field : top.virtual_bases)
    walk(walk, *field->type->record, field->offset);
}

// Every physical vbptr has one table for a complete object. The walk
// visits a derived class before the base whose vbptr it reuses, so that
// the longest table supplies the slots of both subobjects.
template <class F> void vbtables(Record &top, F visit) {
  std::unordered_set<int> seen;
  embedded(top, [&](Record &part, int origin) {
    if (!part.has_vbptr())
      return;
    int at = origin + part.virtual_bases.front()->link_offset;
    if (seen.insert(at).second)
      visit(part, at);
  });
}

string vbtable_symbol(const Record &top, int at) {
  return ".Lcf.vbtable." + dispatch_key(top.name) + "." + to_string(at);
}

string construction_symbol(Record &top, int origin, DispatchTable &table) {
  return table.symbol + ".in." + dispatch_key(top.name) + "." +
         to_string(origin);
}

Record *vbptr_base(const Record &part) {
  int offset = part.virtual_bases.front()->link_offset;
  for (auto edge : part.bases) {
    auto base = edge->type->record;
    if (!edge->is_virtual_base && base->has_vbptr() &&
        edge->offset + base->virtual_bases.front()->link_offset == offset)
      return base;
  }
  return nullptr;
}

// Entry zero points back to the subobject which introduced the vbptr.
int vbptr_origin(const Record &part) {
  if (auto base = vbptr_base(part))
    return vbptr_origin(*base);
  return -part.virtual_bases.front()->link_offset;
}

// The owner of an object also owns its construction and destruction.
// Carry the phase-specific vfptrs before the public vbtable, so they
// occupy no space in the object. The class introducing a shared vbptr
// gets the slots nearest entry zero. Later classes extend the prefix.
template <class F> int construction_entries(Record &r, F &visit) {
  auto base = vbptr_base(r);
  int bytes = base ? construction_entries(*base, visit) : 0;
  for (auto &table : r.tables)
    if (table.virtual_base) {
      bytes += 8;
      visit(r, table, -bytes);
    }
  return bytes;
}

int vbtable_prefix(Record &part) {
  auto count = [](Record &, DispatchTable &, int) {};
  return construction_entries(part, count);
}

void emit_vbtables(ir::Module &module, Record &top,
                   const DispatchLayout &layout) {
  vbtables(top, [&](Record &part, int at) {
    int prefix = vbtable_prefix(part);
    ir::Data data{vbtable_symbol(top, at),
                  string(prefix + 4 * (part.virtual_bases.size() + 1), 0),
                  prefix ? 8 : 4, true, true};
    auto write = [&](int index, int delta) {
      for (int i = 0; i < 4; ++i)
        data.bytes.at(prefix + index * 4 + i) =
            char(uint32_t(delta) >> (8 * i));
    };
    auto entry = [&](Record &r, DispatchTable &table, int offset) {
      int origin = at - r.virtual_bases.front()->link_offset;
      auto name =
          &r == &top ? table.symbol : construction_symbol(top, origin, table);
      data.fixups.push_back(
          {prefix + offset, name, layout.address_point(table)});
    };
    construction_entries(part, entry);
    write(0, vbptr_origin(part));
    for (auto field : part.virtual_bases) {
      auto shared = top.virtual_base(field->type->record);
      write(field->vbtable_index, shared->offset - at);
    }
    module.data.push_back(std::move(data));
  });
}

// The link for a virtual base contains its address followed by a table
// pointer for each polymorphic subobject of its non-virtual part.
int table_link(Record &r, DispatchTable &wanted) {
  auto field = wanted.virtual_base;
  int at = field->link_offset + 8;
  for (auto &table : r.tables) {
    if (&table == &wanted)
      break;
    if (table.virtual_base == field)
      at += 8;
  }
  return at;
}

// A different translation unit may define the member and call delete[]
// on an array created by ::new[]. A scalar-only program need not provide
// that definition. Let the linker find it, including in an archive, without
// satisfying any ordinary strong reference to the member with this body.
void optional_array_delete(Context &ctx, ir::Module &module, Function *method,
                           std::unordered_set<string> &emitted) {
  if (!method || !method->owner || method->is_deleted || method->body ||
      method->body_requested() || method->local || method->imported ||
      ctx.dll_imports.contains(method->symbol) ||
      ctx.dll_exports.contains(method->symbol) ||
      !emitted.insert(method->symbol).second)
    return;
  Lower fallback(ctx, module);
  fallback.out.name = method->symbol;
  fallback.out.weak = fallback.out.library_fallback = true;
  CallingConvention convention{module.target};
  for (auto p : method->params)
    fallback.out.params.push_back(convention.parameter(p->type));
  fallback.b.loc = method->loc;
  fallback.b.emit(ir::Trap);
}

// Native Microsoft deleting destructor flags request deallocation (1),
// array destruction (2), and global rather than class deallocation (4).
// The receiver may point into a secondary base of the first element.
string deleting_destructor(Context &ctx, ir::Module &module, Record &r,
                           const string &dispose, int displacement) {
  Lower code(ctx, module);
  code.out.name = dispose + ".deleting." + to_string(displacement);
  code.out.local = true;
  code.out.params = {ir::Ptr, ir::U32};
  code.out.result = ir::Ptr;
  auto &b = code.b;
  b.loc = r.loc;
  int top = code.offset(b.emit(ir::Arg, ir::Ptr), -displacement);
  int flags = b.emit(ir::Arg, ir::U32, {}, 1);
  auto test = [&](int mask) {
    return b.emit(ir::BitAnd, ir::U32, {flags, b.literal(mask, ir::U32)});
  };
  int release = code.cast(test(1), ir::U32, ir::Bool);
  int use_class = b.emit(ir::Eq, ir::Bool, {test(5), b.literal(1, ir::U32)});
  if (r.global_array_deallocation) {
    int array = b.label(), scalar = b.label();
    b.branch(code.cast(test(2), ir::U32, ir::Bool), array, scalar);
    b.mark(array);
    auto bounds = ArrayCookie(module.target, r.type).read(code, top);
    code.destroy_array(top, r.type, bounds.count);
    int deallocate = b.label(), done = b.label();
    b.branch(release, deallocate, done);
    b.mark(deallocate);
    auto method = r.array_deallocation;
    if (method != r.global_array_deallocation) {
      int member = b.label(), global = b.label();
      b.branch(use_class, member, global);
      b.mark(member);
      // Only a caller with a viable usual member may request this form.
      if (method && !method->is_deleted && (!method->local || method->body)) {
        code.release_storage(method, bounds.storage, r.type, bounds.size, true);
        b.jump(done);
      } else
        b.emit(ir::Trap);
      b.mark(global);
    }
    code.release_storage(r.global_array_deallocation, bounds.storage, r.type,
                         bounds.size, true);
    b.mark(done);
    b.emit(ir::Ret, ir::Void, {bounds.storage});
    b.mark(scalar);
  }
  // The complete-object routine already handles class-specific and
  // destroying delete. A zero size indicates storage was released.
  int bytes = b.emit(ir::Call, ir::U64, {top, use_class}, 0, 0, dispose);
  int remaining = code.cast(bytes, ir::U64, ir::Bool);
  int global = b.label(), done = b.label();
  b.branch(b.emit(ir::BitAnd, ir::Bool, {release, remaining}), global, done);
  b.mark(global);
  code.release_storage(r.global_deallocation, top, r.type, bytes, false);
  b.mark(done);
  b.emit(ir::Ret, ir::Void, {top});
  return code.out.name;
}

template <class SlotFixup>
ir::Data table_data(Record &r, DispatchTable &table, const string &destructor,
                    const DispatchLayout &layout, bool eval,
                    const string &deleting, SlotFixup &&slot_fixup,
                    Record *top = nullptr, int origin = 0) {
  auto relative = [&](int delta) {
    if (top)
      if (auto field = r.virtual_at(delta)) {
        auto outer = top->virtual_base(field->type->record);
        return outer->offset - origin + (delta - field->offset);
      }
    return delta;
  };
  auto symbol = top ? construction_symbol(*top, origin, table) : table.symbol;
  int point = layout.address_point(table);
  int header = point + layout.header();
  auto size = point + layout.function(int(table.slots.size()));
  ir::Data d{symbol, string(size, '\0'), 8, true, true};
  auto displacement = relative(table.offset);
  integer_at(d.bytes, header, -displacement);
  d.fixups.push_back({header + 16, info_symbol(r.type), 0});
  // A construction table can use the class's ordinary locator if
  // the receiver has its usual offset or a vtordisp supplies the
  // difference. Otherwise only our signed private header describes it.
  if (layout.microsoft && !eval &&
      (displacement == table.offset || microsoft_cd_offset(r, table)))
    d.fixups.push_back({point - 8, microsoft_locator(table), 0});
  if (!destructor.empty())
    d.fixups.push_back({header + 8, destructor, 0});
  for (size_t i = 0; i < table.slots.size(); ++i) {
    auto slot = table.slots[i];
    auto f = slot.target;
    if (f->dtor && !deleting.empty()) {
      d.fixups.push_back({point + layout.function(int(i)), deleting, 0});
      continue;
    }
    auto method = relative(table.offset + slot.adjustment);
    // Native Microsoft overrides expect the selected subobject at ABI
    // entry. Evaluation calls the body directly with its full object.
    auto adjustment = method - displacement + (eval ? 0 : f->vslot.offset);
    integer_at(d.bytes, point + layout.adjustment(int(i)), adjustment);
    if (!f->pure && !f->is_deleted && (!eval || (f->constant && f->body))) {
      auto delta = layout.caller_adjusts(eval, f->dtor) ? 0 : adjustment;
      d.fixups.push_back(slot_fixup(point + layout.function(int(i)), f,
                                    slot.return_type, delta));
    }
  }
  return d;
}
} // namespace
// Each polymorphic subobject points to its own table.
void emit_tables(Context &ctx, ir::Module &module, bool eval) {
  emit_rtti(ctx, module, eval);
  DispatchLayout layout{ctx};
  std::unordered_set<string> emitted_thunks;
  auto covariant_symbol = [&](Function *f, Ty expected) -> string {
    if (!expected || f->result == expected)
      return f->symbol;
    auto d_cls = f->result->elem->record;
    auto b_cls = expected->elem->record;
    if (d_cls == b_cls)
      return f->symbol;
    int delta = d_cls->offset_to(b_cls, true);
    bool is_virtual = d_cls->virtual_at(delta) != nullptr;
    if (!eval && delta == 0 && !is_virtual)
      return f->symbol;
    string name = ".Lcf.covthunk." + dispatch_key(f->symbol) + "." +
                  dispatch_key(b_cls->name);
    if (emitted_thunks.insert(name).second) {
      Lower thunk(ctx, module, eval);
      thunk.source = f;
      thunk.out.name = name;
      thunk.out.constant = eval;
      thunk.out.local = true;
      thunk.out.result = ir::Ptr;
      CallingConvention abi{module.target, f->vector_call};
      thunk.out.vector_call = abi.convention(*f, ctx.types);
      thunk.b.loc = f->loc;
      thunk.out.params.push_back(ir::Ptr);
      vector<int> args;
      args.push_back(thunk.b.emit(ir::Arg, ir::Ptr));
      for (size_t k = 0; k < f->params.size(); ++k) {
        auto pt = abi.parameter(f->params[k]->type);
        thunk.out.params.push_back(pt);
        args.push_back(thunk.b.emit(ir::Arg, pt, {}, int(k + 1)));
      }
      int ret =
          thunk.b.emit(ir::Call, ir::Ptr, std::move(args), 0, 0, f->symbol);
      thunk.out.code.back().vector_call = thunk.out.vector_call;
      if (ctx.exceptions && !f->no_throw && f->can_propagate)
        thunk.check_exception();
      if (f->result->k == K::Ptr)
        ret = thunk.adjust_pointer(ret, delta, d_cls, b_cls);
      else
        ret = thunk.subobject_address(ret, d_cls, delta, b_cls);
      ret = thunk.base_bounds(ret, expected->elem);
      thunk.b.emit(ir::Ret, ir::Void, {ret});
    }
    return name;
  };
  auto slot_fixup = [&](int offset, Function *f, Ty expected,
                        int adjustment) -> ir::Fixup {
    auto code = covariant_symbol(f, expected);
    if (!adjustment) {
      // A table needs a stable code address. The import library's jump
      // preserves all argument slots, including unnamed variadic ones.
      ir::Fixup fix{offset, code};
      fix.import_thunk = !eval && ctx.dll_imports.contains(code);
      return fix;
    }
    // A caller compiled by MSVC passes the address of the base subobject.
    // Adjust only the receiver and preserve the ABI's hidden result pointer,
    // including the PMF result case where it precedes the receiver.
    string name =
        ".Lcf.thisthunk." + dispatch_key(code) + "." + to_string(adjustment);
    if (!emitted_thunks.insert(name).second)
      return {offset, name};
    auto &thunk = module.functions.emplace_back();
    thunk.name = name;
    thunk.local = true;
    thunk.variadic = f->variadic;
    CallingConvention convention{module.target, f->vector_call};
    thunk.vector_call = convention.convention(*f, ctx.types);
    auto result = convention.result(*f);
    thunk.result = result.type;
    thunk.params.push_back(ir::Ptr);
    if (result.hidden)
      thunk.params.push_back(ir::Ptr);
    for (auto p : f->params)
      thunk.params.push_back(convention.parameter(p->type));
    ir::Builder b{thunk};
    b.loc = f->loc;
    b.emit(ir::AdjustThis, ir::Void, {}, adjustment,
           result.hidden && !result.after_this, code);
    return {offset, name};
  };
  for (auto &r : ctx.records) {
    if (!r.complete)
      continue;
    if (layout.microsoft && !r.virtual_bases.empty())
      emit_vbtables(module, r, layout);
    if (!r.polymorphic())
      continue;
    string destructor;
    if (r.virtual_destructor && !r.abstract) {
      destructor = ".Lcf.dispose." + dispatch_key(r.name);
      Lower thunk(ctx, module, eval);
      thunk.out.name = destructor;
      thunk.out.constant = eval;
      thunk.out.local = true;
      thunk.out.params = {ir::Ptr, ir::Bool};
      thunk.out.result = ir::U64;
      auto &b = thunk.b;
      b.loc = r.loc;
      int top = b.emit(ir::Arg, ir::Ptr);
      int release = b.emit(ir::Arg, ir::Bool, {}, 1);
      int bytes = b.literal(r.type->size(), ir::U64);
      auto method = r.deallocation;
      if (method && method->owner) {
        int deleting = b.label(), ordinary = b.label();
        b.branch(release, deleting, ordinary);
        b.mark(deleting);
        if (!delete_form(method, ctx.types).destroying) {
          thunk.destroy(top, r.type);
          if (thunk.checked)
            thunk.external("__cf_retire", ir::Void, {top, bytes});
        }
        thunk.release_storage(method, top, r.type, bytes, false);
        b.emit(ir::Ret, ir::Void, {b.literal(0, ir::U64)});
        b.mark(ordinary);
      }
      thunk.destroy(top, r.type);
      b.emit(ir::Ret, ir::Void, {bytes});
    }
    if (layout.microsoft_deletion(eval) && !destructor.empty())
      optional_array_delete(ctx, module, r.array_deallocation, emitted_thunks);
    for (auto &table : r.tables) {
      string deleting;
      if (layout.microsoft_deletion(eval) && !destructor.empty() &&
          DispatchLayout::destructor_index(table) >= 0)
        deleting =
            deleting_destructor(ctx, module, r, destructor, table.offset);
      module.data.push_back(
          table_data(r, table, destructor, layout, eval, deleting, slot_fixup));
    }
    embedded(r, [&](Record &part, int origin) {
      if (&part == &r)
        return;
      for (auto &table : part.tables)
        if (table.virtual_base)
          module.data.push_back(table_data(part, table, {}, layout, eval, {},
                                           slot_fixup, &r, origin));
    });
  }
}

void Lower::link_bases(int p, Record *top) {
  if (top->virtual_bases.empty())
    return;
  if (DispatchLayout{ctx}.microsoft)
    vbtables(*top, [&](Record &r, int at) {
      int storage = packed(packed(p, top->packing), r.packing);
      int address =
          b.emit(ir::Addr, ir::Ptr, {}, 0, 0, vbtable_symbol(*top, at));
      address = offset(address, vbtable_prefix(r));
      b.emit(ir::Store, ir::Void, {offset(storage, at), address});
    });
  embedded(*top, [&](Record &r, int origin) {
    if (r.has_vbptr())
      return;
    int storage = packed(packed(p, top->packing), r.packing);
    for (auto base : r.virtual_bases) {
      auto shared = top->virtual_base(base->type->record);
      b.emit(ir::Store, ir::Void,
             {offset(storage, origin + base->link_offset),
              field_address(p, shared)});
    }
    for (auto &table : r.tables) {
      if (!table.virtual_base)
        continue;
      auto name =
          &r == top ? table.symbol : construction_symbol(*top, origin, table);
      auto address = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, name);
      address = offset(address, DispatchLayout{ctx}.address_point(table));
      b.emit(ir::Store, ir::Void,
             {offset(storage, origin + table_link(r, table)), address});
    }
  });
}

// Zero-initialize ordinary storage without overwriting the links that
// the complete constructor established for this and nested subobjects.
void Lower::zero_base(int p, Record *r) {
  int begin = 0;
  auto clear = [&](int end) {
    if (end > begin)
      b.emit(ir::Fill, ir::Void, {offset(p, begin), b.literal(0, ir::U8)},
             end - begin);
  };
  if (r->has_vbptr()) {
    // Preserve every distinct embedded vbptr. The shared bases after
    // base_size() belong to the complete object, outside this operation.
    vector<int> links;
    vbtables(*r, [&](Record &, int at) {
      if (at < r->base_size())
        links.push_back(at);
    });
    std::ranges::sort(links);
    for (int at : links) {
      clear(at);
      begin = at + 8;
    }
    clear(r->base_size());
    return;
  }
  for (auto edge : r->bases) {
    auto sub = edge->type->record;
    if (edge->is_virtual_base || sub->virtual_bases.empty())
      continue;
    clear(edge->offset);
    zero_base(offset(p, edge->offset), sub);
    begin = edge->offset + sub->base_size();
  }
  clear(r->virtual_bases.front()->link_offset);
}

// VBTable entries are signed byte displacements relative to the
// address of the vbptr, including a base shared at a lower address.
int Lower::vbtable_address(int field, int slot, Ty type) {
  int table = b.emit(ir::Load, ir::Ptr, {field});
  int entry = b.emit(ir::Add, ir::Ptr, {table, slot});
  int delta = cast(b.emit(ir::Load, ir::I32, {entry}), ir::I32, ir::I64);
  // The shared base need not be inside the arm's non-virtual part.
  // This is a change of subobject, not arithmetic on the arm pointer.
  if (checked || ctx.opt.source_run) {
    string name = "__cf_virtual_base";
    if (eval && type)
      name += "$" + similar_type_id(type);
    return external(name, ir::Ptr, {field, delta});
  }
  return b.emit(ir::Add, ir::Ptr, {field, delta});
}

int Lower::subobject_address(int p, const Record *source, int delta,
                             const Record *target) {
  if (source) {
    p = packed(p, source->packing);
    if (auto base = source->virtual_at(delta, target)) {
      int field = offset(p, base->link_offset);
      int address =
          base->vbtable_index
              ? vbtable_address(field,
                                b.literal(4 * base->vbtable_index, ir::I64),
                                base->type)
              : b.emit(ir::Load, ir::Ptr, {field});
      return offset(address, delta - base->offset);
    }
  }
  return offset(p, delta);
}

int Lower::base_bounds(int p, Ty type) {
  int bytes = base_extent(type, ctx.opt.target);
  if (!eval && (!checked || bytes == type->size()))
    return p;
  // A base excludes shared storage and can omit final alignment
  // padding. Pointer arithmetic still uses the complete object size.
  vector<int> args{p, b.literal(bytes, ir::U64)};
  if (bytes < type->size())
    args.push_back(b.literal(type->size(), ir::U64));
  return external("__cf_upcast", ir::Ptr, std::move(args));
}

// A vtable displacement describes a change of subobject, not pointer
// arithmetic within the base. Recover the dynamic object's range before
// adjusting to the final overrider. Native code needs just one addition.
int Lower::virtual_address(int p, int table, int adjustment) {
  bool interpreted = checked || ctx.opt.source_run;
  if (!interpreted && adjustment)
    return b.emit(ir::Add, ir::Ptr, {p, adjustment});
  int header = offset(table, DispatchLayout{ctx}.header());
  int delta = b.emit(ir::Load, ir::I64, {header});
  if (!interpreted)
    return b.emit(ir::Add, ir::Ptr, {p, delta});
  int info = b.emit(ir::Load, ir::Ptr, {offset(header, 16)});
  int top;
  if (eval) {
    int name = b.emit(ir::Load, ir::Ptr, {offset(info, 8)});
    top = external("__cf_dynamic_top", ir::Ptr, {p, delta, name});
  } else {
    int size = b.emit(ir::Load, ir::U64, {offset(info, 16)});
    top = external("__cf_adjust_base", ir::Ptr, {p, delta, size});
  }
  if (!adjustment)
    return top;
  // The overrider can belong to shared storage outside the current
  // constructor's non-virtual part. Its entry will verify the actual
  // declaring class and establish the corresponding bounds.
  if (eval)
    return external("__cf_virtual_base", ir::Ptr, {p, adjustment});
  int position = b.emit(ir::Sub, ir::I64, {adjustment, delta});
  return b.emit(ir::Add, ir::Ptr, {top, position});
}

// A cross-cast or an inherited final overrider can designate another
// base instead of the complete object. Constrain its address again.
int Lower::dynamic_target(int p, Ty type) {
  if (!eval)
    return p;
  return external("__cf_dynamic_target$" + similar_type_id(type), ir::Ptr, {p});
}

void Lower::set_dynamic_type(int p, Record *r) {
  if (!r->polymorphic())
    return;
  int vbt = 0;
  int prefix = 0;
  if (r->has_vbptr() && r->tables.back().virtual_base) {
    auto link = r->virtual_bases.front()->link_offset;
    int field = offset(packed(p, r->packing), link);
    vbt = b.emit(ir::Load, ir::Ptr, {field});
    if (auto parent = vbptr_base(*r))
      prefix = vbtable_prefix(*parent);
    for (auto base : r->virtual_bases) {
      if (!base->vtordisp)
        continue;
      // Compare the position in this complete object with the position
      // expected by the constructor or destructor currently executing.
      int index = 4 * base->vbtable_index;
      int actual = b.emit(ir::Load, ir::I32, {offset(vbt, index)});
      int expected = b.literal(base->offset - link, ir::I32);
      int delta = b.emit(ir::Sub, ir::I32, {actual, expected});
      int start = vbtable_address(field, b.literal(index, ir::I64));
      b.emit(ir::Store, ir::Void, {offset(start, -4), delta});
    }
  }
  // A novtable interface retains its vfptr layout and any vtordisp
  // adjustments. Its own constructors and destructors leave the vfptrs
  // alone. A derived class installs its tables in the usual way.
  if (r->novtable)
    return;
  for (auto &table : r->tables) {
    int address;
    if (!table.virtual_base) {
      address = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, table.symbol);
      address = offset(address, DispatchLayout{ctx}.address_point(table));
    } else if (vbt) {
      prefix += 8;
      address = b.emit(ir::Load, ir::Ptr, {offset(vbt, -prefix)});
    } else {
      address = b.emit(ir::Load, ir::Ptr,
                       {offset(packed(p, r->packing), table_link(*r, table))});
    }
    b.emit(ir::Store, ir::Void,
           {subobject_address(p, r, table.offset), address});
  }
}
int Lower::adjust_pointer(int pointer, int64_t delta, const Record *source,
                          const Record *target) {
  if (!delta)
    return source ? packed(pointer, source->packing) : pointer;
  // A null pointer remains null under a base pointer conversion.
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, pointer});
  int nonnull = b.label(), done = b.label();
  b.branch(cast(pointer, ir::Ptr, ir::Bool), nonnull, done);
  b.mark(nonnull);
  b.emit(ir::Store, ir::Void,
         {slot, subobject_address(pointer, source, int(delta), target)});
  b.jump(done);
  b.mark(done);
  return b.emit(ir::Load, ir::Ptr, {slot});
}
} // namespace cf::front
