#include "front/character.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/temporary.hpp"
#include <algorithm>
#include <bit>
#include <climits>
#include <cmath>

namespace cf::front {
// [dcl.init] Default-initialization of an ordinary scalar leaves its
// storage alone. Value-initialization supplies the zeroing step only when
// the selected default constructor is not user-provided.
Expr Parser::default_initialize(Ty type, const Loc &loc, bool zero) {
  Depth guard(*this);
  complete_class(type, loc);
  if (!zero && type->is_const &&
      !const_default_constructible(type, ctx.opt.dialect.year))
    diagnostic(loc,
               "const object of type '" + type->name +
                   "' requires an initializer",
               "E.init.const");
  if (type->array()) {
    // Value-initialization of an array value-initializes each element.
    // A user-provided element constructor must not observe a blanket fill.
    auto element = default_initialize(type->elem, loc, zero);
    if (!element)
      return nullptr;
    auto result = ctx.make(N::Init, loc, type, {}, "default");
    if (element) {
      result->children.push_back(element);
      result->bits = type->count;
    }
    return result;
  }
  if (!type->object()) {
    if (type->ref())
      diagnostic(loc, "reference must have an initializer");
    return zero ? ctx.literal(loc, type, type->zero_bits()) : nullptr;
  }
  auto &r = *type->record;
  if (r.default_form != DefaultConstructor::Template)
    complete_default(r);
  if (r.default_form != DefaultConstructor::Implicit) {
    auto name = r.name + "::" + unqualified(r.name);
    auto set = functions(name, {}, loc);
    if (!set.empty() || ctx.generic.contains(name)) {
      auto f = resolve(set, {}, nullptr, loc, name);
      auto result = invoke(f, {}, nullptr, loc);
      if (zero && f->defaulted_first())
        result->bits = 1;
      return result;
    }
  }
  if (r.default_ctor.deleted)
    diagnostic(loc,
               "use of deleted default constructor for '" + type->name + "'",
               "E.ctor.deleted");
  request_destruction(r, loc, false);
  auto result = ctx.make(N::Init, loc, type, {}, zero ? "value" : "default");
  // An implicit default constructor initializes subobjects in the
  // class's access context, including protected direct base constructors.
  Parser body(ctx, {});
  body.owner = &r;
  body.ns = scope_of(r.name);
  body.template_depth = template_depth;
  body.unevaluated = unevaluated;
  body.discarded_use = discarded_use;
  for (auto f : r.fields) {
    if (r.abstract && f->is_virtual_base) {
      result->children.push_back(nullptr);
      continue;
    }
    if (r.is_union && !f->has_initializer())
      continue;
    body.initializing_base = f->is_base ? f->type->record : nullptr;
    auto init = f->has_initializer()
                    ? body.default_at(body.member_default(f), r.loc, r.name)
                    : body.default_initialize(f->type, loc);
    if (!unevaluated && !discarded_use)
      check_member_binding(f, init, loc);
    if (r.is_union)
      result->var = f;
    result->children.push_back(init);
  }
  return result;
}

// [dcl.init.aggr] The bound counts explicitly initialized elements,
// including those initialized by several clauses through brace elision.
Ty Parser::array_bound(Ty type, Expr init, const Loc &loc) {
  if (!type->array() || type->count || !init)
    return type;
  auto &args = init->children;
  if (character_array(type)) {
    auto source =
        init->kind == N::Init && args.size() == 1 ? args.front() : init;
    if (source->kind == N::String)
      return ty.array(type->elem, source->type->count, loc);
  }
  if (init->kind != N::Init)
    return type;
  if (args.empty())
    diagnostic(loc, "cannot deduce array bound from an empty initializer",
               "E.type.array");
  if (!type->elem->aggregate() || init->text == "direct")
    return ty.array(type->elem, int(args.size()), loc);
  int bound = 0;
  for (size_t used = 0; used < args.size(); ++bound)
    aggregate_clause(type->elem, args, used);
  return ty.array(type->elem, bound, loc);
}

Expr Parser::copy_initialize(Ty type, Expr value, bool list) {
  // Copy-list-initialization must reject a selected explicit constructor.
  if (value->kind == N::Init && !value->type)
    return convert(value, type);
  return initialize(type, value, list);
}

Expr Parser::initialize_aggregate(Ty type, const Args &args, const Loc &loc,
                                  bool parens) {
  auto &r = *type->record;
  // [dcl.init.aggr] Potential invocation is checked at the use site.
  for (auto field : r.fields)
    if (!field->anonymous_union)
      require_destructor(field->type, loc);
  if (r.is_union && args.empty())
    for (auto field : r.fields)
      if (field->has_initializer()) {
        auto result =
            ctx.make(N::Init, loc, type, {member_default(field, loc)});
        result->var = field;
        return result;
      }
  size_t max =
      r.is_union ? std::min<size_t>(r.fields.size(), 1) : r.fields.size();
  size_t consumed = 0;
  Args members;
  for (size_t i = 0; i < max; ++i) {
    auto f = r.fields[i];
    // [dcl.init.general] Parentheses have one expression per element.
    // Only braced lists appertain to subobjects through brace elision.
    Expr init = parens ? (consumed < args.size() ? args[consumed++] : nullptr)
                       : aggregate_clause(f->type, args, consumed);
    if (!init && f->has_initializer()) {
      members.push_back(member_default(f, loc));
      continue;
    }
    if (!init && f->type->ref())
      diagnostic(loc,
                 "missing initializer for reference member '" + f->name + "'");
    if (!init && parens) {
      members.push_back(default_initialize(f->type, loc, true));
      continue;
    }
    if (!init)
      init = ctx.make(N::Init, loc);
    members.push_back(copy_initialize(f->type, init, !parens));
  }
  if (consumed < args.size())
    diagnostic(loc, "too many initializers for '" + type->name + "'");
  return ctx.make(N::Init, loc, type, std::move(members),
                  parens ? "direct" : "");
}

Expr Parser::direct_list(Ty type, Expr value) {
  // [dcl.init.list] A single scalar may directly initialize an enum
  // with a fixed base. Check narrowing on the underlying type first.
  if (type->k == K::Enum && type->fixed_base && value->children.size() == 1 &&
      value->text != "designated") {
    auto v = value->arg();
    if (v->type && v->type->scalar() && v->type->plain != type->plain &&
        rank(v, type->elem) < 99)
      return convert(initialize(type->elem, v, true), type,
                     Conversion::Explicit);
  }
  if (type->scalar() && value->children.size() == 1 &&
      value->text != "designated" && value->arg()->type)
    return convert(value->arg(), type, Conversion::DirectList);
  return initialize(type, value, true);
}
// [over.match.list] Phase one uses the entire list as one argument.
// Both implicit conversion ranking and actual construction must agree on
// whether to retry with the individual clauses. Do not instantiate a
// constructor body to determine its viability.
Overloads Parser::initializer_list_candidates(const string &name, Expr list) {
  auto set = functions(name, {list}, list->loc);
  std::erase_if(set, [&](auto ctor) {
    auto &params = ctor->params;
    if (params.empty() || (params.size() > 1 && !params[1]->has_initializer()))
      return true;
    auto first = params[0]->type;
    auto target = first->ref() ? first->elem->plain : first->plain;
    return !target->name.starts_with("std::initializer_list<") ||
           rank(list, first) >= 99 || !eligible(ctor);
  });
  return set;
}

// [over.best.ics] In phase two, a single nested initializer list may
// not use a user-defined conversion to supply the constructor's first
// parameter of the same class. Apply this while ranking an outer call
// as well as when constructing its selected argument.
void Parser::restrict_nested_list(Ty type, const Args &items, Overloads &set) {
  if (items.size() != 1 || items[0]->type || items[0]->kind != N::Init)
    return;
  std::erase_if(set, [&](Function *ctor) {
    if (ctor->params.empty())
      return false;
    auto first = ctor->params.front()->type;
    auto dest = first->ref() ? first->elem : first;
    return dest->plain == type->plain && rank(items[0], first) == 4;
  });
}

// [dcl.init.aggr] An expression that can initialize the whole element
// appertains to it. Otherwise, recurse into a nonempty aggregate before
// consuming a clause. Use the same grouping during overload resolution.
Expr Parser::aggregate_clause(Ty type, const Args &clauses, size_t &consumed) {
  if (consumed == clauses.size())
    return nullptr;
  Depth guard(*this);
  auto next = clauses[consumed];
  size_t elements = 0;
  // Only an untyped braced-init-list supplies explicit braces for this
  // subobject. T{...} is a typed expression even when its AST is N::Init.
  if ((next->kind != N::Init || next->type) && type->aggregate()) {
    if (type->array()) {
      if (!(character_array(type) && next->kind == N::String))
        elements = type->count;
    } else {
      complete_class(type, next->loc);
      auto &r = *type->record;
      if (r.aggregate() && !r.fields.empty() && rank(next, type) >= 99)
        elements = r.is_union ? 1 : r.fields.size();
    }
  }
  if (!elements) {
    ++consumed;
    return next;
  }
  Args group;
  for (size_t i = 0; i < elements && consumed < clauses.size(); ++i) {
    auto elem = type->array() ? type->elem : type->record->fields[i]->type;
    group.push_back(aggregate_clause(elem, clauses, consumed));
  }
  return ctx.make(N::Init, next->loc, nullptr, std::move(group));
}

// [over.ics.list] Only viability is tested here. In particular, the
// order of designators is checked *after* the selected overload is known.
bool Parser::aggregate_viable(Record &r, Expr list) {
  const auto &args = list->children;
  bool designated = list->text == "designated";
  if (r.is_union && args.empty())
    return true;
  if (r.is_union && designated && args.size() != 1 && !r.has_anonymous_struct)
    return false;
  size_t used = 0;
  for (auto field : r.fields) {
    Expr arg = nullptr;
    if (designated) {
      if (field->injects_members()) {
        Args group;
        for (auto item : args)
          if (field->type->record->field(item->text))
            group.push_back(item);
        if (!group.empty()) {
          used += group.size();
          arg = ctx.make(N::Init, list->loc, nullptr, std::move(group),
                         "designated");
        }
      } else if (!field->is_base)
        for (auto item : args)
          if (field->name == item->text) {
            arg = item->arg();
            ++used;
            break;
          }
    } else
      arg = aggregate_clause(field->type, args, used);
    if (!arg &&
        (r.is_union || field->has_initializer() || field->anonymous_union))
      continue;
    if (!arg && field->type->ref())
      return false;
    if (arg && arg->kind == N::String && character_array(field->type))
      continue;
    Node empty{N::Init, list->loc};
    if (rank(arg ? arg : &empty, field->type) >= 99)
      return false;
    if (r.is_union)
      break;
  }
  return used == args.size();
}

// Check the expression entering the standard conversion, including the
// result of a user-defined conversion selected for a scalar element.
void Parser::check_narrowing(Ty type, Expr value) {
  auto loc = value->loc;
  if (value->type->plain != type->plain && value->type->number() &&
      type->number()) {
    auto from = value->type;
    if (from->k == K::Enum)
      from = from->elem;
    bool narrowing = false;
    if (from->real() && !type->real())
      narrowing = true;
    else if ((from->integral() && type->real()) ||
             (from->real() && type->real() && from->rank() > type->rank()) ||
             (from->integral() && type->integral() &&
              (from->size() > type->size() ||
               (ir::sign(from->ir_type()) != ir::sign(type->ir_type()) &&
                (ir::sign(from->ir_type()) || from->size() >= type->size())) ||
               type->k == K::Bool))) {
      auto c = try_constant(ctx, value);
      narrowing = true;
      if (c) {
        auto v =
            ir::evaluate(ir::Cast, from->ir_type(), type->ir_type(), c->bits);
        if (v && from->real() && type->real()) {
          // [dcl.init.list] Loss of precision is allowed for a
          // floating-point constant. Overflow still narrows.
          auto finite = [](Ty t, uint64_t bits) {
            return t->ir_type() == ir::F32
                       ? std::isfinite(std::bit_cast<float>(uint32_t(bits)))
                       : std::isfinite(std::bit_cast<double>(bits));
          };
          narrowing = finite(from, c->bits) && !finite(type, *v);
        } else if (v) {
          auto back =
              ir::evaluate(ir::Cast, type->ir_type(), from->ir_type(), *v);
          narrowing = !back || *back != c->bits;
          if (from->integral() && type->integral() &&
              ir::sign(from->ir_type()) != ir::sign(type->ir_type()) &&
              (ir::sign(from->ir_type()) ? int64_t(c->bits) < 0
                                         : int64_t(*v) < 0))
            narrowing = true;
        }
      }
    }
    // [dcl.init.list] Since N4950 the width of the source
    // bit-field can make the conversion non-narrowing.
    if (narrowing && ctx.opt.dialect.year >= 23 && type->integral() &&
        from->integral()) {
      auto field = value->bit_field();
      if (field && field->bit_width < from->size() * 8) {
        int width = field->value_bits();
        bool source_signed = ir::sign(from->ir_type());
        bool target_signed = ir::sign(type->ir_type());
        int target_bits = type->k == K::Bool ? 1 : type->size() * 8;
        if ((!source_signed || target_signed) &&
            width - int(source_signed) <= target_bits - int(target_signed))
          narrowing = false;
      }
    }
    if (narrowing)
      diagnostic(loc,
                 "narrowing conversion from '" + from->name + "' to '" +
                     type->name + "'",
                 "E.init.narrowing");
  }
  if (type->k == K::Bool && (value->type->ptr() || value->type->member() ||
                             value->type->array() || value->type->k == K::Fn))
    diagnostic(loc, "narrowing pointer conversion", "E.init.narrowing");
}

Expr Parser::initialize(Ty type, Expr value, bool list_init) {
  Depth guard(*this);
  if (!value)
    return nullptr;
  auto loc = value->loc;
  complete_class(type, loc);
  if (value->kind == N::Init && !value->type) {
    auto &args = value->children;
    bool parens = value->text == "direct";
    if (type->ref()) {
      auto target = type->elem;
      if (args.size() == 1 && value->text != "designated") {
        auto arg = args.front();
        auto source = arg->type;
        if (value->text == "direct")
          return convert(arg, type, Conversion::Direct);
        // [dcl.init.list] A single reference-related element binds
        // directly. Otherwise copy-list-initialize a result object, so
        // aggregate initialization, narrowing and explicit constructors
        // obey the same rules as an ordinary copy-list-initialization.
        if (source && (source->plain == target->plain ||
                       (target->array() && !target->count && source->array() &&
                        target->elem->plain == source->elem->plain) ||
                       (source->object() && target->object() &&
                        source->record->offset_to(target->record, false) >= 0)))
          return convert(arg, type);
      }
      target = array_bound(target, value, loc);
      return convert(convert(value, target), type);
    }
    if (value->text == "designated") {
      if (!type->object() || !type->record->complete ||
          !type->record->aggregate())
        diagnostic(loc, "designated initialization requires an aggregate class",
                   "E.init.designator");
      auto &r = *type->record;
      for (auto item : args)
        if (item->text == "_")
          lookup_field(&r, item->text, item->loc);
      // [dcl.init.aggr] Potential invocation is checked at the use site.
      for (auto field : r.fields)
        if (!field->anonymous_union)
          require_destructor(field->type, loc);
      if (r.is_union && args.size() != 1 && !r.has_anonymous_struct)
        diagnostic(loc, "only one member of a union can be initialized",
                   "E.init.designator");
      Args members;
      size_t next = 0;
      for (auto field : r.fields) {
        Expr init = nullptr;
        bool direct = false;
        if (next < args.size() && args[next]->text == field->name) {
          direct = args[next]->bits;
          init = args[next++]->arg();
        } else if (field->injects_members()) {
          Args group;
          while (next < args.size() &&
                 field->type->record->field(args[next]->text))
            group.push_back(args[next++]);
          if (!group.empty())
            init =
                ctx.make(N::Init, loc, nullptr, std::move(group), "designated");
        }
        auto initialize_member = [&] {
          if (direct)
            return direct_list(field->type, init);
          if (init->kind == N::Init && !init->type)
            return convert(init, field->type);
          return initialize(field->type, init, true);
        };
        if (r.is_union) {
          if (!init)
            continue;
          if (next != args.size())
            diagnostic(args[next]->loc,
                       "only one member of a union can be initialized",
                       "E.init.designator");
          auto n = ctx.make(N::Init, loc, type, {initialize_member()});
          n->var = field;
          return n;
        }
        // [dcl.init.aggr] A default member initializer has already
        // initialized the field's type in the enclosing class context.
        // Substitution of the use location does not re-initialize it.
        if (!init && field->has_initializer()) {
          members.push_back(member_default(field, loc));
          continue;
        }
        if (!init && field->type->ref())
          diagnostic(loc, "uninitialized reference member");
        if (!init)
          init = ctx.make(N::Init, loc);
        members.push_back(initialize_member());
      }
      if (next < args.size())
        diagnostic(args[next]->loc,
                   "unknown, duplicate, or out-of-order designator '" +
                       args[next]->text + "'",
                   "E.init.designator");
      return ctx.make(N::Init, loc, type, std::move(members));
    }
    if (type->object()) {
      auto &r = *type->record;
      if (!r.complete)
        diagnostic(loc, "initializer for incomplete class '" + r.name + "'");
      if (parens)
        return construct(type, args, loc);
      if (auto element = initializer_list_element(type)) {
        if (args.size() == 1 && args.front()->type &&
            args.front()->type->plain == type->plain)
          return args.front();
        // [dcl.init.list] A nonempty backing array owns its elements.
        if (!args.empty()) {
          complete_class(element, loc);
          require_destructor(element, loc);
        }
        Args items;
        for (auto child : args)
          items.push_back(copy_initialize(element, child, true));
        return ctx.make(N::Init, loc, type, std::move(items),
                        "initializer_list");
      }
      auto name = r.name + "::" + unqualified(r.name);
      auto constructors = candidates(name);
      if (!constructors.empty() || ctx.generic.contains(name) ||
          !r.inherited_bases.empty()) {
        if (args.empty() && r.default_form != DefaultConstructor::None)
          return default_initialize(type, loc, true);
        if (list_init) {
          auto set = initializer_list_candidates(name, value);
          if (!set.empty()) {
            auto selected = resolve(set, {value}, nullptr, loc, name);
            auto first = selected->params[0]->type;
            auto target = first->ref() ? first->elem->plain : first->plain;
            auto list = initialize(target, value, true);
            return invoke_constructor(r, selected, {list}, loc);
          }
        }
        return construct(type, args, loc, Conversion::DirectList);
      }
      if (args.size() == 1 && args[0]->type && args[0]->type->object()) {
        auto source = args[0]->type;
        complete_class(source, loc);
        if (source->plain == type->plain ||
            base_offset(source->record, &r) >= 0)
          return initialize(type, args[0]);
      }
      if (!r.aggregate()) {
        if (!args.empty())
          diagnostic(loc, "class '" + type->name + "' is not an aggregate",
                     "E.init.aggregate");
        return default_initialize(type, loc, true);
      }
      return initialize_aggregate(type, args, loc, false);
    }
    if (type->array()) {
      type = array_bound(type, value, loc);
      if (character_array(type) && args.size() == 1 &&
          args.front()->kind == N::String)
        return initialize(type, args.front(), true);
      Args elements;
      for (size_t used = 0; used < args.size();) {
        if (elements.size() == size_t(type->count))
          diagnostic(loc, "too many array elements");
        auto arg =
            parens ? args[used++] : aggregate_clause(type->elem, args, used);
        elements.push_back(copy_initialize(type->elem, arg, list_init));
      }
      auto missing = type->count - int(elements.size());
      // Keep the form of the initializer for the lifetime walk. Array
      // elements can themselves contain reference members or lists.
      auto result = ctx.make(N::Init, loc, type, std::move(elements),
                             parens ? "direct" : "");
      if (missing && type->elem->aggregate()) {
        auto tail = parens ? default_initialize(type->elem, loc, true)
                           : convert(ctx.make(N::Init, loc), type->elem);
        // A counted loop can finish the temporaries from each iteration
        // only when none of them belongs to the enclosing declaration.
        // Keep separate initializer positions for extended objects. Share
        // the parsed expression, just as for a repeated member default.
        size_t owners = 0;
        binding_sources(
            tail, [&](Expr e) { owners += materialized_binding(e); }, false);
        if (owners) {
          // Bound the expansion of a compact array tail, including nested
          // arrays. Ordinary value-initialized arrays still use a loop.
          if (owners > 65536u / unsigned(missing))
            diagnostic(loc,
                       "too many lifetime-extended temporaries in implicit "
                       "array initializers",
                       "E.init.limit");
          result->children.resize(type->count, tail);
        } else {
          result->children.push_back(tail);
          result->bits = missing;
        }
      }
      return result;
    }
    if (args.empty())
      return ctx.literal(loc, type, type->zero_bits());
    if (args.size() != 1)
      diagnostic(loc, "excess elements in scalar initializer");
    if (value->text == "direct" && args.front()->type)
      return convert(args.front(), type, Conversion::Direct);
    return initialize(type, args.front(), list_init);
  }
  if (type->array()) {
    if (value->kind != N::String)
      diagnostic(loc, "array initialization requires a braced list or string");
    if (!string_compatible(type, value->type, ctx.opt.dialect.year))
      diagnostic(loc, "string literal has incompatible character type",
                 "E.init.string");
    if (value->type->count > type->count)
      diagnostic(loc, "string is too long for the destination array");
    return value;
  }
  // [dcl.init.general] Copy-initialization from a derived class considers
  // the non-explicit constructors before a derived-to-base conversion.
  if (type->object() && value->type && value->type->object() &&
      value->type->plain != type->plain) {
    complete_class(value->type, loc);
    if (base_offset(value->type->record, type->record) >= 0)
      return construct(type, {value}, loc, Conversion::Implicit);
  }
  auto result = convert(value, type,
                        list_init && type->scalar() ? Conversion::CopyList
                                                    : Conversion::Implicit);
  if (type->object() && (result->lvalue || result->xvalue)) {
    auto plan = implicit_transfer(type, result->xvalue, result->type->is_const);
    if (plan.bind_copy) {
      if (plan.deleted)
        diagnostic(loc,
                   "no non-explicit constructor for copy-initialization of '" +
                       type->name + "'",
                   "E.init.explicit");
      // Recomputing the transfer from the same reference could select
      // an explicit constructor again. Keep the filtered candidate.
      return invoke(plan.selected, {result}, nullptr, loc);
    }
    if (!plan.deleted && plan.needs_arguments())
      return invoke(plan.method, {result}, nullptr, loc);
    prepare_transfer(type, false, result->xvalue, result->type->is_const, loc,
                     result);
  }
  return result;
}
Expr Parser::direct_paren(Ty type, Args args, const Loc &loc) {
  if (type->object())
    return construct(type, std::move(args), loc);
  // Parenthesized member initializers use direct initialization,
  // including explicit conversions to the declared reference type.
  return initialize(type,
                    ctx.make(N::Init, loc, nullptr, std::move(args), "direct"));
}

Expr Parser::initializer(Ty type, bool direct) {
  auto loc = peek().loc;
  if (is("{"))
    return direct_list(type, braced());
  if (direct && take("("))
    return direct_paren(type, list(")"), loc);
  return initialize(type, expression(2));
}
} // namespace cf::front
