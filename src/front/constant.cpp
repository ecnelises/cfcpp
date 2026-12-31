#include "front/calling.hpp"
#include "front/immediate.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/pp.hpp"
#include "front/reflection.hpp"
#include "front/temporary.hpp"
#include "front/union.hpp"
#include "ir/link.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <unordered_set>

namespace cf::front {
namespace {
// [expr.static.cast] Recover the range for the actual derived object.
// A successful cast to an array element also recovers the array bounds.
// The evaluator resolves active union alternatives before this walk.
using ObjectRange = std::optional<ir::ObjectRange>;
ObjectRange class_at(const Target &target, Ty t, size_t offset,
                     string_view name, size_t start = 0, bool as_base = false) {
  if (!t || t->incomplete() || t->size() <= 0)
    return {};
  size_t extent = as_base ? base_extent(t, target) : t->size();
  if (offset > extent)
    return {};
  if (t->array()) {
    size_t stride = t->elem->size();
    size_t index = offset - offset % stride;
    if (index == offset && index) {
      // An empty virtual base can be placed at the boundary between
      // two elements, including the end of the whole array.
      if (auto tail =
              class_at(target, t->elem, stride, name, start + index - stride);
          tail && !tail->size)
        return tail;
    }
    if (offset == extent)
      return {};
    if (index == offset && t->elem->object() && t->elem->plain->name == name)
      return ir::ObjectRange{start, size_t(t->size())};
    return class_at(target, t->elem, offset - index, name, start + index);
  }
  if (!t->object())
    return {};
  if (!offset && t->plain->name == name)
    return ir::ObjectRange{start, extent,
                           extent < size_t(t->size()) ? t->size() : 0};
  if (t->record->is_union)
    return {};
  auto find = [&](const auto &fields) -> ObjectRange {
    for (auto field : fields)
      if (!(as_base && field->is_virtual_base) && !field->is_bit_field() &&
          !field->type->ref() && size_t(field->offset) <= offset)
        if (auto result = class_at(target, field->type, offset - field->offset,
                                   name, start + field->offset, field->is_base))
          return result;
    return {};
  };
  if (auto result = find(t->record->fields))
    return result;
  // Only the complete object's layout says where shared storage lives.
  return as_base ? ObjectRange{} : find(t->record->virtual_bases);
}

// Region identifiers for class objects are hex-encoded type names. The
// element of a multidimensional array can itself carry a bound.
Ty region_type(const Context &ctx, string_view id) {
  if (id.empty())
    return nullptr;
  if (id.starts_with("a") && id.contains('.')) {
    for (auto &type : ctx.types.pool)
      if (type.array() && similar_type_id(type.plain) == id)
        return type.plain;
    return nullptr;
  }
  if (id.size() % 2 ||
      id.find_first_not_of("0123456789abcdef") != string_view::npos)
    return nullptr;
  auto name = unhex(id);
  for (auto &record : ctx.records)
    if (record.complete && record.type && record.type->plain->name == name)
      return record.type;
  for (auto &type : ctx.types.pool)
    if (type.array() && type.plain->name == name)
      return type.plain;
  return nullptr;
}

using Maybe = std::optional<Constant>;
Maybe quick(Expr e) {
  if (!e)
    return {};
  if (e->type && e->type->member_function())
    return {};
  auto t = e->type ? e->type->ir_type() : ir::Void;
  switch (e->kind) {
  case N::MemberAddress:
  case N::Literal:
    return Constant{e->bits};
  case N::Name:
    if (e->children.empty() && e->var->folded && !e->type->is_volatile)
      return quick(e->var->folded);
    return {};
  case N::IsConstant:
    return Constant{1};
  case N::ConstantAddress:
    return Constant{0, e->text, int64_t(e->bits), e->address_packing};
  case N::Address: {
    auto child = e->arg();
    if (child->kind == N::String)
      return Constant{0, child->text};
    // The address of a reference expression designates its referent,
    // never the storage used to implement the reference itself.
    if (child->kind == N::Name && child->children.empty() &&
        child->var->storage == Storage::Global && !child->var->thread_storage &&
        !child->var->type->ref())
      return Constant{0, child->var->symbol};
    if (child->kind == N::Function && child->fn && child->children.empty())
      return Constant{0, child->fn->symbol};
    return {};
  }
  case N::Cast:
  case N::Unary: {
    if (e->text == "member-adjust" || e->text == "reinterpret" ||
        (e->text == "member-bool" && e->arg()->type->ms_data_member()) ||
        (e->kind == N::Cast && e->type->ptr() && !e->type->void_pointer() &&
         e->arg()->type->void_pointer()))
      return {};
    auto a = quick(e->arg());
    if (!a)
      return {};
    if (!a->address.empty()) {
      if (e->kind == N::Cast && e->type->ptr() &&
          e->arg()->type->plain == e->type->plain)
        return a;
      return {};
    }
    if (e->text == "+")
      return a;
    if (e->text == "!")
      return Constant{uint64_t(!a->bits)};
    if (!a->bits && (e->text == "clz.nonzero" || e->text == "ctz.nonzero"))
      return {};
    if (e->text == "clz.sign" && (a->bits >> (8 * ir::size(t) - 1)))
      a->bits = ir::normalize(~a->bits, t);
    auto op = e->kind == N::Cast ? ir::Cast : unary_operation(e->text);
    auto bits =
        ir::evaluate(op, e->arg()->type->ir_type(), t, a->bits, 0, true);
    if (bits)
      return Constant{*bits};
    return {};
  }
  case N::Conditional: {
    auto c = quick(e->arg());
    if (c && c->address.empty())
      return quick(e->arg(c->bits ? 1 : 2));
    return {};
  }
  case N::Binary: {
    if (e->text == "<=>" ||
        (e->arg()->type->member() && (e->text == "==" || e->text == "!=")))
      return {};
    auto a = quick(e->arg());
    if (!a)
      return {};
    if (e->text == "&&" && !a->bits)
      return Constant{0};
    if (e->text == "||" && a->bits)
      return Constant{1};
    auto b = quick(e->arg(1));
    if (!b)
      return {};
    if (e->text == "," || e->text == "&&" || e->text == "||")
      return b;
    if (!a->address.empty() || !b->address.empty() || e->arg()->type->ptr())
      return {};
    auto op = operation(e->text);
    auto bits =
        ir::evaluate(op, e->arg()->type->ir_type(), t, a->bits, b->bits, true);
    if (bits)
      return Constant{*bits};
    return {};
  }
  default:
    return {};
  }
}
bool data_init(Context &ctx, ir::Data &d, size_t pos, Ty type, Expr init) {
  if (!init)
    return true;
  if (type->ref() || type->member_function() ||
      init->text == "initializer_list" ||
      (type->object() &&
       (!type->record->virtual_bases.empty() || type->record->polymorphic())))
    return false;
  if (init->kind == N::String && type->array()) {
    auto it = std::ranges::find(ctx.strings, init->text, &ir::Data::name);
    if (it == ctx.strings.end())
      return false;
    d.bytes.replace(pos, it->bytes.size(), it->bytes);
    return true;
  }
  if (init->kind == N::Init && type->aggregate()) {
    if (type->array() && init->bits)
      return false;
    if (type->object() && type->record->is_union &&
        !type->record->fields.empty() && init->children.empty() &&
        (init->text == "default" || init->text == "value"))
      d.active.push_back({int(pos), type->record->name, type->size(), 0});
    for (size_t j = 0; j < init->children.size(); ++j) {
      auto f = type->array() ? nullptr
               : init->var   ? init->var
                             : type->record->fields.at(j);
      // The evaluator handles sub-byte initialization and padding.
      if (f && f->is_bit_field())
        return false;
      auto elem = f ? f->type : type->elem;
      if (f && type->record->is_union && init->arg(j)) {
        auto &record = *type->record;
        auto index =
            std::ranges::find(record.fields, f) - record.fields.begin();
        d.active.push_back({int(pos), record.name, record.size, int(index)});
      }
      if (!data_init(ctx, d, pos + (f ? size_t(f->offset) : j * elem->size()),
                     elem, init->arg(j)))
        return false;
    }
    return true;
  }
  if (type->aggregate())
    return false;
  auto value = quick(init);
  if (!value)
    return false;
  if (!value->address.empty()) {
    if (type->size() != 8)
      return false;
    d.fixups.push_back({int(pos), value->address, value->offset});
    d.fixups.back().packing = value->packing;
    return true;
  }
  for (int i = 0; i < std::min(type->size(), 8); ++i)
    d.bytes.at(pos + i) = char(value->bits >> (8 * i));
  return true;
}
} // namespace

EvaluationContext::~EvaluationContext() {
  if (store)
    store->evaluating = outer;
}

void EvaluationContext::install(Context &ctx, ir::VM &vm) {
  vm.constant_subobject =
      [&ctx, cache = Map<Ty>{}](string_view symbol, string_view type,
                                size_t offset,
                                string_view target) mutable -> ObjectRange {
    if (!symbol.empty()) {
      auto it = std::ranges::find(ctx.variables, symbol, &Variable::symbol);
      if (it == ctx.variables.end())
        return {};
      return class_at(ctx.opt.target, it->type, offset, unhex(target));
    }
    auto &root = cache[string(type)];
    if (!root)
      root = region_type(ctx, type);
    return class_at(ctx.opt.target, root, offset, unhex(target));
  };
  if (ctx.reflections && ctx.reflections->active) {
    store = ctx.reflections.get();
    outer = std::exchange(store->evaluating, this);
    install_reflection(ctx, vm);
  }
}

ir::Data static_storage(const Variable &v) {
  auto t = v.type;
  ir::Data data{v.symbol, string(t->ref() ? 8 : t->size(), '\0'),
                std::max(t->ref() ? 8 : t->align(), v.alignment), v.is_static,
                const_object(t) || t->ref()};
  zero_member_pointers(
      t, false, 0,
      [&](int at, int n) { std::fill_n(data.bytes.data() + at, n, char(-1)); },
      [&](int dest, int src, int n) {
        std::copy_n(data.bytes.data() + src, n, data.bytes.data() + dest);
      });
  data.weak = v.inline_storage;
  data.thread_storage = v.thread_storage;
  return data;
}

namespace {
// An extern instantiation may still have a definition available for
// deduction and constant evaluation. Only its provider emits storage,
// initialization and destruction.
bool extern_instantiation(const Context &ctx, const Variable &v) {
  auto it = ctx.variable_instances.find(v.name);
  return it != ctx.variable_instances.end() &&
         it->second.instance.instantiation == Instantiation::Declaration;
}

void add_globals(Context &ctx, ir::Module &module, bool complete) {
  module.data = ctx.strings;
  emit_exceptions(ctx, module, !complete);
  emit_tables(ctx, module, !complete);
  std::unordered_set<string> emitted;
  if (!complete) {
    for (auto &d : module.data)
      if (!d.name.empty())
        emitted.insert(d.name);
  }
  auto emit_unknown_ref = [&](const Variable &v) {
    Ty target = v.type->elem;
    int target_size = 0;
    int target_align = 1;
    bool is_unknown_bound = false;
    if (target->array() && !target->count && target->elem &&
        !target->elem->incomplete() && target->elem->size() > 0 &&
        target->elem->size() <= (1 << 20)) {
      target_size = target->elem->size();
      target_align = target->elem->align();
      is_unknown_bound = true;
    } else if (!target->incomplete() && target->k != K::Fn &&
               target->size() > 0 && target->size() <= (1 << 20)) {
      target_size = target->size();
      target_align = target->align();
    } else if (target->object() && target->incomplete()) {
      target_size = 1;
      target_align = 1;
    } else {
      return false;
    }
    ir::Data target_data{".Lcf.unknown." + v.symbol, string(target_size, '\0'),
                         target_align, true, true};
    target_data.unknown_binding = true;
    target_data.unknown_bound = is_unknown_bound;
    ir::Data ref_data{v.symbol, string(8, '\0'), 8, v.is_static, true};
    ref_data.thread_storage = v.thread_storage;
    ref_data.fixups.push_back({0, target_data.name, 0});
    module.data.push_back(std::move(target_data));
    module.data.push_back(std::move(ref_data));
    return true;
  };
  auto describe = [&](const vector<ir::UnionState> &states) {
    for (auto &state : states) {
      if (module.unions.contains(state.type))
        continue;
      auto found = std::ranges::find(ctx.records, state.type, &Record::name);
      if (found != ctx.records.end() && found->is_union)
        describe_union(module, *found);
    }
  };
  for (auto &v : ctx.variables) {
    if (v.storage != Storage::Global || v.external || v.binding ||
        (complete && (v.imported || ctx.dll_imports.contains(v.symbol) ||
                      extern_instantiation(ctx, v))))
      continue;
    if (complete && ctx.reflections && ctx.reflections->active &&
        consteval_only(v.type))
      continue;
    if (v.image) {
      auto &d = module.data.emplace_back(*v.image);
      if (complete)
        for (auto &fixup : d.fixups)
          fixup.erased_type.clear();
      // A relocation can carry the only remaining selection of a union
      // member. Its layout is needed even if no projection instruction
      // survives constant evaluation in this translation unit.
      if (module.target.arch == Target::VM) {
        describe(d.active);
        for (auto &fixup : d.fixups)
          describe(fixup.path);
      } else {
        d.active.clear();
        d.inactive.clear();
        for (auto &fixup : d.fixups) {
          fixup.path.clear();
          fixup.packing = 0;
        }
      }
      if (!complete && !v.constant && !v.folded && !v.type->ref())
        d.readonly = false;
      if (d.readonly && const_object(v.type)) {
        auto mask = mutable_mask(v.type);
        if (module.target.arch == Target::VM)
          d.mutable_bits = std::move(mask);
        else if (!mask.empty() || needs_destruction(v.type))
          d.readonly = false;
      }
      if (!complete && !d.name.empty())
        emitted.insert(d.name);
    } else if (complete) {
      auto &d = module.data.emplace_back(static_storage(v));
      if (v.init) {
        d.readonly = false;
      }
    } else if (ctx.opt.dialect.year >= 23 && v.type && v.type->ref() &&
               !v.image && !v.constant && !v.symbol.empty() &&
               emit_unknown_ref(v)) {
      emitted.insert(v.symbol);
    } else if (v.type && !v.type->incomplete() && v.type->size() <= 1 << 20 &&
               !v.symbol.empty()) {
      // Addresses of static objects may participate in constant expressions
      // even when their values are not usable in constant expressions.
      module.data.emplace_back(static_storage(v)).readonly = false;
      emitted.insert(v.symbol);
    }
  }
  if (!complete) {
    for (auto &v : ctx.variables) {
      if (v.storage != Storage::Global || !v.external || v.binding ||
          v.symbol.empty() || emitted.contains(v.symbol))
        continue;
      // Reflection can request a pending constexpr definition during
      // evaluation. Leave its symbol free for the resulting constant image.
      if (v.constant && ctx.static_definitions.contains(&v))
        continue;
      emitted.insert(v.symbol);
      if (v.type && v.type->ref()) {
        if (ctx.opt.dialect.year >= 23 && emit_unknown_ref(v))
          continue;
        module.data.emplace_back(static_storage(v)).readonly = false;
      } else if (v.type && !v.type->incomplete() &&
                 v.type->size() <= (1 << 20)) {
        module.data.emplace_back(static_storage(v)).readonly = false;
      } else if (v.type && v.type->array() && !v.type->count && v.type->elem &&
                 !v.type->elem->incomplete() && v.type->elem->size() > 0 &&
                 v.type->elem->size() <= (1 << 20)) {
        ir::Data d{v.symbol, string(v.type->elem->size(), '\0'),
                   std::max(v.type->elem->align(), v.alignment), v.is_static,
                   false};
        d.thread_storage = v.thread_storage;
        d.unknown_bound = true;
        module.data.push_back(std::move(d));
      } else if (v.type && v.type->object() && v.type->incomplete()) {
        ir::Data d{v.symbol, string(1, '\0'), std::max(1, v.alignment),
                   v.is_static, false};
        d.thread_storage = v.thread_storage;
        module.data.push_back(std::move(d));
      }
    }
  }
}
bool initialized(Ty t, string_view mask, const ir::Data &data, int at = 0,
                 bool as_base = false, bool union_element = false) {
  // [basic.memobj] Only live union elemental subobjects contribute
  // values. This exception propagates through arrays, not through the
  // ordinary fields of a class stored in a union.
  if (union_element && !data.inactive.empty() &&
      string_view(data.inactive)
              .substr(at, t->size())
              .find_first_not_of(char(1)) == string_view::npos)
    return true;
  if (t->array()) {
    for (int i = 0; i < t->count; ++i)
      if (!initialized(t->elem, mask, data, at + i * t->elem->size(), false,
                       union_element))
        return false;
  } else if (t->object()) {
    auto member_ready = [&](Variable *field) {
      int start = at + field->offset;
      if (!field->is_bit_field())
        return initialized(field->type, mask, data, start, field->is_base,
                           t->record->is_union && field->type->array());
      auto bits = (UINT64_MAX >> (64 - field->value_bits()))
                  << field->bit_shift;
      for (int i = 0; i < field->type->size(); ++i)
        if (uint8_t(bits >> (8 * i)) & ~uint8_t(mask[start + i]))
          return false;
      return true;
    };
    if (t->record->is_union) {
      for (auto &member : data.active)
        if (member.offset == at && member.type == t->record->name)
          return member_ready(t->record->fields.at(member.index));
      return true;
    }
    for (auto field : t->record->fields)
      if (!(as_base && field->is_virtual_base) && !member_ready(field))
        return false;
  } else if (mask.substr(at, t->ref() ? 8 : t->size())
                 .find_first_not_of(char(0xff)) != string_view::npos)
    return false;
  return true;
}
[[noreturn]] void constant_failure(const Error &cause, const Loc &use,
                                   string message) {
  // Reflection can require a nested definition while evaluating a query.
  // Keep its failed assertion and instantiation chain as the diagnostic.
  if (cause.code == "E.static_assert")
    throw cause;
  bool outer = !cause.loc || (use && use.file != cause.loc.file);
  Error error(outer ? use : cause.loc, std::move(message) + cause.what(),
              "E.constexpr");
  if (outer && cause.loc)
    error.notes.emplace_back(cause.loc, "constant evaluation failed here");
  error.notes.insert(error.notes.end(), cause.notes.begin(), cause.notes.end());
  throw error;
}
ir::Module evaluation_context(Context &ctx, bool globals = true) {
  ir::Module m;
  m.target = {Target::VM, Target::Virtual};
  m.dialect = ctx.opt.dialect;
  if (globals)
    add_globals(ctx, m, false);
  return m;
}

// Only compile the constexpr functions reachable from this evaluation.
// Instructions include function addresses as well as direct calls. Static
// relocations may also supply a function pointer or a virtual dispatch slot.
void complete_evaluation(Context &ctx, ir::Module &m) {
  std::unordered_map<string_view, Function *> available;
  size_t indexed = 0;
  auto index_functions = [&] {
    while (indexed < ctx.functions.size()) {
      auto &fn = ctx.functions[indexed++];
      if (fn.body || !fn.symbol.starts_with("__cf_meta_"))
        available.emplace(fn.symbol, &fn);
    }
  };
  index_functions();
  vector<Function *> pending;
  auto request = [&](const string &symbol) {
    if (!symbol.empty()) {
      // One source declaration owns the complete and base entry points.
      auto key = string_view(symbol);
      if (key.ends_with(".base"))
        key.remove_suffix(5);
      auto it = available.find(key);
      if (it != available.end()) {
        pending.push_back(it->second);
        available.erase(it);
      }
    }
  };
  // An address extracted from a function reflection can reach a
  // declaration without a call or relocation in the source expression.
  if (ctx.reflections && ctx.reflections->active)
    for (auto &entry : ctx.reflections->entries)
      if (entry.kind == Entity::Function &&
          (entry.fn->body || ctx.reflections->materialized_implicit(entry.fn)))
        request(entry.fn->symbol);
  size_t next_function = 0, next_data = 0;
  for (;;) {
    while (next_data < m.data.size())
      for (auto &fixup : m.data[next_data++].fixups)
        request(fixup.symbol);
    while (next_function < m.functions.size())
      for (auto &inst : m.functions[next_function++].code)
        request(inst.symbol);
    if (pending.empty())
      break;
    auto *fn = pending.back();
    pending.pop_back();
    if (fn->constant && !fn->body && ctx.deferred_instantiations &&
        ctx.deferred_instantiations->queued.contains(fn) &&
        ctx.delayed.contains(fn)) {
      // A runtime use may have preceded completion of a template argument.
      // Demand only definitions reached by this evaluation. Parsing such
      // a body can itself add callees, strings or static objects.
      Parser(ctx, {}).require_constant_body(*fn);
      index_functions();
      auto fresh = evaluation_context(ctx);
      std::unordered_set<string> known;
      for (auto &d : m.data)
        known.insert(d.name);
      for (auto &d : fresh.data)
        if (!known.contains(d.name))
          m.data.push_back(std::move(d));
      m.unions.merge(fresh.unions);
    }
    Lower(ctx, m, true).function(*fn);
    if ((fn->ctor || fn->dtor) && !fn->owner->virtual_bases.empty())
      Lower(ctx, m, true).function(*fn, true);
  }
  m.verify();
}

// A closed constant expression needs no static storage or linkage tables.
// Collect actual callees during lowering. The IR check also sees synthetic
// calls (cleanups, allocation and exception handling) that have no call
// expression in the source. Resolve those through the full module instead.
bool complete_direct(Context &ctx, ir::Module &m, Overloads &calls) {
  std::unordered_map<string_view, Function *> definitions;
  size_t checked = 0, next = 0;
  for (;;) {
    if (!m.data.empty())
      return false;
    while (checked < m.functions.size()) {
      for (const auto &inst : m.functions[checked++].code)
        if (inst.op == ir::Addr || inst.op == ir::ThreadAddr ||
            inst.op == ir::Indirect || inst.op == ir::AdjustThis)
          return false;
    }
    if (next == calls.size())
      break;
    auto *fn = calls[next++];
    if (!fn->constant || !fn->body || fn->coroutine || fn->symbol.empty())
      return false;
    auto [it, fresh] = definitions.emplace(fn->symbol, fn);
    if (!fresh) {
      if (it->second != fn)
        return false;
      continue;
    }
    Lower lower(ctx, m, true);
    lower.direct_callees = &calls;
    lower.function(*fn);
    if (lower.out.name != fn->symbol)
      return false;
  }
  for (auto &fn : m.functions)
    for (auto &inst : fn.code)
      if (inst.op == ir::Call && !definitions.contains(inst.symbol))
        return false;
  m.verify();
  return true;
}

// Lowering can depend on exception specifications computed while emitting
// the translation unit. If a dependency escapes the direct graph, rebuild
// the entry in that environment before executing any instruction.
template <class Build>
ir::Module evaluation_program(Context &ctx, SemanticEvent &event, Build build) {
  if (!ctx.reflections || !ctx.reflections->active) {
    auto m = evaluation_context(ctx, false);
    Overloads calls;
    Lower entry(ctx, m, true);
    entry.direct_callees = &calls;
    build(entry);
    if (complete_direct(ctx, m, calls)) {
      if (event)
        event.row()["vm_dependencies"] = "direct";
      return m;
    }
  }
  auto m = evaluation_context(ctx);
  Lower entry(ctx, m, true);
  build(entry);
  complete_evaluation(ctx, m);
  if (event)
    event.row()["vm_dependencies"] = "translation-unit";
  return m;
}

// A scalar value either has a portable bit representation or refers to
// a symbol. An interpreter address is meaningful only while its VM lives.
void evaluated(SemanticEvent &event, const Constant &result) {
  if (!event)
    return;
  if (result.address.empty())
    event.row()["result_bits"] = to_string(result.bits);
  else {
    event.row()["symbol"] = result.address;
    event.row()["addend"] = to_string(result.offset);
  }
  event.finish("evaluated");
}

void describe_calls(SemanticEvent &event, const ir::VM &vm,
                    const Dialect &dialect) {
  auto &log = *vm.evaluation_calls;
  Json::Array entries;
  for (const auto &entry : log.entries) {
    Json call{{"function", entry.function},
              {"location", entry.location.json()},
              {"depth", entry.depth},
              {"step", int64_t(entry.step)}};
    if (entry.returned)
      call["return_step"] = int64_t(entry.returned);
    entries.push_back(std::move(call));
  }
  auto &row = event.row();
  row["vm_steps"] = int64_t(vm.steps);
  row["call_count"] = log.total;
  row["max_depth"] = log.max_depth;
  row["calls"] = std::move(entries);
  if (!log.exceptions.events().empty() || log.exceptions.truncated())
    row["exception_trace"] = log.exceptions.json(dialect);
}

// Record the completed prefix even when the VM reports a failure.
// Nested evaluation may have moved the parent event in the meantime.
template <class Action>
auto execute(Context &ctx, SemanticEvent &event, ir::VM &vm, Action action) {
  if (!event)
    return action();
  vm.evaluation_calls = std::make_unique<ir::EvaluationCalls>();
  try {
    auto result = action();
    describe_calls(event, vm, ctx.opt.dialect);
    return result;
  } catch (const Error &) {
    describe_calls(event, vm, ctx.opt.dialect);
    throw;
  }
}

// [expr.const.init] A pointer or reference declared at block scope may
// designate an automatic object in this function, including a temporary
// whose lifetime the reference extends. Check the binding while the
// evaluation frame is live, without exporting a transient VM address.
void local_identity(Context &ctx, Variable &var) {
  auto m = evaluation_context(ctx);
  Lower evaluator(ctx, m, true);
  evaluator.out.name = ".Lcf.binding";
  evaluator.out.constant = true;
  evaluator.declare(&var);
  evaluator.finish_temps();
  int p = evaluator.locals.at(&var);
  if (var.type->ptr())
    p = evaluator.b.emit(ir::Load, ir::Ptr, {p});
  evaluator.external("__cf_local_binding", ir::Void, {p});
  evaluator.cleanup(0);
  evaluator.b.emit(ir::Ret);
  complete_evaluation(ctx, m);
  ir::VM vm(m, true);
  vm.cancel = ctx.opt.cancel;
  EvaluationContext evaluation;
  evaluation.install(ctx, vm);
  SemanticEvent event(ctx, "constant.binding", "expr.const.init", var.loc);
  if (event) {
    event.row()["object"] = var.name;
    event.row()["target_type"] = var.type->name;
  }
  try {
    execute(ctx, event, vm, [&] { return vm.run(".Lcf.binding"); });
    event.finish("bound");
  } catch (const Error &ex) {
    event.reject(ex);
    throw;
  }
}
} // namespace
void static_initialize(Context &ctx, Variable &var, bool required,
                       ConstantPurpose purpose) {
  auto init = var.folded ? var.folded : var.init;
  if (!init || var.external)
    return;
  SemanticEvent event(ctx, "constant.initialize", "basic.start.static", var.loc,
                      nullptr, !required);
  if (event) {
    event.row()["object"] = var.name;
    event.row()["target_type"] = var.type->name;
    event.row()["required"] = required;
    event.row()["method"] = "data";
  }
  auto d = static_storage(var);
  // [dcl.constexpr], [expr.const] A constexpr destructor declaration
  // alone cannot establish constant destruction for this particular
  // object. Even a simple aggregate image may select a failing path.
  bool check_destruction = required && var.constant &&
                           purpose == ConstantPurpose::Definition &&
                           needs_destruction(var.type);
  bool destroying = false;
  try {
    if (check_destruction || !data_init(ctx, d, 0, var.type, init)) {
      if (event)
        event.row()["method"] = "vm";
      string id;
      size_t stride = 0;
      auto m = evaluation_program(ctx, event, [&](Lower &evaluator) {
        auto &module = evaluator.module;
        evaluator.out.name = ".Lcf.initialize";
        evaluator.out.constant = true;
        evaluator.out.params.push_back(ir::Ptr);
        evaluator.b.loc = var.loc;
        int dest = evaluator.b.emit(ir::Arg, ir::Ptr);
        if (var.type->array()) {
          id = similar_type_id(var.type->elem);
          stride = var.type->elem->size();
        } else if (var.type->object()) {
          id = describe_type(module, var.type);
        }
        evaluator.init(dest, var.type, init);
        evaluator.finish_temps();
        evaluator.b.emit(ir::Ret);
        if (check_destruction) {
          Lower cleanup(ctx, module, true);
          cleanup.direct_callees = evaluator.direct_callees;
          cleanup.out.name = ".Lcf.destroy";
          cleanup.out.constant = true;
          cleanup.out.params.push_back(ir::Ptr);
          cleanup.b.loc = var.loc;
          cleanup.destroy(cleanup.b.emit(ir::Arg, ir::Ptr), var.type);
          cleanup.b.emit(ir::Ret);
          if (event)
            event.row()["constant_destruction"] = true;
        }
      });
      ir::VM vm(m, true);
      vm.cancel = ctx.opt.cancel;
      EvaluationContext evaluation(required);
      evaluation.install(ctx, vm);
      execute(ctx, event, vm, [&] {
        auto mask = vm.materialize(".Lcf.initialize", d, std::move(id), stride);
        // Trial evaluation also needs a complete value. The evaluator
        // masks unknown bits to zero on export, which need not be the
        // zero-initialized value (e.g. a Microsoft data member pointer).
        // Leave such objects for static zeroing and dynamic initialization.
        if (!initialized(var.type, mask, d))
          fail(var.loc, "uninitialized subobject in constant initializer",
               "E.constexpr");
        if (check_destruction) {
          // Keep the object's identity and the active union members, but
          // export its initial bytes before running the destructor.
          destroying = true;
          vm.destroy_materialized(".Lcf.destroy", mutable_mask(var.type, &d));
          destroying = false;
        }
        return true;
      });
    }
    // A COFF address relocation can name an import slot but cannot
    // dereference it. Leave the initializer for startup in that case.
    if (var.storage == Storage::Global && !ctx.dll_imports.empty())
      for (auto &fix : d.fixups)
        if (ctx.dll_imports.contains(fix.symbol))
          fail(var.loc, "address of DLL import needs dynamic initialization",
               "E.windows.dll.constant");
    if (event) {
      event.row()["bytes"] = int64_t(d.bytes.size());
      event.row()["relocations"] = unsigned(d.fixups.size());
      event.finish("initialized");
    }
    var.image = std::move(d);
  } catch (const Error &ex) {
    if (required && ctx.opt.dialect.year >= 26 && var.constant &&
        var.storage == Storage::Local && (var.type->ref() || var.type->ptr())) {
      try {
        local_identity(ctx, var);
        event.finish("local-binding");
        return;
      } catch (const Error &) {
        // Report the original failure with the initializer's location.
      }
    }
    event.reject(ex, required ? "failed" : "not-constant");
    if (destroying)
      constant_failure(ex, var.loc,
                       "constant destruction of '" + var.name + "' failed: ");
    if (required)
      constant_failure(ex, var.loc,
                       "constant initialization of '" + var.name +
                           "' failed: ");
  }
}
namespace {
std::optional<Constant> evaluate(Context &ctx, Expr e,
                                 EvaluationContext evaluation,
                                 std::span<const Expr> setup) {
  bool required = evaluation.mode != EvaluationContext::Mode::Probe;
  auto folded = setup.empty() ? quick(e) : Maybe{};
  // Skip opportunistic folds of already known values. Required
  // evaluations are observable even when lowering can be avoided.
  if (!required && folded)
    return folded;
  bool block = evaluation.mode == EvaluationContext::Mode::Block;
  auto kind = block ? "constant.block" : "constant.evaluate";
  SemanticEvent event(ctx, kind, block ? "dcl.pre" : "expr.const",
                      e ? e->loc : Loc{}, nullptr, !required);
  if (event) {
    event.row()["required"] = required;
    event.row()["method"] = folded ? "fold" : "vm";
    if (e && e->type)
      event.row()["target_type"] = e->type->name;
    if (!setup.empty())
      event.row()["setup_count"] = unsigned(setup.size());
  }
  if (folded) {
    evaluated(event, *folded);
    return folded;
  }
  if (!e || !e->type || (!e->type->scalar() && e->type->k != K::Void)) {
    if (event)
      event.row()["method"] = "type-check";
    Error error(e ? e->loc : Loc{}, "expected a scalar constant expression",
                "E.constexpr");
    event.reject(error, required ? "failed" : "not-constant");
    if (required)
      throw error;
    return {};
  }
  try {
    auto m = evaluation_program(ctx, event, [&](Lower &evaluator) {
      evaluator.out.name = ".Lcf.evaluate";
      evaluator.out.constant = true;
      evaluator.out.result = e->type->ir_type();
      for (auto statement : setup)
        evaluator.statement(statement);
      auto id = evaluator.full_expression(e);
      evaluator.cleanup(0);
      evaluator.b.emit(ir::Ret, ir::Void, id ? vector<int>{id} : vector<int>{});
    });
    ir::VM vm(m, true);
    vm.cancel = ctx.opt.cancel;
    evaluation.install(ctx, vm);
    uint64_t value =
        execute(ctx, event, vm, [&] { return vm.run(".Lcf.evaluate"); });
    if (!evaluation.pending.empty())
      ctx.reflections->commit(evaluation);
    if (e->type->ptr() && value) {
      auto [name, offset] = vm.symbol_at(value, vm.result_owner);
      if (!name.empty() && !std::ranges::any_of(m.data, [&](const auto &data) {
            return (data.thread_storage || data.unknown_binding) &&
                   data.name == name;
          })) {
        Constant address{0, std::move(name), offset, vm.result_packing};
        evaluated(event, address);
        return address;
      }
      fail(e->loc, "pointer is not a constant address", "E.constexpr");
    }
    if (e->type->k == K::Void)
      event.finish("evaluated");
    else
      evaluated(event, Constant{value});
    return Constant{value};
  } catch (const Error &ex) {
    event.reject(ex, required ? "failed" : "not-constant");
    if (required)
      constant_failure(ex, e->loc, "not a constant expression: ");
    return {};
  }
}
} // namespace
std::optional<Constant> try_constant(Context &ctx, Expr e, bool required) {
  return evaluate(ctx, e, EvaluationContext(required), {});
}
uint64_t constant(Context &ctx, Expr expr, std::span<const Expr> setup) {
  auto c = evaluate(ctx, expr, EvaluationContext{}, setup);
  if (!c->address.empty())
    fail(expr->loc, "expected an integral constant expression", "E.constexpr");
  return c->bits;
}

void evaluate_block(Context &ctx, Expr call, Record *owner, Function *function,
                    bool track_definition) {
  evaluate(ctx, call, EvaluationContext(owner, function, track_definition), {});
}

// [dcl.pre] data() can point into a temporary, even into storage obtained
// by a constexpr allocation. Read the code units before destroying that
// temporary, then check all cleanup and allocation effects as usual.
string constant_message(Context &ctx, Expr data, uint64_t size) {
  if (size > 1000000)
    fail(data->loc, "static assertion message exceeds 1000000 bytes",
         "E.static_assert.size");
  SemanticEvent event(ctx, "constant.message", "dcl.pre", data->loc);
  if (event)
    event.row()["bytes"] = int64_t(size);
  try {
    auto m = evaluation_context(ctx);
    Lower evaluator(ctx, m, true);
    evaluator.out.name = ".Lcf.message";
    evaluator.out.constant = true;
    evaluator.out.params.push_back(ir::Ptr);
    evaluator.b.loc = data->loc;
    auto dest = evaluator.b.emit(ir::Arg, ir::Ptr);
    auto source = evaluator.value(data);
    evaluator.b.loc = data->loc;
    if (size)
      evaluator.b.emit(ir::Copy, ir::Void, {dest, source}, size);
    evaluator.finish_temps();
    evaluator.cleanup(0);
    evaluator.b.emit(ir::Ret);
    complete_evaluation(ctx, m);
    ir::VM vm(m, true);
    vm.cancel = ctx.opt.cancel;
    EvaluationContext evaluation;
    evaluation.install(ctx, vm);
    ir::Data result{".Lcf.message.text", string(size ? size : 1, 0)};
    auto mask = execute(ctx, event, vm,
                        [&] { return vm.materialize(".Lcf.message", result); });
    if (string_view(mask).substr(0, size).find_first_not_of(char(0xff)) !=
        string_view::npos)
      fail(data->loc, "uninitialized character in static assertion message",
           "E.constexpr");
    result.bytes.resize(size);
    event.finish("evaluated");
    return std::move(result.bytes);
  } catch (const Error &e) {
    event.reject(e);
    constant_failure(e, data->loc, "invalid static assertion message: ");
  }
}
bool needs_destruction(Ty t) {
  if (t->array())
    return needs_destruction(t->elem);
  if (!t->object())
    return false;
  return !t->record->destructor.trivial;
}
namespace {
// The same COFF object can be linked into a console program or a DLL.
// The DLL link supplies the strong definition, including for archive inputs.
void windows_image_kind(ir::Module &m) {
  auto &kind = m.functions.emplace_back();
  kind.name = "__cf_tls_is_dll";
  kind.result = ir::Bool;
  kind.weak = true;
  ir::Builder b{kind};
  b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Bool)});
}
// Hosted Microsoft x64 objects use the SDK's TLS directory and the
// same per-thread destructor list as cl. One registered thunk takes
// one node off our chain, leaving interleaved cl destructors in order.
// A recursive drain (e.g. notify_all_at_thread_exit) can empty it first.
void sdk_thread_exit(ir::Module &m) {
  windows_image_kind(m);
  m.data.push_back(
      {"__cf_tls_process_exit", string(1, 0), 1, false, false, {}, true});
  auto &callback = m.functions.emplace_back();
  callback.name = "__cf_tls_sdk_callback";
  callback.params = {ir::Ptr, ir::U32, ir::Ptr};
  callback.weak = true;
  ir::Builder c{callback};
  int reason = c.emit(ir::Arg, ir::U32, {}, 1);
  int process = c.emit(ir::Eq, ir::Bool, {reason, c.literal(0, ir::U32)});
  int check = c.label(), mark = c.label(), leave = c.label();
  c.branch(process, check, leave);
  c.mark(check);
  c.branch(c.emit(ir::Call, ir::Bool, {}, 0, 0, "__cf_tls_is_dll"), leave,
           mark);
  c.mark(mark);
  // A normal exit already drained the EXE list in the UCRT. The loader
  // still calls the SDK TLS callback after _Exit and quick_exit. Mark
  // that phase before the SDK would run our remaining EXE destructors.
  int state = c.emit(ir::Addr, ir::Ptr, {}, 0, 0, "__cf_tls_process_exit");
  c.emit(ir::Store, ir::Void, {state, c.literal(1, ir::U8)});
  c.jump(leave);
  c.mark(leave);
  c.emit(ir::Ret);

  // Save the older node before entering a destructor. New cfcpp objects
  // constructed during the callback must also finish before we return to
  // the CRT. Appending new callbacks to a list already being torn down
  // can leave them uncalled, or move an older node out of order.
  m.data.push_back(
      {"__cf_tls_draining", string(1, 0), 1, false, false, {}, true});
  m.data.back().thread_storage = true;
  auto &step = m.functions.emplace_back();
  step.name = "__cf_tls_pop";
  step.weak = true;
  ir::Builder b{step};
  int flag = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, "__cf_tls_process_exit");
  int skip = b.emit(ir::Load, ir::U8, {flag});
  int test = b.label(), pop = b.label(), done = b.label();
  b.branch(b.emit(ir::Cast, ir::Bool, {skip}), done, test);
  b.mark(test);
  int top = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_tls_top");
  int node = b.emit(ir::Load, ir::Ptr, {top});
  b.branch(b.emit(ir::Ne, ir::Bool, {node, b.literal(0, ir::Ptr)}), pop, done);
  b.mark(pop);
  int next = b.emit(ir::Add, ir::Ptr, {node, b.literal(8, ir::I64)});
  int stop = b.emit(ir::Load, ir::Ptr, {next});
  int draining = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_tls_draining");
  b.emit(ir::Store, ir::Void, {draining, b.literal(1, ir::U8)});
  b.emit(ir::Call, ir::Void, {stop}, 0, 0, "__cf_tls_fini");
  b.emit(ir::Store, ir::Void, {draining, b.literal(0, ir::U8)});
  b.mark(done);
  b.emit(ir::Ret);
}
// Destructors are linked in actual order of completion. A destructor may
// register another one, so unlink each node before calling its function.
void thread_finalizers(ir::Module &m, const CompileRequest &opt) {
  m.data.push_back({"__cf_tls_top", string(8, 0), 8, false, false, {}, true});
  m.data.back().thread_storage = true;
  auto &f = m.functions.emplace_back();
  f.name = "__cf_tls_fini";
  f.params = {ir::Ptr};
  f.weak = true;
  ir::Builder b{f};
  bool sdk = use_sdk_tls(opt);
  int stop = sdk ? b.emit(ir::Arg, ir::Ptr, {}, 0) : 0;
  int top = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_tls_top");
  int test = b.label(), pop = b.label(), done = b.label();
  b.mark(test);
  int node = b.emit(ir::Load, ir::Ptr, {top});
  int more = b.emit(ir::Ne, ir::Bool, {node, b.literal(0, ir::Ptr)});
  if (sdk)
    more = b.emit(ir::BitAnd, ir::Bool,
                  {more, b.emit(ir::Ne, ir::Bool, {node, stop})});
  b.branch(more, pop, done);
  b.mark(pop);
  int next = b.emit(ir::Add, ir::Ptr, {node, b.literal(8, ir::I64)});
  b.emit(ir::Store, ir::Void, {top, b.emit(ir::Load, ir::Ptr, {next})});
  b.emit(ir::Indirect, ir::Void, {b.emit(ir::Load, ir::Ptr, {node})});
  b.jump(test);
  b.mark(done);
  b.emit(ir::Ret);
  if (sdk) {
    sdk_thread_exit(m);
    return;
  }
  if (m.target.os == Target::Windows) {
    bool process_detach = !use_atexit(opt);
    if (!process_detach)
      windows_image_kind(m);
    auto &callback = m.functions.emplace_back();
    callback.name = "__cf_tls_callback";
    callback.params = {ir::Ptr, ir::U32, ir::Ptr};
    callback.weak = true;
    ir::Builder c{callback};
    int reason = c.emit(ir::Arg, ir::U32, {}, 1);
    int thread = c.emit(ir::Eq, ir::Bool, {reason, c.literal(3, ir::U32)});
    // A DLL owns its thread finalizers until the loader detaches it.
    // A hosted EXE drains through the CRT and must skip _Exit/quick_exit.
    int process = c.emit(ir::Eq, ir::Bool, {reason, c.literal(0, ir::U32)});
    if (!process_detach) {
      int dll = c.emit(ir::Call, ir::Bool, {}, 0, 0, "__cf_tls_is_dll");
      process = c.emit(ir::BitAnd, ir::Bool, {process, dll});
    }
    thread = c.emit(ir::BitOr, ir::Bool, {process, thread});
    int detach = c.label(), leave = c.label();
    c.branch(thread, detach, leave);
    c.mark(detach);
    c.emit(ir::Call, ir::Void, {c.literal(0, ir::Ptr)}, 0, 0, "__cf_tls_fini");
    c.mark(leave);
    c.emit(ir::Ret);
  }
}
// The loader runs thread-detach callbacks for worker threads. The UCRT
// must also drain the exiting thread before it starts static destruction.
void windows_thread_exit(ir::Module &m) {
  auto &callback = m.functions.emplace_back();
  callback.name = ".Lcf.thread_exit";
  callback.local = true;
  callback.params = {ir::Ptr, ir::U32, ir::Ptr};
  ir::Builder c{callback};
  c.emit(ir::Call, ir::Void, {c.literal(0, ir::Ptr)}, 0, 0, "__cf_tls_fini");
  c.emit(ir::Ret);
  m.data.push_back(
      {"__cf_tls_registered", string(1, 0), 1, false, false, {}, true});
  auto &f = m.functions.emplace_back();
  f.name = ".Lcf.register_thread_exit";
  f.local = true;
  f.startup = 1;
  ir::Builder b{f};
  int guard = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, "__cf_tls_registered");
  int first = b.label(), done = b.label(), exe = b.label();
  // A process-wide UCRT callback must never point into an unloadable DLL.
  b.branch(b.emit(ir::Call, ir::Bool, {}, 0, 0, "__cf_tls_is_dll"), done, exe);
  b.mark(exe);
  int ready = b.emit(ir::Load, ir::U8, {guard});
  b.branch(b.emit(ir::Cast, ir::Bool, {ready}), done, first);
  b.mark(first);
  b.emit(ir::Store, ir::Void, {guard, b.literal(1, ir::U8)});
  int fn = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.thread_exit");
  b.emit(ir::Call, ir::Void, {fn}, 0, 0,
         "_register_thread_local_exe_atexit_callback");
  b.mark(done);
  b.emit(ir::Ret);
}
void lower_threads(Context &ctx, ir::Module &m, const Vars &begin,
                   const Vars &end, StaticTemporaries &owners) {
  // The first odr-use in a thread can be in another translation unit.
  // A weak empty hook also permits a constant template from a C object.
  std::map<string, Variable *> symbols;
  for (auto &v : ctx.variables) {
    if (!v.thread_storage || v.storage != Storage::Global || v.binding ||
        v.block_static)
      continue;
    auto &definition = symbols[v.symbol];
    if (!v.external && !v.imported)
      definition = &v;
  }
  for (auto &v : ctx.variables) {
    if (!v.thread_storage || v.storage != Storage::Global || v.binding ||
        v.block_static)
      continue;
    if (!symbols.at(v.symbol))
      v.thread_init = ir::thread_init_symbol(v.symbol);
    else if (!begin.empty())
      v.thread_init = ".Lcf.thread.init";
  }
  for (auto &[name, definition] : symbols) {
    if (definition && (definition->is_static || begin.empty()))
      continue;
    auto &hook = m.functions.emplace_back();
    hook.name = ir::thread_init_symbol(name);
    hook.weak = !definition || definition->inline_storage;
    ir::Builder b{hook};
    if (definition)
      b.emit(ir::Call, ir::Void, {}, 0, 0, ".Lcf.thread.init");
    else if (use_sdk_tls(ctx.opt))
      // An external variable can belong to cl. A DLL loaded after this
      // thread started has not necessarily seen DLL_THREAD_ATTACH.
      b.emit(ir::Call, ir::Void, {}, 0, 0, "__dyn_tls_on_demand_init");
    b.emit(ir::Ret);
  }
  if (!begin.empty()) {
    m.data.push_back({".Lcf.thread.guard", string(1, 0), 1, true});
    m.data.back().thread_storage = true;
    Lower(ctx, m, owners).thread_init(begin);
  }
  if (!end.empty() || (m.target.os == Target::Windows &&
                       std::ranges::any_of(m.data, &ir::Data::thread_storage)))
    thread_finalizers(m, ctx.opt);
  if (!end.empty() && m.target.os == Target::Windows && use_atexit(ctx.opt) &&
      !use_sdk_tls(ctx.opt))
    windows_thread_exit(m);
  for (auto v : end) {
    m.data.push_back({v->finalizer + ".link", string(16, 0), 8, true});
    m.data.back().thread_storage = true;
    Lower(ctx, m).finalizer(*v);
  }
}

