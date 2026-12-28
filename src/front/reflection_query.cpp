#include "front/parser.hpp"
#include "front/reflection.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <array>

namespace cf::front {
namespace {
using enum Entity;
constexpr string_view symbols[] = {
    "new", "delete", "new[]", "delete[]", "co_await", "()", "[]", "->",  "->*",
    "~",   "!",      "+",     "-",        "*",        "/",  "%",  "^",   "&",
    "=",   "|",      "+=",    "-=",       "*=",       "/=", "%=", "^=",  "&=",
    "|=",  "==",     "!=",    "<",        ">",        "<=", ">=", "<=>", "&&",
    "||",  "<<",     ">>",    "<<=",      ">>=",      "++", "--", ","};
string operator_symbol(string name) {
  if (!name.starts_with("operator"))
    return {};
  auto suffix = name.substr(8);
  if (suffix.starts_with(' '))
    suffix.erase(0, 1);
  return suffix;
}
bool template_function(const cf::front::Template *t) {
  return t && !t->alias && !t->record && !t->variable && !t->is_concept;
}
bool named(const Reflection &r, bool specialization) {
  if (r.name.empty() || specialization)
    return false;
  auto id = unqualified(r.name);
  if (id.starts_with("__anonymous") || id.starts_with(".") ||
      id.starts_with("~"))
    return false;
  switch (r.kind) {
  case Entity::Type:
  case Base:
    return !r.type->is_const && !r.type->is_volatile &&
           (r.type->k == K::Enum ||
            (r.type->object() && !r.type->record->lambda));
  case Entity::Function:
    return !r.fn->ctor && !r.fn->dtor && !id.starts_with("operator");
  case Entity::Template:
    return !r.pattern->constructor && !id.starts_with("operator");
  case Object:
  case Value:
  case Annotation:
  case Null:
    return false;
  default:
    return !id.empty();
  }
}
} // namespace
uint64_t ReflectionStore::query(EvaluationContext &evaluation, ir::VM &vm,
                                string_view name, Operands args, Loc loc) {
  auto invalid = [&](string why) -> uint64_t {
    fail(loc, string(name) + ": " + std::move(why), "E.reflect.exception");
  };
  if (args.empty())
    return invalid("missing reflection argument");
  if (name.starts_with("pack_")) {
    if (args.size() < 2)
      return invalid("missing reflection range");
    auto prefix = args.size() - 2;
    auto count = args.back();
    if (count > vm.memory_limit / sizeof(uint64_t))
      return invalid("reflection range too large");
    Handles values(args.begin(), args.begin() + prefix);
    if (count) {
      auto bytes = vm.read(args[prefix], count * 8);
      for (size_t i = 0; i < count; ++i) {
        uint64_t id = 0;
        for (int j = 7; j >= 0; --j)
          id = (id << 8) | uint8_t(bytes[8 * i + j]);
        values.push_back(id);
      }
    }
    name.remove_prefix(5);
    if (name.starts_with("trait_"))
      return trait(evaluation, name.substr(6), values, loc);
    if (name == "member_spec" && prefix == 7)
      return member_spec(vm, values, query_site(vm, loc));
    bool probe = evaluation.mode == EvaluationContext::Mode::Probe;
    if (name == "define_aggregate" && prefix == 1) {
      Loc site = query_site(vm, loc);
      SemanticEvent event(ctx, "reflection.inject",
                          "meta.reflection.define.aggregate", site, nullptr,
                          probe);
      auto &item = get(values.front(), loc);
      event.entity(item.type);
      if (event)
        event.row()["member_count"] = int(count);
      try {
        auto result = define(evaluation, values.front(),
                             Operands(values).subspan(1), loc);
        evaluation.pending.back().observed_at = std::move(site);
        event.finish("staged");
        return result;
      } catch (const Error &error) {
        event.reject(error);
        throw;
      }
    }
    if ((name == "substitute" || name == "can_substitute") && prefix == 1) {
      auto &item = get(values.front(), loc);
      bool test = name == "can_substitute";
      Loc site = query_site(vm, loc);
      SemanticEvent event(ctx, "reflection.substitute",
                          "meta.reflection.substitute", site, item.pattern,
                          probe || test);
      if (event) {
        event.row()["operation"] = name;
        event.row()["argument_count"] = int(count);
      }
      uint64_t result;
      try {
        result = substitute(evaluation, item, Operands(values).subspan(1), site,
                            event);
      } catch (const Error &error) {
        event.reject(error);
        throw;
      }
      event.finish(result ? "substituted" : "substitution-failed");
      if (test)
        return result != 0;
      if (!result)
        return invalid("invalid template specialization");
      return result;
    }
    return invalid("unrecognized reflection range operation");
  }
  if (name.starts_with("trait_"))
    return trait(evaluation, name.substr(6), args, loc);
  auto text = [&](string data, bool utf8 = false) {
    data.push_back(0);
    auto elem = ctx.types.qualify(ctx.types[utf8 ? K::Char8 : K::Char], true);
    auto t = ctx.types.array(elem, int(data.size()), loc);
    return promote(vm, ir::Data{"", std::move(data), 1, true, true}, t, true);
  };
  if (name == "ptr_symbol" || name == "ptr_u8symbol") {
    if (args[0] >= std::size(symbols))
      return invalid("invalid operator");
    return text(string(symbols[args[0]]), name == "ptr_u8symbol");
  }
  if (name == "literal" || name == "reflect" || name == "array" ||
      name == "reflect_object" || name == "reflect_function" ||
      name == "ptr_extract" || name == "object_of" || name == "constant_of")
    return operation(vm, name, args, loc);
  auto id = args.front();
  auto &r = get(id, loc);
  if (name == "designator" && id) {
    if (!r.represents_type() || !r.type->object())
      return invalid("expected a class type or the null reflection");
    if (evaluation.staged(r.type))
      return invalid("expected a complete class");
    Parser p(ctx, {});
    p.complete_class(r.type, loc);
    if (!r.type->record->complete)
      return invalid("expected a complete class");
    return id;
  }
  if (name == "designator")
    return 0;
  if (name.starts_with("ptr_list_") && args.size() == 4) {
    auto items = list(evaluation, name.substr(9), id, args[1], loc, args[2]);
    auto word = [](uint64_t n) {
      string bytes(8, 0);
      for (int i = 0; i < 8; ++i)
        bytes[i] = char(n >> (8 * i));
      return bytes;
    };
    vm.write(args[3], word(items.size()));
    if (items.empty())
      return 0;
    ir::Data image{
        ".Lcf.sequence." + to_string(ctx.unique++), {}, 8, true, true};
    for (auto item : items)
      image.bytes += word(item);
    return vm.publish(image);
  }
  if (args.size() == 3 &&
      (name == "is_accessible" || name.starts_with("has_inaccessible_"))) {
    if (name == "is_accessible")
      return accessible(r, args[1], loc, args[2]);
    auto query = name.substr(17);
    if (query != "bases" && r.represents_type() && r.type->object() &&
        r.type->record->lambda)
      return invalid("closure types have no portable member list");
    auto source = string(query) + "_of";
    return list(evaluation, source, id, args[1], loc, args[2]).size() !=
           list(evaluation, source, id, 0, loc).size();
  }
  auto k = r.kind;
  auto t = r.type;
  if (name == "extent" && args.size() == 2 && r.represents_type()) {
    auto index = args[1];
    while (index && t->array()) {
      t = t->elem;
      --index;
    }
    return t->array() ? t->count : 0;
  }
  auto f = k == Entity::Function ? r.fn : nullptr;
  auto v = r.var;
  auto def = k == Entity::Template ? r.pattern : nullptr;
  auto instance =
      t && k == Entity::Type ? ctx.instances.find(t) : ctx.instances.end();
  bool specialization = instance != ctx.instances.end() ||
                        (f && f->function_template) || arguments.contains(id);
  auto decl = [&] {
    return r.owner || (k == Entity::Type && !scope_of(r.name).empty() &&
                       ctx.names.contains(scope_of(r.name)));
  };
  auto access = [&]() -> std::optional<Access> {
    if (k == Base || k == Field || (k == Entity::Variable && v->owner))
      return v->access;
    if (f && f->owner)
      return f->access;
    if (def && def->owner)
      return def->access;
    auto it = ctx.type_access.find(r.name);
    if (it != ctx.type_access.end())
      return it->second.second;
    return {};
  };
  if (name == "has_identifier")
    return named(r, specialization);
  if (name == "ptr_identifier" || name == "ptr_u8identifier") {
    if (!named(r, specialization))
      return invalid("no identifier for this reflection");
    return text(unqualified(k == Base ? t->name : r.name),
                name == "ptr_u8identifier");
  }
  if (name == "ptr_display" || name == "ptr_u8display") {
    auto s = r.name;
    if (k == Null)
      s = "std::meta::info{}";
    if (k == Namespace && s.empty())
      s = "::";
    if (k == Value && r.image) {
      if (t->integral() || t->k == K::Enum) {
        auto bits = ir::normalize(expression(r, loc)->bits, t->ir_type());
        s = ir::sign(t->ir_type()) ? to_string(int64_t(bits)) : to_string(bits);
      } else
        s = t->name + "{}";
    }
    return text(s, name == "ptr_u8display");
  }
  if (name == "line")
    return r.loc.line;
  if (name == "column")
    return r.loc.column;
  if (name == "ptr_file")
    return text(r.loc.file);
  if (name == "ptr_function")
    return text(r.fn ? unqualified(r.fn->name) : "");
  if (name == "dealias")
    return k == Entity::Alias || k == NamespaceAlias ? r.target : id;
  if (name == "type_of") {
    if (!t || r.represents_type() || k == Binding ||
        (f && (f->ctor || f->dtor)))
      return invalid("reflection does not have a type");
    return type(k == Entity::Parameter ? t->plain : t);
  }
  if (name == "is_type")
    return r.represents_type();
  if (name == "is_type_alias")
    return k == Entity::Alias;
  if (name == "is_namespace")
    return k == Namespace || k == NamespaceAlias;
  if (name == "is_namespace_alias")
    return k == NamespaceAlias;
  if (name == "is_function")
    return f != nullptr;
  if (name == "is_variable")
    return k == Entity::Variable;
  if (name == "is_object")
    return k == Object;
  if (name == "is_value")
    return k == Value;
  if (name == "is_structured_binding")
    return k == Binding;
  if (name == "is_base")
    return k == Base;
  if (name == "is_nonstatic_data_member")
    return k == Field && !v->name.empty();
  if (name == "is_enumerator")
    return k == Enumerator;
  if (name == "is_annotation")
    return k == Annotation;
  if (name == "is_data_member_spec")
    return k == MemberSpec;
  if (name == "is_public")
    return access() == Access::Public;
  if (name == "is_private")
    return access() == Access::Private;
  if (name == "is_protected")
    return access() == Access::Protected;
  if (name == "is_static_member")
    return (f && f->owner && f->is_static) ||
           (k == Entity::Variable && r.owner);
  if (name == "is_bit_field")
    return k == Field && v->is_bit_field();
  if (name == "is_mutable_member")
    return k == Field && v->mutable_field;
  if (name == "has_default_member_initializer")
    return k == Field && v->has_initializer();
  if (name == "is_virtual")
    return (f && f->is_virtual) || (k == Base && v->is_virtual_base);
  if (name == "is_pure_virtual")
    return f && f->pure;
  if (name == "is_override")
    return f && f->is_override;
  if (name == "is_final")
    return (f && f->is_final) ||
           (r.represents_type() && t->object() && t->record->is_final);
  if (name == "is_explicit")
    return f && f->explicit_ctor;
  if (name == "is_deleted")
    return f && f->is_deleted;
  if (name == "is_defaulted")
    return f && f->defaulted;
  if (name == "is_user_declared")
    return f && f->loc.file != "<implicit>";
  if (name == "is_user_provided")
    return f && !f->is_deleted && !f->defaulted_first() &&
           f->loc.file != "<implicit>";
  if (name == "is_const")
    return f ? f->is_const : t && (t->is_const || t->function_const);
  if (name == "is_volatile")
    return f ? f->is_volatile : t && (t->is_volatile || t->function_volatile);
  if (name == "is_lvalue_reference_qualified")
    return t && t->function_ref == K::Ref;
  if (name == "is_rvalue_reference_qualified")
    return t && t->function_ref == K::RRef;
  if (name == "is_noexcept")
    return t && t->k == K::Fn && t->no_throw;
  if (name == "is_class_member")
    return k != Base && decl();
  if (name == "is_namespace_member") {
    auto p = parent(r);
    return p && get(p, loc).kind == Namespace;
  }
  if (name == "has_static_storage_duration")
    return k == Object || ((k == Entity::Variable || k == Binding) &&
                           v->storage == Storage::Global && !v->thread_storage);
  if (name == "has_thread_storage_duration")
    return v && v->thread_storage;
  if (name == "has_automatic_storage_duration")
    return (k == Entity::Variable || k == Binding) &&
           (v->storage == Storage::Local || v->storage == Storage::Parameter);
  if (name == "has_c_language_linkage")
    return (f && f->c_link) || (v && v->c_link);
  if (name == "has_module_linkage" || name == "has_external_linkage" ||
      name == "has_linkage" || name == "has_internal_linkage") {
    NameLinkage linkage = NameLinkage::None;
    if (f)
      linkage = name_linkage(ctx, *f);
    else if (def)
      linkage = name_linkage(ctx, *def);
    else if (k == Entity::Variable)
      linkage =
          r.pattern ? name_linkage(ctx, *r.pattern) : name_linkage(ctx, *v);
    else if (k == Entity::Type && !r.fn)
      linkage = name_linkage(ctx, t);
    else if (k == Namespace && !r.name.empty())
      linkage = r.name.contains("__anonymous") ? NameLinkage::Internal
                                               : NameLinkage::External;
    if (name == "has_linkage")
      return linkage != NameLinkage::None;
    if (name == "has_module_linkage")
      return linkage == NameLinkage::Module;
    return linkage == (name == "has_external_linkage" ? NameLinkage::External
                                                      : NameLinkage::Internal);
  }
  if (name == "is_complete_type" || name == "is_enumerable_type") {
    if (!r.represents_type())
      return false;
    if (evaluation.staged(t))
      return false;
    Parser p(ctx, {});
    p.complete_class(t, loc);
    if (name == "is_complete_type")
      return t->k == K::Fn || !t->incomplete();
    return (t->object() && t->record->complete) ||
           (t->k == K::Enum && ctx.enumerators.contains(t->plain));
  }
  if (name == "is_function_parameter")
    return k == Entity::Parameter;
  if (name == "is_explicit_object_parameter")
    return k == Entity::Parameter && v && v->object_parameter;
  if (name == "has_default_argument")
    return k == Entity::Parameter && v && v->has_initializer();
  if (name == "is_vararg_function")
    return t && t->k == K::Fn && t->variadic;
  if (name == "variable_of") {
    if (k != Entity::Parameter || !v)
      return invalid("parameter does not designate a variable");
    return variable(v, r.fn);
  }
  if (name == "return_type_of") {
    if (!t || t->k != K::Fn || (f && (f->ctor || f->dtor)))
      return invalid("expected a function or function type");
    return type(t->elem);
  }
  if (name == "has_parent" || name == "parent_of") {
    auto p = (f && f->c_link) || (v && v->c_link) ? 0 : parent(r);
    if (name == "has_parent")
      return p != 0;
    if (!p)
      return invalid("reflection has no parent");
    return p;
  }
  if (name == "has_template_arguments")
    return specialization;
  if (name == "template_of") {
    if (instance != ctx.instances.end()) {
      auto it = ctx.generic.find(instance->second.name);
      if (it != ctx.generic.end())
        for (auto t : it->second)
          if (!t->partial && !t->guide)
            return pattern(t);
    }
    if (specialization && r.pattern)
      return pattern(r.pattern);
    return invalid("reflection is not a specialization");
  }
  if (name == "is_template")
    return def != nullptr;
  if (name == "is_class_template")
    return def && def->record;
  if (name == "is_alias_template")
    return def && def->alias;
  if (name == "is_variable_template")
    return def && def->variable && !def->is_concept;
  if (name == "is_function_template")
    return template_function(def);
  if (name == "is_concept")
    return def && def->is_concept;
  bool constructor = f && f->ctor;
  bool transfer = f && transfer_member(*f);
  bool move =
      transfer && f->non_object_parameters().front()->type->k == K::RRef;
  bool zero = constructor && std::ranges::all_of(f->params, [](auto p) {
                return p->has_initializer();
              });
  if (name == "is_constructor")
    return constructor;
  if (name == "is_constructor_template")
    return def && def->constructor;
  if (name == "is_default_constructor")
    return zero;
  if (name == "is_copy_constructor")
    return constructor && transfer && !move;
  if (name == "is_move_constructor")
    return constructor && move;
  if (name == "is_assignment")
    return f && f->name.ends_with("::operator=");
  if (name == "is_copy_assignment")
    return !constructor && transfer && !move;
  if (name == "is_move_assignment")
    return !constructor && move;
  if (name == "is_destructor")
    return f && f->dtor;
  if (name == "is_special_member_function")
    return f && (transfer || zero || f->dtor);
  if (name == "operator_of" || name.contains("operator") ||
      name.starts_with("is_conversion_function")) {
    auto op = operator_symbol(unqualified(r.name));
    auto it = std::ranges::find(symbols, op);
    if (name == "operator_of") {
      if (it == std::end(symbols) || (!f && !template_function(def)))
        return invalid("expected an operator");
      return it - std::begin(symbols);
    }
    if (name.ends_with("_template") ? !template_function(def) : !f)
      return false;
    if (name.starts_with("is_literal_operator"))
      return op.starts_with("\"\"");
    if (name.starts_with("is_conversion_function"))
      return !op.empty() && !op.starts_with("\"\"") && it == std::end(symbols);
    return it != std::end(symbols);
  }
  if (name == "offset") {
    if (k != Field && k != Base)
      return invalid("expected a non-static data member or direct base");
    return 8 * uint64_t(v->offset) + v->bit_shift;
  }
  if (name == "size_of" || name == "alignment_of" || name == "bit_size_of") {
    if (!t || t->k == K::Fn)
      return invalid("expected an object type");
    if (evaluation.staged(t))
      return invalid("incomplete type");
    Parser p(ctx, {});
    p.complete_class(t, loc);
    if (t->incomplete() && !t->ref())
      return invalid("incomplete type");
    if (k == Field && v->is_bit_field()) {
      if (name == "bit_size_of")
        return v->bit_width;
      return invalid("cannot obtain size or alignment of a bit-field");
    }
    if (name == "alignment_of")
      return t->ref() ? 8 : t->align();
    return (name == "bit_size_of" ? 8 : 1) * (t->ref() ? 8 : t->size());
  }
  return invalid("unsupported reflection query");
}
} // namespace cf::front
