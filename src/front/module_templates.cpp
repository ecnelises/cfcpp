#include "front/match.hpp"
#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
const Template *ModuleDeclarations::find_type_template(const Context &ctx,
                                                       const ModuleScope &scope,
                                                       const string &name) {
  // Imported template bindings retain their original owner. Look up a
  // reference relative to this provider, including its own import edges.
  auto it = ctx.generic.find(scope.prefix + "::" + name);
  if (it == ctx.generic.end())
    return nullptr;
  const Template *found = nullptr;
  for (auto *def : it->second) {
    if (def->params.empty() || def->partial ||
        (!def->alias_type && !def->class_pattern) ||
        ModuleVisibility::relative(def->name) != name)
      continue;
    if (found)
      return nullptr;
    found = def;
  }
  return found;
}
namespace {
[[noreturn]] void invalid(const Loc &loc, string feature) {
  fail(loc, "invalid " + std::move(feature) + " in module type template",
       "E.module.image");
}

ValuePattern rebind_enums(const ValuePattern &pattern, const Context &ctx,
                          const ModuleScope &scope) {
  if (!pattern)
    return {};
  auto node = std::make_shared<DependentValue>(*pattern);
  if ((node->literal_kind == K::Enum || node->cast_kind == K::Enum) &&
      !node->enum_name.empty()) {
    auto found = ctx.names.find(scope.prefix + "::" + node->enum_name);
    if (found == ctx.names.end() || found->second->k != K::Enum)
      invalid(node->loc, "enumeration constant");
    node->enum_type = found->second->plain;
  }
  for (auto &a : node->call_args)
    a = rebind_enums(a, ctx, scope);
  for (auto &a : node->callee_template_args) {
    if (a.value)
      a.value = rebind_enums(a.value, ctx, scope);
    if (a.decltype_expr)
      a.decltype_expr = rebind_enums(a.decltype_expr, ctx, scope);
  }
  for (auto &a : node->concept_args) {
    if (a.value)
      a.value = rebind_enums(a.value, ctx, scope);
    if (a.decltype_expr)
      a.decltype_expr = rebind_enums(a.decltype_expr, ctx, scope);
  }
  for (auto &req : node->requirements) {
    req.expr = rebind_enums(req.expr, ctx, scope);
    for (auto &a : req.return_concept_args) {
      if (a.value)
        a.value = rebind_enums(a.value, ctx, scope);
      if (a.decltype_expr)
        a.decltype_expr = rebind_enums(a.decltype_expr, ctx, scope);
    }
  }
  for (auto &el : node->elements)
    el = rebind_enums(el, ctx, scope);
  node->left = rebind_enums(node->left, ctx, scope);
  node->right = rebind_enums(node->right, ctx, scope);
  node->third = rebind_enums(node->third, ctx, scope);
  return node;
}
} // namespace

ModuleDeclarations::Pattern ModuleDeclarations::Pattern::capture(
    const Context &ctx, const ModuleScope &scope, const DependentType &type,
    unsigned depth) {
  if (depth >= 96 || type.layers.size() > max_layers)
    unsupported(type.loc, "a deeply nested template pattern");
  Pattern p{type.loc,       type.cv,         type.layers,
            type.parameter, type.pack_index, type.decltype_expr,
            type.ttp_param};
  p.self_type = type.self_type;
  p.member_path = type.member_path;
  if (type.self_type || type.decltype_expr)
    return p;
  if (type.ttp_param) {
    for (auto &arg : type.ttp_args) {
      if (auto item = std::get_if<DependentType>(&arg))
        p.arguments.push_back(capture(ctx, scope, *item, depth + 1));
      else
        p.arguments.emplace_back().value = std::get<ValuePattern>(arg);
    }
    return p;
  }
  if (type.fixed)
    p.fixed = Type::capture(ctx, scope, type.fixed, type.loc);
  else if (type.nested) {
    auto &use = *type.nested;
    p.application = ModuleVisibility::relative(use.pattern->name);
    p.class_application = use.pattern->record;
    if (find_type_template(ctx, scope, p.application) != use.pattern)
      unsupported(type.loc, "an unbound template-id");
    for (auto &arg : use.arguments) {
      if (auto item = std::get_if<DependentType>(&arg))
        p.arguments.push_back(capture(ctx, scope, *item, depth + 1));
      else
        p.arguments.emplace_back().value = std::get<ValuePattern>(arg);
    }
  }
  return p;
}