// An MSVC object can supply only the base destructor (??1). Emit a
// complete-object fallback for actual calls. Let the linker prefer a
// cfcpp definition with its own function-try-block and postconditions.
void complete_destructors(Context &ctx, ir::Module &module,
                          const Map<Function *> &candidates) {
  if (candidates.empty())
    return;
  std::set<string> needed;
  for (auto &fn : module.functions)
    for (auto &inst : fn.code)
      if (inst.op == ir::Call && candidates.contains(inst.symbol))
        needed.insert(inst.symbol);
  for (auto &name : needed) {
    auto &method = *candidates.at(name);
    auto type = method.owner->type;
    Lower thunk(ctx, module);
    thunk.out.name = name;
    thunk.out.weak = thunk.out.library_fallback = true;
    thunk.out.params = {ir::Ptr};
    thunk.b.loc = method.loc;
    int object = thunk.b.emit(ir::Arg, ir::Ptr);
    int pending = thunk.begin_destruction(type);
    thunk.destroy_parts(object, type, pending, true);
    auto &bases = method.owner->virtual_bases;
    for (auto it = bases.rbegin(); it != bases.rend(); ++it) {
      auto base = *it;
      if (needs_destruction(base->type))
        thunk.destroy_parts(thunk.field_address(object, base), base->type,
                            pending, true);
    }
    thunk.finish_destruction(pending);
    thunk.b.emit(ir::Ret);
  }
}

