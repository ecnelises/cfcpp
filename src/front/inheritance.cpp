#include "front/dispatch.hpp"
#include "front/layout.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
void Parser::base_clause(Record *r) {
  if (r->is_union || r->complete || !r->bases.empty())
    diagnostic(r->loc, "invalid base clause", "E.class.base");
  // [basic.scope.class], [class.access.general] A base-clause belongs
  // to the derived class, including in an out-of-class definition of
  // a private nested class. Use it for both lookup and access.
  struct RestoreOwner {
    Record *&slot;
    Record *previous;
    ~RestoreOwner() { slot = previous; }
  } restore{owner, owner};
  owner = r;
  do {
    auto loc = peek().loc;
    attributes();
    auto values = std::exchange(annotations, {});
    auto access = r->is_class ? Access::Private : Access::Public;
    bool is_virtual = false, explicit_access = false;
    while (is("virtual") || is("public") || is("protected") || is("private")) {
      if (take("virtual")) {
        if (is_virtual)
          diagnostic(loc, "duplicate virtual specifier", "E.class.base");
        is_virtual = true;
        continue;
      }
      if (explicit_access)
        diagnostic(loc, "multiple access specifiers for base", "E.class.base");
      explicit_access = true;
      auto label = pop();
      access = label.is("public")      ? Access::Public
               : label.is("protected") ? Access::Protected
                                       : Access::Private;
    }
    auto first = pos;
    Spec spec;
    // [class.derived] The class name in a base-specifier uses
    // type-only lookup, including the name of a simple-template-id.
    Ty t = specifiers(spec, SpecifierUse::Type, false, LookupKind::TypeOnly);
    auto base = add_base(r, t, loc, access, is_virtual);
    base->dependent_base =
        std::ranges::any_of(std::span(tokens).subspan(first, pos - first),
                            &Token::template_parameter);
    attach_annotations(values, base);
  } while (take(","));
  if (!is("{"))
    error("expected a class definition after base clause");
  finish_bases(r);
}

Variable *Parser::add_base(Record *r, Ty t, const Loc &loc, Access access,
                           bool is_virtual) {
  if (!t->object() || t->incomplete() || t->record->is_union)
    diagnostic(loc, "base must be a complete non-union class", "E.class.base");
  if (t->record->is_final)
    diagnostic(loc, "cannot derive from final class '" + t->name + "'",
               "E.class.final");
  for (auto b : r->bases)
    if (b->type->plain == t->plain)
      diagnostic(loc, "duplicate direct base '" + t->name + "'",
                 "E.class.base");
  check_exposure(loc, t, false, r);
  auto base = ctx.variable(unqualified(t->name), t, loc, Storage::Field);
  base->is_base = true;
  base->owner = r;
  base->access = access;
  base->is_virtual_base = is_virtual;
  align_base(*r, *base);
  r->bases.push_back(base);
  if (!is_virtual) {
    base->offset = int(align_up(r->size, base->alignment));
    auto bytes = t->record->base_size();
    if (int64_t(base->offset) + bytes > INT_MAX / 2)
      diagnostic(loc, "class size exceeds implementation limit");
    r->size = base->offset + bytes;
    r->fields.push_back(base);
  }
  return base;
}

void Parser::finish_bases(Record *r) {
  // [class.base.init] The inherited lists are already in depth-first,
  // left-to-right order. The first encounter owns the one initializer.
  auto include_base = [&](Variable *edge) {
    auto type = edge->type;
    if (r->virtual_base(type->record))
      return;
    for (auto direct : r->bases)
      if (direct->is_virtual_base && direct->type == type) {
        r->virtual_bases.push_back(direct);
        return;
      }
    auto base = ctx.variable(edge->name, type, edge->loc, Storage::Field);
    base->owner = r;
    base->is_base = base->is_virtual_base = true;
    align_base(*r, *base);
    r->virtual_bases.push_back(base);
  };
  for (auto direct : r->bases) {
    for (auto v : direct->type->record->virtual_bases)
      include_base(v);
    if (direct->is_virtual_base)
      include_base(direct);
  }
  r->fields.insert(r->fields.begin(), r->virtual_bases.begin(),
                   r->virtual_bases.end());
}

Variable *Record::virtual_base(const Record *base) const {
  for (auto field : virtual_bases)
    if (field->type->record == base)
      return field;
  return nullptr;
}