void ModuleDeclarations::capture_templates(const Context &ctx,
                                           const ModuleScope &scope) {
  // Serialize declarations in formation order. Only previously bound
  // templates can occur in a pattern, including in a default argument.
  auto prefix = scope.prefix + "::";
  vector<const Template *> ordered;
  for (auto &[id, items] : ctx.generic) {
    if (!id.starts_with(prefix))
      continue;
    for (auto def : items) {
      if (!def->name.starts_with(prefix))
        continue;
      if (def->name != id &&
          std::ranges::any_of(using_declarations, [&](const auto &u) {
            return u.kind == "template" && u.name == id.substr(prefix.size()) &&
                   u.target == def->name.substr(prefix.size());
          }))
        continue;
      if (def->name == id && def->record && def->params.empty() &&
          def->partial && !def->owner && !def->unit_local)
        continue;
      if (def->name == id && def->variable && !def->is_concept &&
          def->params.empty() && def->partial && !def->owner &&
          !def->unit_local)
        continue;
      bool semantic_partial =
          def->partial && def->partial_pattern && !def->owner &&
          !def->unit_local && !def->params.empty() &&
          ((def->record && def->class_pattern) ||
           (def->variable && !def->is_concept && def->var_pattern));
      bool has_valid_trailing =
          def->trailing.empty() ||
          (def->func_pattern && def->func_pattern->trailing_constraint);
      if (def->name != id ||
          (!def->alias_type && !def->class_pattern && !def->var_pattern &&
           !def->func_pattern && !(def->is_concept && def->constraint_expr)) ||
          def->owner || def->unit_local ||
          (def->partial && !semantic_partial) || def->params.empty() ||
          (!def->constraint.empty() && !def->constraint_expr) ||
          !has_valid_trailing)
        unsupported(
            def->loc,
            "a template other than an unconstrained alias or aggregate");
      bool extra_primary = false;
      for (auto *other : items)
        if (other != def && other->name == id &&
            !(def->func_pattern && other->func_pattern) &&
            !(def->record && other->record &&
              ((def->partial && !other->partial) ||
               (other->partial && !other->owner && !other->unit_local &&
                (other->params.empty() || other->partial_pattern)))) &&
            !(def->variable && !def->is_concept && other->variable &&
              !other->is_concept &&
              ((def->partial && !other->partial) ||
               (other->partial && !other->owner && !other->unit_local &&
                (other->params.empty() || other->partial_pattern)))))
          extra_primary = true;
      if (extra_primary)
        unsupported(
            def->loc,
            "a template other than an unconstrained alias or aggregate");
      ordered.push_back(def);
    }
  }
  std::ranges::sort(ordered, [](auto a, auto b) {
    if (a->partial != b->partial)
      return !a->partial;
    return a->first_declaration < b->first_declaration;
  });
  for (auto def : ordered) {
    TypeTemplate entry{def->name.substr(prefix.size()), def->loc,
                       def->alias_location, def->exported && !def->partial};
    entry.constraint = def->constraint_expr;
    if (def->partial && def->partial_pattern) {
      entry.is_partial = true;
      for (auto &arg : def->partial_pattern->arguments) {
        if (auto *t = std::get_if<DependentType>(&arg))
          entry.partial_arguments.push_back(Pattern::capture(ctx, scope, *t));
        else
          entry.partial_arguments.emplace_back().value =
              std::get<ValuePattern>(arg);
      }
    }
    if (def->alias_type)
      entry.target = Pattern::capture(ctx, scope, *def->alias_type);
    else if (def->var_pattern) {
      auto &vp = *def->var_pattern;
      entry.declaration = vp.loc;
      entry.variable = VariableTemplate{
          vp.deduced_type ? Pattern{} : Pattern::capture(ctx, scope, vp.type),
          vp.value, vp.is_inline, vp.deduced_type};
    } else if (def->is_concept) {
      entry.declaration = def->loc;
      entry.is_concept = true;
    } else if (def->func_pattern) {
      auto &fp = *def->func_pattern;
      entry.declaration = fp.loc;
      FunctionTemplate ft;
      ft.deduced_result = fp.deduced_result;
      if (fp.deduced_result == DeducedReturn::None)
        ft.result = Pattern::capture(ctx, scope, fp.result);
      for (auto &p : fp.params)
        ft.params.push_back({p.name, p.loc,
                             Pattern::capture(ctx, scope, p.type),
                             p.default_value, false, p.is_pack});
      ft.return_expr = fp.return_expr;
      ft.trailing_constraint = fp.trailing_constraint;
      ft.is_constexpr = fp.is_constexpr;
      ft.is_consteval = fp.is_consteval;
      ft.is_inline = fp.is_inline;
      ft.is_noexcept = fp.is_noexcept;
      ft.is_deleted = fp.is_deleted;
      ft.deletion_message = fp.deletion_message;
      ft.noexcept_expr = fp.noexcept_expr;
      entry.function = std::move(ft);
    } else {
      auto &pattern = *def->class_pattern;
      entry.declaration = pattern.loc;
      auto capture_class = [&](auto &&self_cc, const DependentClass &pattern,
                               unsigned depth) -> ClassTemplate {
        if (depth > 8)
          unsupported(pattern.loc, "deeply nested class in template");
        ClassTemplate body{pattern.is_class, pattern.is_union,
                           pattern.is_final};
        for (auto &b : pattern.bases)
          body.bases.push_back({Pattern::capture(ctx, scope, b.type), b.loc,
                                b.access, b.is_virtual});
        FileSet seen;
        for (auto &ne : pattern.nested_enums) {
          if (!seen.insert(ne.name).second)
            unsupported(ne.loc, "duplicate template nested enum");
          ClassTemplate::TemplateNestedEnum out;
          out.name = ne.name;
          out.location = ne.loc;
          out.scoped = ne.scoped;
          out.fixed_base = ne.fixed_base;
          out.underlying = string(DependentValue::integral_name(ne.underlying));
          out.access = ne.access;
          for (auto &e : ne.enumerators)
            out.enumerators.push_back({e.name, e.loc, e.value});
          body.nested_enums.push_back(std::move(out));
        }
        for (auto &nc : pattern.nested_classes) {
          if (!seen.insert(nc.name).second)
            unsupported(nc.loc, "duplicate template nested class");
          body.nested_classes.push_back(
              {nc.name, nc.loc, nc.pattern->loc, nc.access,
               std::make_shared<ClassTemplate>(
                   self_cc(self_cc, *nc.pattern, depth + 1))});
        }
        for (auto &a : pattern.aliases) {
          if (!seen.insert(a.name).second)
            unsupported(a.loc, "duplicate template nested alias");
          body.aliases.push_back(
              {a.name, a.loc, Pattern::capture(ctx, scope, a.type), a.access});
        }
        for (auto &s : pattern.statics) {
          if (!seen.insert(s.name).second)
            unsupported(s.loc, "duplicate template static member");
          body.statics.push_back({s.name, s.loc,
                                  s.deduced_type
                                      ? Pattern{}
                                      : Pattern::capture(ctx, scope, s.type),
                                  s.value, s.access, s.deduced_type});
        }
        for (auto &sa : pattern.static_asserts)
          body.static_asserts.push_back({sa.loc, sa.condition, sa.message});
        for (auto &ue : pattern.using_enums) {
          if (!ue.type || ue.type->k != K::Enum || ue.type->unit_local ||
              !ue.type->name.starts_with(prefix) ||
              !ctx.names.contains(ue.type->name))
            unsupported(ue.loc, "an unsupported template using enum");
          body.using_enums.push_back(
              {ue.type->name.substr(prefix.size()), ue.loc, ue.access});
        }
        for (auto &mu : pattern.member_usings)
          body.member_usings.push_back({Pattern::capture(ctx, scope, mu.base),
                                        mu.name, mu.loc, mu.access});
        for (auto &eq : pattern.defaulted_eqs)
          body.defaulted_eqs.push_back({eq.loc, eq.access, eq.is_friend,
                                        eq.by_value, eq.is_noexcept,
                                        eq.is_spaceship, eq.ordering,
                                        eq.noexcept_expr, eq.constraint_expr});
        for (auto &a : pattern.assigns)
          body.assigns.push_back({a.loc, a.access, a.is_move, a.is_constexpr,
                                  a.is_noexcept, a.is_defaulted, a.is_deleted,
                                  a.deletion_message, a.noexcept_expr,
                                  a.constraint_expr});
        for (auto &d : pattern.dtors)
          body.dtors.push_back(ClassTemplate::TemplateSpecialDtor{
              d.loc, d.access, d.is_constexpr, d.is_noexcept, d.is_defaulted,
              d.is_deleted, d.deletion_message, d.noexcept_expr,
              d.constraint_expr, d.body});
        for (auto &c : pattern.ctors) {
          ClassTemplate::TemplateCtor entry_c;
          entry_c.location = c.loc;
          entry_c.access = c.access;
          entry_c.is_explicit = c.is_explicit;
          entry_c.is_constexpr = c.is_constexpr;
          entry_c.is_consteval = c.is_consteval;
          entry_c.is_noexcept = c.is_noexcept;
          entry_c.is_defaulted = c.is_defaulted;
          entry_c.is_deleted = c.is_deleted;
          entry_c.deletion_message = c.deletion_message;
          entry_c.is_copy = c.is_copy;
          entry_c.is_move = c.is_move;
          entry_c.explicit_expr = c.explicit_expr;
          entry_c.noexcept_expr = c.noexcept_expr;
          entry_c.constraint_expr = c.constraint_expr;
          for (auto &p : c.params)
            entry_c.params.push_back({p.name, p.loc,
                                      Pattern::capture(ctx, scope, p.type),
                                      p.default_value});
          for (auto &ci : c.inits)
            entry_c.inits.push_back({ci.target, ci.base_index, ci.loc, ci.args,
                                     ci.value_init, ci.delegating});
          entry_c.body = c.body;
          body.ctors.push_back(std::move(entry_c));
        }
        for (auto &m : pattern.methods) {
          ClassTemplate::TemplateMethod entry_m{
              m.name,
              m.loc,
              m.deduced_result == DeducedReturn::None
                  ? Pattern::capture(ctx, scope, m.result)
                  : Pattern{},
              {},
              m.return_expr,
              m.access,
              m.is_static,
              m.is_const,
              m.is_constexpr,
              m.is_consteval,
              m.is_noexcept,
              m.is_conversion,
              m.is_explicit,
              m.is_deleted,
              m.deletion_message,
              m.ref_qualifier,
              m.deduced_result,
              m.explicit_expr,
              m.noexcept_expr,
              m.constraint_expr};
          for (auto &p : m.params)
            entry_m.params.push_back({p.name, p.loc,
                                      Pattern::capture(ctx, scope, p.type),
                                      p.default_value, p.is_object_param});
          body.methods.push_back(std::move(entry_m));
        }
        auto capture_tparams = [&](const vector<TemplateParam> &src,
                                   const Loc &dloc) {
          vector<TemplateParameter> out;
          for (size_t pi = 0; pi < src.size(); ++pi) {
            auto &param = src[pi];
            bool pack_ok =
                param.pack && pi + 1 == src.size() && !param.has_default();
            bool ttp_ok =
                param.template_params && !param.pack &&
                !param.template_params->empty() &&
                param.template_constraint.empty() && !param.has_default() &&
                std::ranges::all_of(
                    *param.template_params, [](const TemplateParam &tp) {
                      return !tp.pack && !tp.template_params &&
                             (tp.type || DependentValue::supported(tp));
                    });
            if ((param.pack && !pack_ok) ||
                (param.template_params && !ttp_ok) ||
                (!param.type && !DependentValue::supported(param)) ||
                (param.has_default() && !param.default_type &&
                 !param.default_value))
              unsupported(dloc, "a type template parameter or default");
            TemplateParameter item;
            item.name = param.name;
            item.is_pack = param.pack;
            if (param.template_params) {
              item.is_template = true;
              for (const auto &tp : *param.template_params) {
                TemplateParameter sub;
                sub.name = tp.name;
                if (!tp.type) {
                  if (!tp.value_type || tp.value_type->plain->k == K::Auto)
                    sub.value_type = "auto";
                  else {
                    auto sname =
                        DependentValue::scalar_name(tp.value_type->plain->k);
                    if (sname.empty())
                      unsupported(dloc, "a template template value parameter");
                    sub.value_type = string(sname);
                  }
                }
                item.template_params.push_back(std::move(sub));
              }
            } else if (!param.type) {
              if (!param.value_type || param.value_type->plain->k == K::Auto) {
                if (param.declared.size() != 1 ||
                    !param.declared[0].is("auto") ||
                    !param.template_constraint.empty())
                  unsupported(dloc, "a constrained or complex auto parameter");
                item.value_type = "auto";
              } else {
                auto vplain = param.value_type->plain;
                if (vplain->k == K::Ptr || vplain->k == K::Ref) {
                  if (param.default_value &&
                      (vplain->k != K::Ptr || param.default_value->left ||
                       param.default_value->parameter ||
                       param.default_value->literal_kind != K::Null))
                    unsupported(dloc,
                                "a pointer or reference parameter default");
                  item.value_type_desc =
                      Type::capture(ctx, scope, vplain, dloc);
                } else if (vplain->object()) {
                  if (param.default_value)
                    unsupported(dloc, "a structural class parameter default");
                  item.value_type_desc =
                      Type::capture(ctx, scope, vplain, dloc);
                } else if (vplain->k == K::Enum) {
                  auto rel = ModuleVisibility::relative(vplain->name);
                  auto it = ctx.names.find(scope.prefix + "::" + string(rel));
                  if (it == ctx.names.end() || it->second != vplain)
                    unsupported(dloc, "an unbound enumeration parameter type");
                  item.value_type = string(rel);
                  item.enum_value_type = true;
                } else {
                  auto sname = DependentValue::scalar_name(vplain->k);
                  if (sname.empty())
                    unsupported(dloc, "a type template parameter or default");
                  item.value_type = string(sname);
                }
              }
            }
            item.default_value = param.default_value;
            if (param.default_type)
              item.fallback = Pattern::capture(ctx, scope, *param.default_type);
            out.push_back(std::move(item));
          }
          return out;
        };
        for (auto &mt : pattern.member_templates) {
          ClassTemplate::TemplateMemberTemplate entry_mt;
          entry_mt.name = mt.name;
          entry_mt.location = mt.loc;
          entry_mt.template_params =
              capture_tparams(mt.template_params, mt.loc);
          entry_mt.deduced_result = mt.deduced_result;
          if (mt.deduced_result == DeducedReturn::None)
            entry_mt.result = Pattern::capture(ctx, scope, mt.result);
          for (auto &p : mt.params)
            entry_mt.params.push_back({p.name, p.loc,
                                       Pattern::capture(ctx, scope, p.type),
                                       p.default_value, false, p.is_pack});
          entry_mt.return_expr = mt.return_expr;
          entry_mt.constraint_expr = mt.constraint_expr;
          entry_mt.access = mt.access;
          entry_mt.is_static = mt.is_static;
          entry_mt.is_const = mt.is_const;
          entry_mt.is_constexpr = mt.is_constexpr;
          entry_mt.is_consteval = mt.is_consteval;
          entry_mt.is_noexcept = mt.is_noexcept;
          entry_mt.ref_qualifier = mt.ref_qualifier;
          entry_mt.noexcept_expr = mt.noexcept_expr;
          body.member_templates.push_back(std::move(entry_mt));
        }
        for (auto &field : pattern.fields) {
          if (!seen.insert(field.name).second &&
              (ctx.opt.dialect.year < 26 || field.name != "_"))
            unsupported(field.loc, "duplicate template fields");
          body.fields.push_back({field.name, field.loc, field.mutable_field,
                                 Pattern::capture(ctx, scope, field.type),
                                 field.value_init, field.brace_init,
                                 field.init_loc, field.default_value,
                                 field.access, field.no_unique_address,
                                 field.bit_width, field.alignment_expr});
        }
        return body;
      };
      entry.record = capture_class(capture_class, pattern, 0);
    }
    for (size_t pi = 0; pi < def->params.size(); ++pi) {
      auto &param = def->params[pi];
      bool pack_ok =
          param.pack && pi + 1 == def->params.size() && !param.has_default();
      bool ttp_ok = param.template_params && !param.pack &&
                    !param.template_params->empty() &&
                    param.template_constraint.empty() && !param.has_default() &&
                    std::ranges::all_of(
                        *param.template_params, [](const TemplateParam &tp) {
                          return !tp.pack && !tp.template_params &&
                                 (tp.type || DependentValue::supported(tp));
                        });
      if ((param.pack && !pack_ok) || (param.template_params && !ttp_ok) ||
          (!param.type && !DependentValue::supported(param)) ||
          (param.has_default() && !param.default_type && !param.default_value))
        unsupported(def->loc, "a type template parameter or default");
      TemplateParameter item;
      item.name = param.name;
      item.is_pack = param.pack;
      if (param.template_params) {
        item.is_template = true;
        for (const auto &tp : *param.template_params) {
          TemplateParameter sub;
          sub.name = tp.name;
          if (!tp.type) {
            if (!tp.value_type || tp.value_type->plain->k == K::Auto)
              sub.value_type = "auto";
            else {
              auto sname = DependentValue::scalar_name(tp.value_type->plain->k);
              if (sname.empty())
                unsupported(def->loc, "a template template value parameter");
              sub.value_type = string(sname);
            }
          }
          item.template_params.push_back(std::move(sub));
        }
      } else if (!param.type) {
        if (!param.value_type || param.value_type->plain->k == K::Auto) {
          if (param.declared.size() != 1 || !param.declared[0].is("auto") ||
              !param.template_constraint.empty())
            unsupported(def->loc, "a constrained or complex auto parameter");
          item.value_type = "auto";
        } else {
          auto vplain = param.value_type->plain;
          if (vplain->k == K::Ptr || vplain->k == K::Ref) {
            if (param.default_value &&
                (vplain->k != K::Ptr || param.default_value->left ||
                 param.default_value->parameter ||
                 param.default_value->literal_kind != K::Null))
              unsupported(def->loc, "a pointer or reference parameter default");
            item.value_type_desc = Type::capture(ctx, scope, vplain, def->loc);
          } else if (vplain->object()) {
            if (param.default_value)
              unsupported(def->loc, "a structural class parameter default");
            item.value_type_desc = Type::capture(ctx, scope, vplain, def->loc);
          } else if (vplain->k == K::Enum) {
            auto rel = ModuleVisibility::relative(vplain->name);
            auto it = ctx.names.find(scope.prefix + "::" + string(rel));
            if (it == ctx.names.end() || it->second != vplain)
              unsupported(def->loc, "an unbound enumeration parameter type");
            item.value_type = string(rel);
            item.enum_value_type = true;
          } else {
            auto sname = DependentValue::scalar_name(vplain->k);
            if (sname.empty())
              unsupported(def->loc, "a type template parameter or default");
            item.value_type = string(sname);
          }
        }
      }
      item.default_value = param.default_value;
      if (param.default_type)
        item.fallback = Pattern::capture(ctx, scope, *param.default_type);
      entry.parameters.push_back(std::move(item));
    }
    templates.push_back(std::move(entry));
  }
}