ir::Module lower_unit(Context &ctx) {
  ir::Module module;
  module.target = ctx.opt.target;
  module.dialect = ctx.opt.dialect;
  add_globals(ctx, module, true);
  bool trace = ctx.globals.contains("__cf_trace_top");
  if (ctx.opt.stacktrace && !trace) {
    module.data.push_back(
        {"__cf_trace_top", string(8, 0), 8, false, false, {}, true});
    module.data.back().thread_storage = true;
  }
  Vars begin, end, thread_begin, thread_end;
  StaticTemporaries owners;
  size_t next_owner = 0;
  auto schedule = [&](Variable &object) {
    object.finalizer =
        ".Lcf.destroy." + to_string(end.size() + thread_end.size());
    (object.thread_storage ? thread_end : end).push_back(&object);
  };
  for (auto &v : ctx.variables) {
    if (v.storage != Storage::Global || v.external || v.binding || v.imported ||
        ctx.dll_imports.contains(v.symbol) || extern_instantiation(ctx, v))
      continue;
    if (ctx.reflections && ctx.reflections->active && consteval_only(v.type))
      continue;
    // An image with no declaration initializer backs a prvalue. Only
    // the destination object participates in destruction.
    if (needs_destruction(v.type) && (!v.image || v.init))
      schedule(v);
    if ((v.type->ref() || v.type->aggregate()) && v.init && !v.image) {
      // A conditional may select a different member, a different complete
      // type, or a preexisting object. Do not evaluate either arm here.
      vector<Variable> objects;
      binding_sources(
          v.init,
          [&](Expr source) {
            if (!materialized_binding(source))
              return;
            Ty type = source->type;
            if (source->kind == N::Init && source->text == "initializer_list") {
              type = ctx.types.array(initializer_list_element(type),
                                     int(source->children.size()), source->loc);
            }
            auto &object = objects.emplace_back();
            object.type = type;
            object.init = source;
            object.loc = source->loc;
            object.storage = Storage::Global;
            object.is_static = !v.inline_storage;
            object.inline_storage = v.inline_storage;
            object.thread_storage = v.thread_storage;
            object.symbol = v.inline_storage
                                ? "__cf_binding_" + hex_bytes(v.symbol) + "_" +
                                      to_string(objects.size())
                                : ".Lcf.binding." + to_string(next_owner++);
          },
          v.type->ref());
      if (!objects.empty()) {
        auto &slots = owners.emplace(&v, std::move(objects)).first->second;
        for (auto &object : slots) {
          module.data.emplace_back(static_storage(object)).readonly = false;
          if (needs_destruction(object.type))
            schedule(object);
        }
      }
    }
    if ((v.init && !v.image) || !v.finalizer.empty()) {
      if (v.block_static || v.inline_storage) {
        // VM guards also hold the initializing guest thread's identity.
        int width = module.target.arch == Target::VM ? 4 : 1;
        module.data.push_back({v.symbol + ".guard",
                               string(width, 0),
                               width,
                               !v.inline_storage,
                               false,
                               {},
                               v.inline_storage});
        module.data.back().thread_storage = v.thread_storage;
      }
      if (!v.block_static)
        (v.thread_storage ? thread_begin : begin).push_back(&v);
    }
  }
  lower_threads(ctx, module, thread_begin, thread_end, owners);
  if (!begin.empty())
    Lower(ctx, module, owners).globals(begin);
  if (!end.empty()) {
    for (auto v : end)
      Lower(ctx, module).finalizer(*v);
    if (!use_atexit(ctx.opt)) {
      module.data.push_back({".Lcf.registered", string(8, 0), 8, true});
      module.data.push_back(
          {".Lcf.destructors", string(8 * end.size(), 0), 8, true});
      Lower(ctx, module).finalize_all();
    }
  }
  module.dll_imports = ctx.dll_imports;
  CallingConvention abi{module.target};
  Map<Function *> completions;
  for (auto &f : ctx.functions) {
    bool separate = (f.ctor || f.dtor) && !f.owner->virtual_bases.empty() &&
                    !abi.vbase_flag(f);
    bool imported = ctx.dll_imports.contains(f.symbol);
    bool definition = f.body && !f.immediate && !f.imported && !imported &&
                      f.instantiation != Instantiation::Declaration;
    if (separate) {
      auto complete = msvc_vbase_destructor(ctx, f);
      // Importing the entire class includes its vbase destructor.
      // Importing just the destructor only imports its ordinary entry.
      if (complete && !definition && f.owner->dll != DllStorage::Import)
        completions.emplace(*complete, &f);
      else if (imported)
        module.dll_imports.insert(complete ? *complete : f.symbol + ".base");
      else if (definition && ctx.dll_exports.contains(f.symbol) &&
               (!complete || f.owner->dll == DllStorage::Export))
        module.dll_exports.insert(complete ? *complete : f.symbol + ".base");
    }
    if (definition) {
      Lower(ctx, module, owners).function(f);
      if (separate)
        Lower(ctx, module, owners).function(f, true);
    }
  }
  complete_destructors(ctx, module, completions);
  if (trace || ctx.opt.stacktrace)
    attach_stacktrace(ctx, module);
  // An exported declaration can appear in every source including a
  // header. Only the object providing the definition contributes an
  // export directive, including for an otherwise unused inline function.
  if (!ctx.dll_exports.empty()) {
    for (auto &f : module.functions)
      if (ctx.dll_exports.contains(f.name))
        module.dll_exports.insert(f.name);
    for (auto &d : module.data)
      if (!d.local && ctx.dll_exports.contains(d.name))
        module.dll_exports.insert(d.name);
  }
  module.verify();
  return module;
}
} // namespace