namespace {
// Keep a path relative to the last virtual edge it traverses. Paths to
// the same virtual subobject join, with access through either path.
// Coincident byte offsets alone cannot identify a shared subobject.
struct BasePath {
  const Record *shared = nullptr;
  int delta = -1;
  bool accessible = true;
};
BasePath find_base(const Record *source, const Record *target) {
  if (source == target)
    return {nullptr, 0};
  BasePath result;
  for (auto edge : source->bases) {
    auto parent = edge->type->record;
    auto path = find_base(parent, target);
    if (path.delta == -1)
      continue;
    if (path.delta == -2)
      return path;
    if (!path.shared) {
      if (edge->is_virtual_base)
        path.shared = parent;
      else
        path.delta += edge->offset;
    }
    path.accessible &= edge->access == Access::Public;
    if (result.delta < 0)
      result = path;
    else if (path.shared && path.shared == result.shared &&
             path.delta == result.delta)
      result.accessible |= path.accessible;
    else
      return {nullptr, -2};
  }
  return result;
}
} // namespace

// Negative results distinguish absent, ambiguous and inaccessible bases.
int Record::offset_to(const Record *target, bool public_only) const {
  auto path = find_base(this, target);
  if (path.delta < 0)
    return path.delta;
  if (public_only && !path.accessible)
    return -3;
  if (path.shared) {
    auto base = virtual_base(path.shared);
    if (!base)
      return -1;
    return base->offset + path.delta;
  }
  return path.delta;
}
// Distinct virtual bases can share one offset. An adjustment to a
// particular type must follow its path, even if the two bases have
// different displacements in another most-derived object.
Variable *Record::virtual_at(int displacement, const Record *target) const {
  if (virtual_bases.empty() || displacement < base_size())
    return nullptr;
  if (target) {
    if (auto direct = virtual_base(target);
        direct && direct->offset == displacement)
      return direct;
    auto path = find_base(this, target);
    if (!path.shared)
      return nullptr;
    auto field = virtual_base(path.shared);
    return field && field->offset + path.delta == displacement ? field
                                                               : nullptr;
  }
  // Untyped probes (such as a vfptr inside a virtual base) prefer
  // a base that contributes storage at the requested address.
  Variable *empty = nullptr;
  for (auto field : virtual_bases) {
    auto t = field->type;
    if (displacement < field->offset ||
        displacement - field->offset >= t->record->base_size())
      continue;
    if (!field->vbtable_index || !empty_class(t))
      return field;
    if (displacement == field->offset)
      empty = field;
  }
  return empty;
}

namespace {
bool overrides(Function *f, Function *base) {
  if (f->dtor || base->dtor)
    return f->dtor && base->dtor;
  if (unqualified(f->name) != unqualified(base->name) || f->explicit_object() ||
      f->is_const != base->is_const || f->is_volatile != base->is_volatile ||
      f->ref_qualifier != base->ref_qualifier ||
      f->params.size() != base->params.size() || f->variadic != base->variadic)
    return false;
  for (size_t i = 0; i < f->params.size(); ++i)
    if (f->params[i]->type->plain != base->params[i]->type->plain)
      return false;
  return true;
}

bool covariant_return(const Record *current, Ty base_ret, Ty derived_ret,
                      bool &needs_adjustment) {
  needs_adjustment = false;
  if (base_ret == derived_ret)
    return true;
  if (base_ret->k != derived_ret->k ||
      (base_ret->k != K::Ptr && base_ret->k != K::Ref &&
       base_ret->k != K::RRef))
    return false;
  auto b_cls = base_ret->elem;
  auto d_cls = derived_ret->elem;
  if (!b_cls || !d_cls || !b_cls->object() || !d_cls->object())
    return false;
  if ((d_cls->is_const && !b_cls->is_const) ||
      (d_cls->is_volatile && !b_cls->is_volatile))
    return false;
  if (d_cls->plain == b_cls->plain)
    return true;
  if (d_cls->record != current && !d_cls->record->complete)
    return false;
  int delta = d_cls->record->offset_to(b_cls->record, true);
  if (delta < 0)
    return false;
  needs_adjustment = delta != 0 || d_cls->record->virtual_at(delta) != nullptr;
  return true;
}

// An override keeps its inherited table on Microsoft x64, even if that
// table resides inside a virtual base. Only a new virtual function
// (including a newly virtual destructor) needs another vfptr.
bool introduces_vfptr(const Record &r) {
  for (auto f : r.methods) {
    if (!f->is_virtual)
      continue;
    bool inherited = false;
    for (auto edge : r.bases)
      for (auto &table : edge->type->record->tables)
        for (auto &slot : table.slots)
          if (overrides(f, slot.target))
            inherited = true;
    if (!inherited)
      return true;
  }
  return false;
}

// The default /vd1 layout preserves the displacement requirements of
// every base. An override first declared here may also need one if a
// user-provided constructor or destructor can call it during this phase.
// A destructor by itself never triggers a construction displacement.
void construction_displacements(Record &r) {
  bool provided =
      r.has_provided_constructor_template ||
      std::ranges::any_of(r.methods, [](auto f) {
        return (f->ctor || f->dtor) && !f->defaulted_first() && !f->is_deleted;
      });
  for (auto edge : r.bases)
    for (auto field : edge->type->record->virtual_bases)
      if (field->vtordisp)
        r.virtual_base(field->type->record)->vtordisp = true;
  if (!provided)
    return;
  for (auto field : r.virtual_bases)
    for (auto &table : field->type->record->tables)
      if (!table.virtual_base)
        for (auto &slot : table.slots)
          if (!slot.target->dtor)
            for (auto f : r.methods)
              if (overrides(f, slot.target))
                field->vtordisp = true;
}
} // namespace