DependentType
ModuleDeclarations::Pattern::intern(Context &ctx,
                                    const ModuleScope &scope) const {
  DependentType result;
  result.loc = location;
  result.cv = cv;
  result.layers = layers;
  for (auto &layer : result.layers)
    layer.bound = rebind_enums(layer.bound, ctx, scope);
  result.parameter = parameter;
  result.pack_index = rebind_enums(pack_index, ctx, scope);
  result.decltype_expr = rebind_enums(decltype_expr, ctx, scope);
  result.ttp_param = ttp_param;
  result.self_type = self_type;
  result.member_path = member_path;
  if (self_type || result.decltype_expr)
    return result;
  if (ttp_param) {
    for (auto &arg : arguments) {
      if (arg.value)
        result.ttp_args.emplace_back(rebind_enums(arg.value, ctx, scope));
      else
        result.ttp_args.emplace_back(arg.intern(ctx, scope));
    }
    return result;
  }
  if (fixed) {
    auto t = fixed->intern(ctx, scope, location);
    if (t->plain != t || t->ptr() || t->ref() || t->array())
      invalid(location, "fixed type");
    result.fixed = t;
  } else if (!application.empty()) {
    auto def = find_type_template(ctx, scope, application);
    auto resolved_in_restore = [](const Template &t, size_t arity) {
      if (t.owner || t.partial ||
          (!t.constraint.empty() && !t.constraint_expr) ||
          (!t.trailing.empty() &&
           !(t.func_pattern && t.func_pattern->trailing_constraint)) ||
          arity > t.params.size())
        return false;
      for (auto &p : t.params) {
        if (p.pack || p.template_params)
          return false;
        if (!p.type) {
          bool pending_struct = p.value_type && p.value_type->plain->object() &&
                                !p.value_type->plain->unit_local &&
                                !p.value_type->plain->record->complete;
          if (!pending_struct && !DependentValue::supported(p))
            return false;
        }
      }
      for (size_t i = arity; i < t.params.size(); ++i)
        if (!t.params[i].default_type && !t.params[i].default_value)
          return false;
      return true;
    };
    if (!def || def->record != class_application ||
        !resolved_in_restore(*def, arguments.size()))
      invalid(location, "template-id");
    DependentApplication call{def, location};
    for (auto &arg : arguments) {
      auto &param = def->params[call.arguments.size()];
      if (param.type == bool(arg.value))
        invalid(location, "template argument kind");
      if (arg.value)
        call.arguments.emplace_back(rebind_enums(arg.value, ctx, scope));
      else
        call.arguments.emplace_back(arg.intern(ctx, scope));
    }
    result.nested = std::make_shared<DependentApplication>(std::move(call));
  }
  return result;
}