ir::Module lower(Context &ctx) {
  auto module = lower_unit(ctx);
  // An explicit instantiation definition can be the only body available
  // to a different translation unit, even when emitted as a weak symbol.
  vector<string> roots{ctx.opt.entry};
  // A selectany definition may be used only by a different TU. Emit
  // its COMDAT and let the final link select or discard the data.
  roots.insert(roots.end(), ctx.select_any.begin(), ctx.select_any.end());
  for (auto &f : ctx.functions)
    if (f.instantiation == Instantiation::Definition && !f.immediate)
      roots.push_back(f.symbol);
  for (const auto &[key, binding] : ctx.variable_instances)
    if (binding.instance.instantiation == Instantiation::Definition)
      if (auto it = ctx.globals.find(key); it != ctx.globals.end())
        roots.push_back(it->second->symbol);
  auto used = ir::select_definitions(module, ir::DefinitionScope::Unit, roots);
  bool storage = std::ranges::any_of(ctx.functions, [&](const Function &f) {
    return f.loc.file == "<implicit>" && used.contains(f.symbol);
  });
  bool contracts = used.contains("__cf_contract_dispatch") ||
                   used.contains("__cf_default_contract_handler");
  if ((storage || contracts) && !ctx.opt.resources.empty()) {
    // The implicit declarations do not make any standard-library name
    // visible. Compile the needed weak defaults in an isolated context,
    // independent of user macros and header search paths.
    CompileRequest opts{ctx.opt.project};
    opts.epoch = ctx.opt.epoch;
    opts.warning = ctx.opt.warning;
    opts.cross_linux = ctx.opt.cross_linux;
    opts.windows_sdk = ctx.opt.windows_sdk;
    opts.target = ctx.opt.target;
    opts.dialect = ctx.opt.dialect;
    opts.resources = ctx.opt.resources;
    opts.freestanding = ctx.opt.freestanding || ctx.opt.nostdlib;
    opts.nostdlib = ctx.opt.nostdlib;
    opts.eager_library = contracts;
    string includes = storage ? "#include <new>\n" : "";
    if (contracts)
      includes += "#include <__cf/contract_handler>\n";
    auto header = Preprocessor(opts).run("<implicit>", includes);
    Context runtime(opts);
    Parser(runtime, header.parser_tokens()).translation_unit();
    vector<ir::Module> units;
    units.push_back(std::move(module));
    units.push_back(lower_unit(runtime));
    module = ir::merge(std::move(units));
    ir::select_definitions(module, ir::DefinitionScope::Unit, roots);
  }
  return module;
}
} // namespace cf::front