void Record::layout_dispatch(Target target) {
  const bool microsoft = target.windows_x64() && target.abi == Target::MSVC;
  int pointer_align = packing ? std::min(8, int(packing)) : 8;
  bool dynamic =
      std::ranges::any_of(methods, [](auto f) { return f->is_virtual; });
  for (auto base : bases) {
    auto r = base->type->record;
    dynamic |= r->polymorphic();
    virtual_destructor |= r->virtual_destructor;
  }
  auto first = std::ranges::find(bases, false, &Variable::is_virtual_base);
  bool primary = first != bases.end() && (*first)->type->record->polymorphic();
  bool vbptr = microsoft && !virtual_bases.empty();
  if (vbptr ||
      (microsoft && !bases.empty() && (dynamic || !standard_layout(type))))
    primary = place_microsoft_bases(*this, target);
  if (vbptr)
    construction_displacements(*this);
  if (dynamic && !primary && (!vbptr || introduces_vfptr(*this))) {
    // This record introduces its own primary dispatch pointer.
    align = std::max(pointer_align, align);
    auto shift = std::max(8, align);
    for (auto field : fields)
      field->offset += shift;
    if (vbptr)
      for (auto field : virtual_bases)
        field->link_offset += shift;
    for (auto &entry : padding)
      entry.second->offset += shift;
    size += shift;
    tables.emplace_back();
  }
  // An embedded subobject omits the shared storage. Private links
  // include one construction table pointer per polymorphic subobject.
  if (!virtual_bases.empty()) {
    if (!vbptr) {
      align = std::max(align, pointer_align);
      size = int(align_up(size, pointer_align));
      for (auto field : virtual_bases) {
        field->link_offset = size;
        size += 8;
        for (auto &table : field->type->record->tables)
          if (!table.virtual_base)
            size += 8;
      }
    }
    place_virtual_bases(*this, target);
  }
  for (auto base : bases) {
    if (base->is_virtual_base)
      continue;
    for (auto inherited : base->type->record->tables) {
      if (inherited.virtual_base)
        continue;
      inherited.offset += base->offset;
      tables.push_back(std::move(inherited));
    }
  }
  // A shared table needs one final overrider, chosen from every direct
  // base. An overriding member of this class can resolve a sibling tie.
  vector<std::pair<size_t, size_t>> conflicts;
  for (auto field : virtual_bases) {
    for (auto table : field->type->record->tables) {
      if (table.virtual_base)
        continue;
      table.virtual_base = field;
      int within = table.offset;
      table.offset += field->offset;
      // Extra covariant slots introduced by an intermediate class
      // follow the original entries of this shared vfptr.
      auto rebase = [&](Variable *edge, const DispatchTable &source,
                        const DispatchSlot &slot) {
        auto parent = edge->type->record;
        int position = source.offset + slot.adjustment;
        if (auto through = parent->virtual_at(position))
          position = virtual_base(through->type->record)->offset + position -
                     through->offset;
        else
          position += edge->offset;
        return position - table.offset;
      };
      vector<std::pair<Variable *, const DispatchTable *>> parents;
      for (auto edge : bases) {
        auto parent = edge->type->record;
        auto shared = parent->virtual_base(field->type->record);
        if (!shared)
          continue;
        for (auto &source : parent->tables) {
          if (source.virtual_base != shared ||
              source.offset != shared->offset + within)
            continue;
          parents.emplace_back(edge, &source);
          if (microsoft)
            while (table.slots.size() < source.slots.size()) {
              auto slot = source.slots[table.slots.size()];
              slot.adjustment = rebase(edge, source, slot);
              table.slots.push_back(slot);
            }
        }
      }
      for (size_t i = 0; i < table.slots.size(); ++i) {
        auto &slot = table.slots[i];
        bool conflict = false;
        for (auto [edge, source] : parents) {
          if (i >= source->slots.size())
            continue;
          auto inherited = source->slots[i];
          auto candidate = inherited.target;
          if (candidate == slot.target)
            continue;
          if (slot.target->owner->offset_to(candidate->owner, false) >= 0)
            continue;
          if (candidate->owner->offset_to(slot.target->owner, false) < 0) {
            conflict = true;
            continue;
          }
          slot = {candidate, rebase(edge, *source, inherited),
                  slot.return_type};
        }
        if (conflict)
          conflicts.emplace_back(tables.size(), i);
      }
      tables.push_back(std::move(table));
    }
  }
  auto append_slot = [&](Function *f) {
    auto &slots = tables.front().slots;
    f->vslot = {int(slots.size()), 0};
    slots.push_back({f, 0, f->result});
  };
  Map<Overloads> introduced;
  for (auto f : methods) {
    DispatchTable *covariant = nullptr;
    bool matched = false;
    for (auto &table : tables)
      for (size_t i = 0; i < table.slots.size(); ++i) {
        auto &slot = table.slots[i];
        auto parent = slot.target;
        if (parent->owner == this || !overrides(f, parent))
          continue;
        if (parent->is_final)
          fail(f->loc, "cannot override final member '" + parent->name + "'",
               "E.virtual.final");
        auto expected_ret =
            slot.return_type ? slot.return_type : parent->result;
        bool parent_adj = false, slot_adj = false;
        if (f->is_static || f->vector_call != parent->vector_call ||
            !covariant_return(this, parent->result, f->result, parent_adj) ||
            !covariant_return(this, expected_ret, f->result, slot_adj) ||
            (slot_adj && f->variadic) ||
            (parent->no_throw && !f->no_throw &&
             (!f->dtor || f->explicit_noexcept)))
          fail(f->loc, "incompatible override of '" + parent->name + "'",
               "E.virtual.signature");
        matched = true;
        if (f->contracts)
          fail(f->loc, "virtual override with contract specifiers",
               "E.contract.function");
        f->is_virtual = true;
        // A Microsoft override may use an inherited secondary vfptr
        // without acquiring a second slot in the primary table. Prefer
        // the first such base in layout order. Other bases use thunks.
        if (microsoft && table.virtual_base && slot_adj && !covariant)
          covariant = &table;
        if (!slot_adj && !(covariant == &table && f->result != expected_ret) &&
            (!table.offset || (microsoft && !f->dtor && f->vslot.index < 0)))
          f->vslot = {int(i), table.offset};
        slot = {f, -table.offset, expected_ret};
      }
    if (f->is_override && !matched)
      fail(f->loc,
           "member '" + f->name + "' does not override a virtual function",
           "E.virtual.override");
    if (!f->is_virtual && (f->is_final || f->pure))
      fail(f->loc, "member must be virtual", "E.virtual.member");
    if (!f->is_virtual)
      continue;
    if (f->dtor)
      virtual_destructor = true;
    // A deleting destructor thunk receives the secondary base. The
    // ordinary destructor body itself always receives the complete object.
    if (microsoft && matched && f->dtor)
      continue;
    if (f->vslot.index < 0 && covariant) {
      f->vslot = {int(covariant->slots.size()), covariant->offset};
      covariant->slots.push_back({f, -covariant->offset, f->result});
    }
    if (f->vslot.index < 0) {
      if (microsoft)
        introduced[f->name].push_back(f);
      else
        append_slot(f);
    }
  }
  // Microsoft orders the new slots by the first declaration of each
  // name (including nonvirtual members and overrides), then in reverse
  // declaration order within an overload set. Inherited slots stay put.
  if (!introduced.empty())
    for (auto f : methods) {
      auto it = introduced.find(f->name);
      if (it == introduced.end())
        continue;
      auto &group = it->second;
      for (size_t i = group.size(); i > 0; --i)
        append_slot(group[i - 1]);
      group.clear();
    }
  for (auto [table, index] : conflicts) {
    auto target = tables[table].slots[index].target;
    if (target->owner != this && !target->dtor)
      fail(loc, "no unique final overrider for '" + target->name + "'",
           "E.virtual.overrider");
  }
  for (auto &table : tables) {
    table.symbol =
        ".Lcf.vtable." + dispatch_key(name) + "." + to_string(table.offset);
    for (auto &slot : table.slots)
      if (slot.target->pure &&
          (!slot.target->dtor || slot.target->owner == this))
        abstract = true;
  }
}

Expr Parser::base_cast(Expr e, Ty target, int delta) {
  auto result = ctx.make(N::Cast, e->loc, target, {e}, "base");
  result->bits = uint64_t(delta);
  if (target->object()) {
    result->lvalue = e->lvalue;
    result->xvalue = !result->lvalue;
  }
  return result;
}
} // namespace cf::front
