#include "front/allocation.hpp"
#include "front/lower.hpp"

namespace cf::front {
namespace {
void integer_at(string &bytes, size_t pos, int64_t n) {
  for (size_t i = 0; i < 8; ++i)
    bytes.at(pos + i) = char(uint64_t(n) >> (8 * i));
}
} // namespace
// Each polymorphic subobject points to its own table. The first words
// describe its complete object, followed by pairs of function pointers
// and signed this-adjustments. All relocations use the target data model.
void emit_tables(Context &ctx, ir::Module &module, bool eval) {
  emit_rtti(ctx, module, eval);
  for (auto &r : ctx.records) {
    if (!r.complete || !r.polymorphic())
      continue;
    string destructor;
    if (r.virtual_destructor && !r.abstract) {
      destructor = ".Lcf.dispose." + hex_bytes(r.name);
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
    for (auto &table : r.tables) {
      ir::Data d{table.symbol, string(24 + 16 * table.slots.size(), '\0'), 8,
                 true, true};
      integer_at(d.bytes, 0, -table.offset);
      d.fixups.push_back({16, info_symbol(r.type), 0});
      if (!destructor.empty())
        d.fixups.push_back({8, destructor, 0});
      for (size_t i = 0; i < table.slots.size(); ++i) {
        auto slot = table.slots[i];
        auto f = slot.target;
        int offset = int(24 + 16 * i);
        if (!f->pure && !f->is_deleted && (!eval || (f->constant && f->body)))
          d.fixups.push_back({offset, f->symbol, 0});
        integer_at(d.bytes, offset + 8, slot.adjustment);
      }
      module.data.push_back(std::move(d));
    }
  }
}
void Lower::set_dynamic_type(int p, Record *r) {
  for (auto &table : r->tables) {
    int address = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, table.symbol);
    b.emit(ir::Store, ir::Void, {offset(p, table.offset), address});
  }
}
int Lower::adjust_pointer(int pointer, int64_t delta) {
  if (!delta)
    return pointer;
  // A null pointer remains null under a base pointer conversion.
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, pointer});
  int nonnull = b.label(), done = b.label();
  b.branch(cast(pointer, ir::Ptr, ir::Bool), nonnull, done);
  b.mark(nonnull);
  b.emit(ir::Store, ir::Void, {slot, offset(pointer, delta)});
  b.jump(done);
  b.mark(done);
  return b.emit(ir::Load, ir::Ptr, {slot});
}
} // namespace cf::front