void ModuleDeclarations::restore_templates(Context &ctx,
                                           ModuleScope &scope) const {
  for (auto &entry : templates) {
    auto id = scope.prefix + "::" + entry.name;
    bool fn_template = entry.function.has_value();
    const Template *partial_primary = nullptr;
    if (entry.is_partial) {
      if (!(entry.record || entry.variable) ||
          entry.partial_arguments.empty() || entry.exported ||
          !ctx.generic.contains(id))
        invalid(entry.location, "partial specialization");
      for (auto *cand : ctx.generic.at(id))
        if (cand->record == entry.record.has_value() &&
            cand->variable == entry.variable.has_value() && !cand->is_concept &&
            !cand->partial && !cand->owner && !cand->params.empty())
          partial_primary = cand;
      if (!partial_primary ||
          entry.partial_arguments.size() > partial_primary->params.size())
        invalid(entry.location, "partial specialization primary");
      for (size_t i = entry.partial_arguments.size();
           i < partial_primary->params.size(); ++i)
        if (!partial_primary->params[i].has_default())
          invalid(entry.location, "partial specialization arity");
    }
    bool generic_ok =
        !ctx.generic.contains(id) || entry.is_partial ||
        (fn_template &&
         std::ranges::all_of(ctx.generic.at(id), [](const Template *e) {
           return !e->record && !e->alias && !e->variable;
         }));
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) || !generic_ok ||
        (!fn_template && ctx.overloads.contains(id)) ||
        ctx.globals.contains(id))
      invalid(entry.location, "declaration");
    auto &def = ctx.templates.emplace_back();
    def.loc = entry.location;
    def.name = id;
    def.scope = scope_of(id);
    def.first_declaration = ++ctx.declarations.epoch;
    def.is_concept = entry.is_concept;
    def.partial = entry.is_partial;
    def.record = entry.record.has_value();
    def.variable = entry.variable.has_value() || entry.is_concept;
    def.alias = !def.record && !def.variable && !fn_template;
    def.constraint_expr = rebind_enums(entry.constraint, ctx, scope);
    for (size_t pi = 0; pi < entry.parameters.size(); ++pi) {
      auto &item = entry.parameters[pi];
      if (item.is_pack && (pi + 1 != entry.parameters.size() || item.fallback ||
                           item.default_value))
        invalid(entry.location, "invalid template parameter pack");
      auto &param = def.params.emplace_back();
      param.name = item.name;
      param.type = item.is_type() || item.is_template;
      param.pack = item.is_pack;
      if (item.is_template) {
        if (item.is_pack || item.template_params.empty() || item.fallback ||
            item.default_value)
          invalid(entry.location, "invalid template template parameter");
        vector<TemplateParam> tps;
        for (const auto &sub : item.template_params) {
          TemplateParam tp;
          tp.name = sub.name;
          tp.type = sub.is_type();
          if (!tp.type) {
            if (sub.value_type == "auto") {
              tp.value_type = nullptr;
              tp.declared = {Token{Kind::Id, "auto", entry.location}};
            } else {
              auto found = ctx.types.builtins.find(sub.value_type);
              if (found == ctx.types.builtins.end() ||
                  (!found->second->integral() && !found->second->real() &&
                   found->second->k != K::Null))
                invalid(entry.location, "template template value parameter");
              tp.value_type = found->second->plain;
            }
          }
          tps.push_back(std::move(tp));
        }
        param.template_params = std::move(tps);
      } else if (!item.is_type()) {
        if (item.value_type_desc) {
          auto t = item.value_type_desc->intern(ctx, scope, entry.location);
          bool is_ptr_ref =
              t->plain == t && (t->k == K::Ptr || t->k == K::Ref) && t->elem &&
              !t->elem->ptr() && !t->elem->ref() && !t->elem->array() &&
              (t->elem->k != K::Fn || t->k == K::Ptr) &&
              (t->k != K::Ref || t->elem->k != K::Void);
          bool is_struct = t->plain == t && t->object() && !t->unit_local &&
                           (!t->record->complete || structural(t));
          if (!is_ptr_ref && !is_struct)
            invalid(entry.location,
                    "pointer, reference, or structural parameter type");
          if (is_struct && item.default_value)
            invalid(entry.location, "structural class parameter default");
          if (is_ptr_ref && item.default_value &&
              (t->k != K::Ptr || item.default_value->left ||
               item.default_value->parameter ||
               item.default_value->literal_kind != K::Null))
            invalid(entry.location, "pointer or reference parameter default");
          param.value_type = t;
        } else if (item.enum_value_type) {
          auto found = ctx.names.find(scope.prefix + "::" + item.value_type);
          if (found == ctx.names.end() || found->second->k != K::Enum)
            invalid(entry.location, "enumeration parameter type");
          param.value_type = found->second->plain;
        } else if (item.value_type == "auto") {
          param.value_type = nullptr;
          param.declared = {Token{Kind::Id, "auto", entry.location}};
        } else {
          auto found = ctx.types.builtins.find(item.value_type);
          if (found == ctx.types.builtins.end() ||
              (!found->second->integral() && !found->second->real() &&
               found->second->k != K::Null))
            invalid(entry.location, "scalar parameter type");
          param.value_type = found->second->plain;
        }
        param.default_value = rebind_enums(item.default_value, ctx, scope);
      }
      if (item.fallback)
        param.default_type =
            std::make_shared<DependentType>(item.fallback->intern(ctx, scope));
    }
    if (entry.record) {
      auto restore_class =
          [&](auto &&self_rc, const ClassTemplate &body, const Loc &dloc,
              unsigned depth) -> std::shared_ptr<DependentClass> {
        if (depth > 8)
          invalid(dloc, "deeply nested class in template");
        auto pattern = std::make_shared<DependentClass>();
        pattern->loc = dloc;
        pattern->is_class = body.is_class;
        pattern->is_union = body.is_union;
        pattern->is_final = body.is_final;
        for (auto &b : body.bases) {
          if (body.is_union)
            invalid(b.location, "base class on union template");
          auto bt = b.type.intern(ctx, scope);
          if (!bt.layers.empty() || bt.cv.constant || bt.cv.vol ||
              (bt.fixed && (!bt.fixed->object() || bt.fixed->record->is_union)))
            invalid(b.location, "base class type");
          pattern->bases.push_back(
              {std::move(bt), b.location, b.access, b.is_virtual});
        }
        for (auto &ne : body.nested_enums) {
          auto bk = DependentValue::integral_kind(ne.underlying);
          if (!bk || !ctx.types[*bk]->integral())
            invalid(ne.location, "nested enum underlying type");
          DependentClass::NestedEnum out;
          out.name = ne.name;
          out.loc = ne.location;
          out.scoped = ne.scoped;
          out.fixed_base = ne.fixed_base;
          out.underlying = *bk;
          out.access = ne.access;
          for (auto &e : ne.enumerators)
            out.enumerators.push_back(
                {e.name, e.location, rebind_enums(e.value, ctx, scope)});
          pattern->nested_enums.push_back(std::move(out));
        }
        for (auto &nc : body.nested_classes) {
          if (!nc.body)
            invalid(nc.location, "missing nested class body in template");
          pattern->nested_classes.push_back(
              {nc.name, nc.location, nc.access,
               self_rc(self_rc, *nc.body, nc.record_loc, depth + 1)});
        }
        for (auto &a : body.aliases)
          pattern->aliases.push_back(
              {a.name, a.location, a.type.intern(ctx, scope), a.access});
        for (auto &s : body.statics) {
          DependentType st;
          if (!s.deduced_type) {
            st = s.type.intern(ctx, scope);
            if (!st.layers.empty())
              invalid(s.location, "static member type");
          }
          pattern->statics.push_back({s.name, s.location, std::move(st),
                                      rebind_enums(s.value, ctx, scope),
                                      s.access, s.deduced_type});
        }
        for (auto &sa : body.static_asserts) {
          if (!sa.condition)
            invalid(sa.location, "static_assert condition in template");
          pattern->static_asserts.push_back(
              {sa.location, rebind_enums(sa.condition, ctx, scope),
               sa.message});
        }
        for (auto &ue : body.using_enums) {
          auto it = ctx.names.find(scope.prefix + "::" + ue.enum_name);
          if (it == ctx.names.end() || it->second->k != K::Enum ||
              !ctx.enumerators.contains(it->second->plain))
            invalid(ue.location, "unknown enumeration in template using enum");
          pattern->using_enums.push_back(
              {it->second->plain, ue.location, ue.access});
        }
        for (auto &mu : body.member_usings) {
          if (body.is_union)
            invalid(mu.location, "using-declaration on union template");
          auto bt = mu.base.intern(ctx, scope);
          if (!bt.layers.empty() || bt.cv.constant || bt.cv.vol ||
              (bt.fixed && (!bt.fixed->object() || bt.fixed->record->is_union)))
            invalid(mu.location, "using-declaration base type");
          pattern->member_usings.push_back(
              {std::move(bt), mu.name, mu.location, mu.access});
        }
        for (auto &eq : body.defaulted_eqs) {
          if (body.is_union || (eq.by_value && !eq.is_friend) ||
              (eq.is_noexcept && eq.noexcept_expr) ||
              (!eq.ordering.empty() &&
               (!eq.is_spaceship || (eq.ordering != "strong_ordering" &&
                                     eq.ordering != "weak_ordering" &&
                                     eq.ordering != "partial_ordering"))))
            invalid(eq.location,
                    eq.is_spaceship
                        ? "invalid defaulted operator<=> in template"
                        : "invalid defaulted operator== in template");
          pattern->defaulted_eqs.push_back(
              {eq.location, eq.access, eq.is_friend, eq.by_value,
               eq.is_noexcept, eq.is_spaceship, eq.ordering,
               rebind_enums(eq.noexcept_expr, ctx, scope),
               rebind_enums(eq.constraint_expr, ctx, scope)});
        }
        for (auto &a : body.assigns) {
          if (body.is_union || (a.is_noexcept && a.noexcept_expr) ||
              a.is_defaulted == a.is_deleted)
            invalid(a.location, "invalid defaulted assignment in template");
          if (!a.deletion_message.empty() &&
              (!a.is_deleted || ctx.opt.dialect.year < 26))
            invalid(a.location, "invalid deletion message in template assign");
          pattern->assigns.push_back(
              {a.location, a.access, a.is_move, a.is_constexpr, a.is_noexcept,
               a.is_defaulted, a.is_deleted, a.deletion_message,
               rebind_enums(a.noexcept_expr, ctx, scope),
               rebind_enums(a.constraint_expr, ctx, scope)});
        }
        for (auto &d : body.dtors) {
          bool valid_kind = (d.is_defaulted && !d.is_deleted && !d.body) ||
                            (!d.is_defaulted && d.is_deleted && !d.body) ||
                            (!d.is_defaulted && !d.is_deleted && bool(d.body));
          if (body.is_union || (d.is_noexcept && d.noexcept_expr) ||
              !valid_kind ||
              (!d.deletion_message.empty() &&
               (!d.is_deleted || ctx.opt.dialect.year < 26)))
            invalid(d.location, "invalid destructor in template");
          pattern->dtors.push_back(DependentClass::SpecialDtor{
              d.location, d.access, d.is_constexpr, d.is_noexcept,
              d.is_defaulted, d.is_deleted, d.deletion_message,
              rebind_enums(d.noexcept_expr, ctx, scope),
              rebind_enums(d.constraint_expr, ctx, scope),
              rebind_enums(d.body, ctx, scope)});
        }
        for (auto &c : body.ctors) {
          if (body.is_union || (c.is_explicit && c.explicit_expr) ||
              (c.is_noexcept && c.noexcept_expr) ||
              (c.is_defaulted && c.is_deleted) ||
              (c.is_constexpr && c.is_consteval) || (c.is_copy && c.is_move) ||
              (!c.deletion_message.empty() &&
               (!c.is_deleted || ctx.opt.dialect.year < 26)) ||
              ((c.is_defaulted || c.is_deleted) &&
               (!c.params.empty() || !c.inits.empty() || c.body)))
            invalid(c.location, "invalid constructor in template");
          DependentClass::Ctor dc;
          dc.loc = c.location;
          dc.access = c.access;
          dc.is_explicit = c.is_explicit;
          dc.is_constexpr = c.is_constexpr;
          dc.is_consteval = c.is_consteval;
          dc.is_noexcept = c.is_noexcept;
          dc.is_defaulted = c.is_defaulted;
          dc.is_deleted = c.is_deleted;
          dc.deletion_message = c.deletion_message;
          dc.is_copy = c.is_copy;
          dc.is_move = c.is_move;
          dc.explicit_expr = rebind_enums(c.explicit_expr, ctx, scope);
          dc.noexcept_expr = rebind_enums(c.noexcept_expr, ctx, scope);
          dc.constraint_expr = rebind_enums(c.constraint_expr, ctx, scope);
          bool saw_default = false;
          for (auto &p : c.params) {
            if (p.default_value)
              saw_default = true;
            else if (saw_default)
              invalid(p.location, "missing default argument in template ctor");
            dc.params.push_back({p.name, p.location, p.type.intern(ctx, scope),
                                 rebind_enums(p.default_value, ctx, scope)});
          }
          for (auto &ci : c.inits) {
            if (ci.base_index && *ci.base_index >= body.bases.size())
              invalid(ci.location,
                      "invalid base initializer index in template");
            DependentClass::CtorInit dci;
            dci.target = ci.target;
            dci.base_index = ci.base_index;
            dci.loc = ci.location;
            dci.value_init = ci.value_init;
            dci.delegating = ci.delegating;
            for (auto &a : ci.args)
              dci.args.push_back(rebind_enums(a, ctx, scope));
            dc.inits.push_back(std::move(dci));
          }
          if (c.body)
            dc.body = rebind_enums(c.body, ctx, scope);
          pattern->ctors.push_back(std::move(dc));
        }
        for (auto &m : body.methods) {
          if (body.is_union || (!m.is_deleted && !m.return_expr) ||
              (m.is_deleted && m.return_expr) ||
              (!m.deletion_message.empty() &&
               (!m.is_deleted || ctx.opt.dialect.year < 26)) ||
              (m.is_static && m.is_const) ||
              (m.is_constexpr && m.is_consteval) ||
              (m.is_explicit && m.explicit_expr) ||
              (m.is_noexcept && m.noexcept_expr) ||
              (m.is_conversion && (m.is_static || !m.params.empty())) ||
              (!m.is_conversion &&
               (m.is_explicit || m.explicit_expr ||
                (m.is_static && m.name.starts_with("operator") &&
                 !(ctx.opt.dialect.year >= 23 &&
                   (m.name == "operator()" || m.name == "operator[]"))))) ||
              (m.ref_qualifier != K::Void &&
               (m.is_static ||
                (m.ref_qualifier != K::Ref && m.ref_qualifier != K::RRef))))
            invalid(m.location, "invalid member function in template");
          DependentClass::Method dm{
              m.name,
              m.location,
              m.deduced_result == DeducedReturn::None
                  ? m.result.intern(ctx, scope)
                  : DependentType{},
              {},
              rebind_enums(m.return_expr, ctx, scope),
              m.access,
              m.is_static,
              m.is_const,
              m.is_constexpr,
              m.is_consteval,
              m.is_noexcept,
              m.is_conversion,
              m.is_explicit,
              m.is_deleted,
              m.deletion_message,
              m.ref_qualifier,
              m.deduced_result,
              rebind_enums(m.explicit_expr, ctx, scope),
              rebind_enums(m.noexcept_expr, ctx, scope),
              rebind_enums(m.constraint_expr, ctx, scope)};
          bool saw_default = false;
          for (size_t pi = 0; pi < m.params.size(); ++pi) {
            auto &p = m.params[pi];
            if (p.is_object_param &&
                (ctx.opt.dialect.year < 23 || pi != 0 || m.is_static ||
                 m.is_const || m.ref_qualifier != K::Void || m.is_conversion ||
                 bool(p.default_value)))
              invalid(p.location,
                      "invalid explicit object parameter in template method");
            if (p.default_value)
              saw_default = true;
            else if (saw_default)
              invalid(p.location,
                      "missing default argument in template method");
            dm.params.push_back({p.name, p.location, p.type.intern(ctx, scope),
                                 rebind_enums(p.default_value, ctx, scope),
                                 p.is_object_param});
          }
          pattern->methods.push_back(std::move(dm));
        }
        auto restore_tparams = [&](const vector<TemplateParameter> &src,
                                   const Loc &dloc) {
          vector<TemplateParam> out;
          for (size_t pi = 0; pi < src.size(); ++pi) {
            auto &item = src[pi];
            if (item.is_pack &&
                (pi + 1 != src.size() || item.fallback || item.default_value))
              invalid(dloc, "invalid template parameter pack");
            auto &param = out.emplace_back();
            param.name = item.name;
            param.type = item.is_type() || item.is_template;
            param.pack = item.is_pack;
            if (item.is_template) {
              if (item.is_pack || item.template_params.empty() ||
                  item.fallback || item.default_value)
                invalid(dloc, "invalid template template parameter");
              vector<TemplateParam> tps;
              for (const auto &sub : item.template_params) {
                TemplateParam tp;
                tp.name = sub.name;
                tp.type = sub.is_type();
                if (!tp.type) {
                  if (sub.value_type == "auto") {
                    tp.value_type = nullptr;
                    tp.declared = {Token{Kind::Id, "auto", dloc}};
                  } else {
                    auto found = ctx.types.builtins.find(sub.value_type);
                    if (found == ctx.types.builtins.end() ||
                        (!found->second->integral() && !found->second->real() &&
                         found->second->k != K::Null))
                      invalid(dloc, "template template value parameter");
                    tp.value_type = found->second->plain;
                  }
                }
                tps.push_back(std::move(tp));
              }
              param.template_params = std::move(tps);
            } else if (!item.is_type()) {
              if (item.value_type_desc) {
                auto t = item.value_type_desc->intern(ctx, scope, dloc);
                param.value_type = t;
              } else if (item.enum_value_type) {
                auto found =
                    ctx.names.find(scope.prefix + "::" + item.value_type);
                if (found == ctx.names.end() || found->second->k != K::Enum)
                  invalid(dloc, "template enumeration parameter type");
                param.value_type = found->second->plain;
              } else if (item.value_type == "auto") {
                param.value_type = nullptr;
                param.declared = {Token{Kind::Id, "auto", dloc}};
              } else {
                auto found = ctx.types.builtins.find(item.value_type);
                if (found == ctx.types.builtins.end() ||
                    (!found->second->integral() && !found->second->real() &&
                     found->second->k != K::Null))
                  invalid(dloc, "template value parameter type");
                param.value_type = found->second->plain;
              }
            }
            param.default_value = rebind_enums(item.default_value, ctx, scope);
            if (item.fallback)
              param.default_type = std::make_shared<DependentType>(
                  item.fallback->intern(ctx, scope));
          }
          return out;
        };
        for (auto &mt : body.member_templates) {
          if (body.is_union || !mt.return_expr || mt.template_params.empty() ||
              (mt.is_static && mt.is_const) ||
              (mt.is_constexpr && mt.is_consteval) ||
              (mt.is_noexcept && mt.noexcept_expr) ||
              (mt.ref_qualifier != K::Void &&
               (mt.is_static ||
                (mt.ref_qualifier != K::Ref && mt.ref_qualifier != K::RRef))))
            invalid(mt.location, "invalid member function template");
          DependentClass::MemberTemplate dmt;
          dmt.name = mt.name;
          dmt.loc = mt.location;
          dmt.template_params =
              restore_tparams(mt.template_params, mt.location);
          dmt.deduced_result = mt.deduced_result;
          if (mt.deduced_result == DeducedReturn::None)
            dmt.result = mt.result.intern(ctx, scope);
          bool saw_default = false;
          for (auto &p : mt.params) {
            if (p.default_value)
              saw_default = true;
            else if (saw_default)
              invalid(p.location,
                      "missing default argument in member function template");
            dmt.params.push_back({p.name, p.location, p.type.intern(ctx, scope),
                                  rebind_enums(p.default_value, ctx, scope),
                                  false, p.is_pack});
          }
          dmt.return_expr = rebind_enums(mt.return_expr, ctx, scope);
          dmt.constraint_expr = rebind_enums(mt.constraint_expr, ctx, scope);
          dmt.access = mt.access;
          dmt.is_static = mt.is_static;
          dmt.is_const = mt.is_const;
          dmt.is_constexpr = mt.is_constexpr;
          dmt.is_consteval = mt.is_consteval;
          dmt.is_noexcept = mt.is_noexcept;
          dmt.ref_qualifier = mt.ref_qualifier;
          dmt.noexcept_expr = rebind_enums(mt.noexcept_expr, ctx, scope);
          pattern->member_templates.push_back(std::move(dmt));
        }
        for (auto &field : body.fields)
          pattern->fields.push_back(
              {field.name, field.location, field.mutable_field,
               field.type.intern(ctx, scope), field.value_init,
               field.brace_init, field.init_location,
               rebind_enums(field.default_value, ctx, scope), field.access,
               field.no_unique_address,
               rebind_enums(field.bit_width, ctx, scope),
               rebind_enums(field.alignment_expr, ctx, scope)});
        return pattern;
      };
      def.class_pattern =
          restore_class(restore_class, *entry.record, entry.declaration, 0);
    } else if (entry.variable) {
      DependentType vt;
      if (!entry.variable->deduced_type) {
        vt = entry.variable->type.intern(ctx, scope);
        if (std::ranges::any_of(vt.layers, [](const auto &l) {
              return l.kind == K::Ref || l.kind == K::RRef;
            }))
          invalid(entry.declaration, "variable template type");
      }
      def.var_pattern = std::make_shared<DependentVariable>(DependentVariable{
          entry.declaration, std::move(vt),
          rebind_enums(entry.variable->value, ctx, scope),
          entry.variable->is_inline, entry.variable->deduced_type});
    } else if (entry.is_concept) {
      if (!def.constraint_expr)
        invalid(entry.location, "concept constraint");
    } else if (entry.function) {
      auto &ft = *entry.function;
      if ((!ft.is_deleted && !ft.return_expr) ||
          (ft.is_deleted && ft.return_expr) ||
          (!ft.is_deleted &&
           !(ft.is_constexpr || ft.is_consteval || ft.is_inline)) ||
          (ft.is_constexpr && ft.is_consteval) ||
          (ft.is_noexcept && ft.noexcept_expr) ||
          (!ft.deletion_message.empty() &&
           (!ft.is_deleted || ctx.opt.dialect.year < 26)))
        invalid(entry.location, "invalid function template");
      auto fp = std::make_shared<DependentFunction>();
      fp->loc = entry.declaration;
      fp->deduced_result = ft.deduced_result;
      if (ft.deduced_result == DeducedReturn::None)
        fp->result = ft.result.intern(ctx, scope);
      bool saw_default = false;
      for (auto &p : ft.params) {
        if (p.default_value)
          saw_default = true;
        else if (saw_default)
          invalid(p.location, "missing default argument in function template");
        fp->params.push_back({p.name, p.location, p.type.intern(ctx, scope),
                              rebind_enums(p.default_value, ctx, scope), false,
                              p.is_pack});
      }
      fp->return_expr = rebind_enums(ft.return_expr, ctx, scope);
      fp->trailing_constraint =
          rebind_enums(ft.trailing_constraint, ctx, scope);
      fp->is_constexpr = ft.is_constexpr;
      fp->is_consteval = ft.is_consteval;
      fp->is_inline = ft.is_inline;
      fp->is_noexcept = ft.is_noexcept;
      fp->is_deleted = ft.is_deleted;
      fp->deletion_message = ft.deletion_message;
      fp->noexcept_expr = rebind_enums(ft.noexcept_expr, ctx, scope);
      def.body = fp->canonical_signature(def);
      def.func_pattern = std::move(fp);
    } else {
      def.alias_location = entry.declaration;
      def.alias_type =
          std::make_shared<DependentType>(entry.target->intern(ctx, scope));
    }
    if (entry.is_partial) {
      auto pp = std::make_shared<DependentPartial>();
      for (size_t i = 0; i < entry.partial_arguments.size(); ++i) {
        auto &arg = entry.partial_arguments[i];
        auto &p = partial_primary->params[i];
        if (p.pack || p.template_params || p.type == bool(arg.value))
          invalid(entry.location, "partial specialization argument kind");
        if (arg.value) {
          auto val = rebind_enums(arg.value, ctx, scope);
          def.pattern.push_back(val->canonical_tokens(def));
          pp->arguments.emplace_back(std::move(val));
        } else {
          auto dt = arg.intern(ctx, scope);
          def.pattern.push_back(dt.canonical_tokens(def));
          pp->arguments.emplace_back(std::move(dt));
        }
      }
      def.partial_pattern = std::move(pp);
    }
    ctx.generic[id].push_back(&def);
    if (entry.exported && !entry.is_partial)
      scope.publish_template(ctx, id, def);
  }
}
} // namespace cf::front
