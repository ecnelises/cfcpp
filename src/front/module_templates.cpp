#include "front/constraints.hpp"
#include "front/match.hpp"
#include "front/modules.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
Template *find_template(const Context &ctx, const ModuleScope &scope,
                        const string &name, TemplateKind kind) {
  // Imported template bindings retain their original owner. Look up a
  // reference relative to this provider, including its own import edges.
  auto it = ctx.generic.find(scope.prefix + "::" + name);
  if (it == ctx.generic.end())
    return nullptr;
  Template *found = nullptr;
  for (auto *def : it->second) {
    if (def->params.empty() || def->partial || def->owner ||
        def->kind() != kind || ModuleVisibility::relative(def->name) != name)
      continue;
    if ((kind == TemplateKind::Type && !def->alias_type &&
         !def->class_pattern) ||
        (kind == TemplateKind::Concept && !def->constraint_expr) ||
        (kind == TemplateKind::Variable && !def->var_pattern))
      continue;
    if (found)
      return nullptr;
    found = def;
  }
  return found;
}
} // namespace

const Template *ModuleDeclarations::find_type_template(const Context &ctx,
                                                       const ModuleScope &scope,
                                                       const string &name) {
  if (auto current = scope.defining_class;
      current && current->name == scope.prefix + "::" + name)
    return current;
  return find_template(ctx, scope, name, TemplateKind::Type);
}
namespace {
[[noreturn]] void invalid(const Loc &loc, string feature) {
  fail(loc, "invalid " + std::move(feature) + " in module type template",
       "E.module.image");
}

ValuePattern rebind_expression(const ValuePattern &pattern, Context &ctx,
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
    a = rebind_expression(a, ctx, scope);
  auto rebind_type = [&](DependentValue::TypePattern &pattern) {
    if (!pattern)
      return;
    auto use = std::make_shared<DependentValue::TypeUse>(*pattern);
    use->bound = use->image.intern(ctx, scope);
    pattern = std::move(use);
  };
  rebind_type(node->type_query);
  auto rebind_arguments = [&](auto &args) {
    for (auto &a : args) {
      a.expression = rebind_expression(a.expression, ctx, scope);
      rebind_type(a.pattern);
    }
  };
  if (node->callee_template_args)
    rebind_arguments(*node->callee_template_args);
  // The provider declaration supplies the head needed to check omitted
  // arguments, argument kinds and the position of each expansion.
  auto rebind_value_template = [&](const auto &ref, auto &args, size_t implicit,
                                   const Loc &loc) {
    if (!ref.parameter) {
      auto target = find_template(ctx, scope, ref.name, ref.kind);
      if (!target ||
          !TemplateMatch::resolved_arguments(*target, implicit + args.size()))
        invalid(loc, "template-id arguments");
      auto &head = target->params;
      if (implicit && !type_concept_head(head))
        invalid(loc, "return type concept");
      for (size_t i = 0; i < args.size(); ++i) {
        auto &slot = head[std::min(implicit + i, head.size() - 1)];
        if (!args[i].expansion.empty() && !slot.pack)
          invalid(loc, "template-id argument expansion");
        if (!ModuleDeclarations::matches_template_argument(
                args[i], slot.type,
                slot.template_params ? std::optional{slot.template_kind}
                                     : std::nullopt))
          invalid(loc, "template-id argument kind");
      }
    }
    rebind_arguments(args);
  };
  if (node->op == "template-id")
    rebind_value_template(node->value_template, node->value_arguments, 0,
                          node->loc);
  for (auto &param : node->req_params)
    rebind_type(param.type_pattern);
  for (auto &req : node->requirements) {
    req.expr = rebind_expression(req.expr, ctx, scope);
    rebind_type(req.type_pattern);
    if (!req.return_concept.empty())
      rebind_value_template(req.return_concept, req.return_concept_args, 1,
                            req.loc);
  }
  for (auto &el : node->elements)
    el.value = rebind_expression(el.value, ctx, scope);
  node->left = rebind_expression(node->left, ctx, scope);
  node->right = rebind_expression(node->right, ctx, scope);
  node->third = rebind_expression(node->third, ctx, scope);
  return node;
}
} // namespace

DependentValue::TypePattern
DependentValue::bind_type(Context &ctx, string_view prefix, DependentType type,
                          bool template_name, const Template *class_head) {
  ModuleScope scope;
  scope.prefix = prefix;
  scope.defining_class = class_head;
  auto use = std::make_shared<TypeUse>();
  if (template_name)
    use->image.template_argument =
        ModuleDeclarations::TemplateReference::capture(ctx, scope, type,
                                                       TemplateKind::Type);
  else
    use->image = ModuleDeclarations::Pattern::capture(ctx, scope, type);
  use->bound = std::move(type);
  return use;
}

const DependentType &DependentValue::pattern_type(const TypePattern &pattern) {
  if (!pattern->bound)
    invalid(pattern->image.location, "unbound type in an expression");
  return *pattern->bound;
}

ModuleDeclarations::TemplateReference
ModuleDeclarations::TemplateReference::capture(const Context &ctx,
                                               const ModuleScope &scope,
                                               const DependentType &ref,
                                               TemplateKind kind) {
  TemplateReference saved{ref.loc, kind};
  saved.parameter = ref.parameter;
  if (!ref.parameter) {
    auto target = ref.fixed ? ref.fixed->deduction : nullptr;
    if (!target)
      unsupported(ref.loc, "a dependent template name");
    saved.name = ModuleVisibility::relative(target->name);
    if (find_template(ctx, scope, saved.name, kind) != target)
      unsupported(ref.loc, "an unbound template name");
  }
  return saved;
}

DependentType
ModuleDeclarations::TemplateReference::intern(Context &ctx,
                                              const ModuleScope &scope) const {
  DependentType ref;
  ref.loc = location;
  ref.parameter = parameter;
  if (!parameter) {
    auto target = find_template(ctx, scope, name, kind);
    if (!target)
      invalid(location, "unresolved template name");
    ref.fixed = target->placeholder(ctx.types);
  }
  return ref;
}

ModuleDeclarations::Pattern ModuleDeclarations::Pattern::capture(
    const Context &ctx, const ModuleScope &scope, const DependentType &type,
    unsigned depth) {
  if (depth >= 96 || type.layers.size() > max_layers)
    unsupported(type.loc, "a deeply nested template pattern");
  Pattern p{type.loc,        type.cv,
            type.layers,     type.parameter,
            type.pack_index, type.decltype_expr,
            type.ttp_param,  type.ttp_expansions};
  p.placeholder = type.placeholder;
  p.self_type = type.self_type;
  p.member_path = type.member_path;
  if (type.self_type || type.decltype_expr)
    return p;
  if (type.ttp_param) {
    for (auto &arg : type.ttp_args) {
      if (auto item = std::get_if<DependentType>(&arg)) {
        if (item->fixed && item->fixed->deduction)
          p.arguments.emplace_back().template_argument =
              TemplateReference::capture(ctx, scope, *item,
                                         item->fixed->deduction->kind());
        else
          p.arguments.push_back(capture(ctx, scope, *item, depth + 1));
      } else
        p.arguments.emplace_back().value = std::get<ValuePattern>(arg);
    }
    return p;
  }
  if (type.fixed)
    p.fixed = Type::capture(ctx, scope, type.fixed, type.loc);
  else if (type.nested) {
    auto &use = *type.nested;
    p.argument_expansions = use.expansions;
    p.application = ModuleVisibility::relative(use.pattern->name);
    p.class_application = use.pattern->record;
    if (find_type_template(ctx, scope, p.application) != use.pattern)
      unsupported(type.loc, "an unbound template-id");
    for (auto &arg : use.arguments) {
      auto index = std::min(p.arguments.size(), use.pattern->params.size() - 1);
      auto &slot = use.pattern->params[index];
      if (slot.template_params)
        p.arguments.emplace_back().template_argument =
            TemplateReference::capture(ctx, scope, std::get<DependentType>(arg),
                                       slot.template_kind);
      else if (auto item = std::get_if<DependentType>(&arg))
        p.arguments.push_back(capture(ctx, scope, *item, depth + 1));
      else
        p.arguments.emplace_back().value = std::get<ValuePattern>(arg);
    }
  }
  return p;
}

vector<ModuleDeclarations::TemplateParameter>
ModuleDeclarations::TemplateParameter::capture_all(
    const Context &ctx, const ModuleScope &scope,
    std::span<const TemplateParam> params, const Loc &loc, bool function) {
  if (!supported_template_parameters(params, function))
    unsupported(loc, "a type template parameter or default");
  vector<TemplateParameter> out;
  out.reserve(params.size());
  for (const auto &param : params) {
    if (param.has_default() && !param.default_type && !param.default_value)
      unsupported(loc, "a type template parameter or default");
    TemplateParameter item;
    item.name = param.name;
    item.is_pack = param.pack;
    item.outer_default = bool(param.default_context);
    item.outer_constraint = bool(param.template_constraint_context);
    item.head_constraint = param.template_constraint_expr;
    if (param.template_params) {
      item.template_kind = param.template_kind;
      item.template_params =
          capture_all(ctx, scope, *param.template_params, loc, false);
    } else if (!param.type) {
      if (param.value_pattern) {
        item.value_pattern = Pattern::capture(ctx, scope, *param.value_pattern);
        item.outer_type = bool(param.value_context);
      } else if (!param.value_type || param.value_type->plain->k == K::Auto) {
        if (param.declared.size() != 1 || !param.declared[0].is("auto") ||
            !param.template_constraint.empty())
          unsupported(loc, "a constrained or complex auto parameter");
        item.value_type = "auto";
      } else {
        auto vplain = param.value_type->plain;
        if (vplain->k == K::Ptr || vplain->k == K::Ref) {
          if (param.default_value &&
              (vplain->k != K::Ptr || param.default_value->left ||
               param.default_value->parameter ||
               param.default_value->literal_kind != K::Null))
            unsupported(loc, "a pointer or reference parameter default");
          item.value_type_desc = Type::capture(ctx, scope, vplain, loc);
        } else if (vplain->object()) {
          if (param.default_value)
            unsupported(loc, "a structural class parameter default");
          item.value_type_desc = Type::capture(ctx, scope, vplain, loc);
        } else if (vplain->k == K::Enum) {
          auto rel = ModuleVisibility::relative(vplain->name);
          auto it = ctx.names.find(scope.prefix + "::" + string(rel));
          if (it == ctx.names.end() || it->second != vplain)
            unsupported(loc, "an unbound enumeration parameter type");
          item.value_type = string(rel);
          item.enum_value_type = true;
        } else {
          auto sname = DependentValue::scalar_name(vplain->k);
          if (sname.empty())
            unsupported(loc, "a type template parameter or default");
          item.value_type = string(sname);
        }
      }
    }
    item.default_value = param.default_value;
    if (param.template_params && param.default_type)
      item.default_template = TemplateReference::capture(
          ctx, scope, *param.default_type, param.template_kind);
    else if (param.default_type)
      item.fallback = Pattern::capture(ctx, scope, *param.default_type);
    out.push_back(std::move(item));
  }
  return out;
}

void ModuleDeclarations::capture_templates(const Context &ctx,
                                           const ModuleScope &scope) {
  auto capture_parameters = [&](std::span<const DependentParameter> params) {
    vector<ClassTemplate::TemplateMethodParam> result;
    result.reserve(params.size());
    for (auto &p : params)
      result.push_back({p.name, p.loc, Pattern::capture(ctx, scope, p.type),
                        p.default_value, p.is_object_param, p.expansion});
    return result;
  };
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
        unsupported(def->loc, "this template head, scope or definition");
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
        unsupported(def->loc, "this combination of primary templates");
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
    entry.order = def->first_declaration;
    entry.definition_order =
        !def->body.empty() && def->body.front().lookup_epoch
            ? def->body.front().lookup_epoch
            : entry.order;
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
      entry.variable = VariableTemplate{Pattern::capture(ctx, scope, vp.type),
                                        vp.value, vp.is_inline};
    } else if (def->is_concept) {
      entry.declaration = def->loc;
      entry.is_concept = true;
    } else if (def->func_pattern) {
      auto &fp = *def->func_pattern;
      entry.declaration = fp.loc;
      entry.forward = def->forward;
      FunctionTemplate ft;
      ft.deduced_result = fp.deduced_result;
      if (fp.deduced_result == DeducedType::None)
        ft.result = Pattern::capture(ctx, scope, fp.result);
      ft.params = capture_parameters(fp.params);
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
        ClassTemplate body{pattern.is_class, pattern.is_union, pattern.is_final,
                           pattern.packing, pattern.end_packing};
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
          body.aliases.push_back({a.name, a.loc,
                                  Pattern::capture(ctx, scope, a.type),
                                  a.access, a.statics_before});
        }
        for (auto &s : pattern.statics) {
          if (!seen.insert(s.name).second)
            unsupported(s.loc, "duplicate template static member");
          body.statics.push_back({s.name, s.loc,
                                  Pattern::capture(ctx, scope, s.type), s.value,
                                  s.access, s.shared_auto});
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
                                        mu.name, mu.loc, mu.access, mu.kind});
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
          entry_c.params = capture_parameters(c.params);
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
              m.deduced_result == DeducedType::None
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
          entry_m.params = capture_parameters(m.params);
          body.methods.push_back(std::move(entry_m));
        }
        for (auto &mt : pattern.member_templates) {
          ClassTemplate::TemplateMemberTemplate entry_mt;
          entry_mt.name = mt.name;
          entry_mt.location = mt.loc;
          entry_mt.template_params = TemplateParameter::capture_all(
              ctx, scope, mt.template_params, mt.loc, true);
          entry_mt.deduced_result = mt.deduced_result;
          if (mt.deduced_result == DeducedType::None)
            entry_mt.result = Pattern::capture(ctx, scope, mt.result);
          entry_mt.params = capture_parameters(mt.params);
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
          body.fields.push_back(
              {field.name, field.loc, field.mutable_field,
               Pattern::capture(ctx, scope, field.type), field.init_loc,
               field.default_value, field.access, field.no_unique_address,
               field.bit_width, field.alignment_expr, field.packing});
        }
        return body;
      };
      entry.forward = def->forward;
      entry.record = capture_class(capture_class, pattern, 0);
    }
    entry.parameters = TemplateParameter::capture_all(
        ctx, scope, def->params, def->loc, entry.function.has_value());
    templates.push_back(std::move(entry));
  }
}

DependentType
ModuleDeclarations::Pattern::intern(Context &ctx,
                                    const ModuleScope &scope) const {
  if (template_argument)
    return template_argument->intern(ctx, scope);
  if (!ctx.opt.target.windows_x64() &&
      (cv.unaligned || std::ranges::any_of(layers, [](const auto &l) {
         return l.cv.unaligned;
       })))
    invalid(location, "unaligned type pattern");
  DependentType result;
  result.loc = location;
  result.cv = cv;
  result.layers = layers;
  for (auto &layer : result.layers)
    layer.bound = rebind_expression(layer.bound, ctx, scope);
  result.parameter = parameter;
  result.pack_index = rebind_expression(pack_index, ctx, scope);
  result.decltype_expr = rebind_expression(decltype_expr, ctx, scope);
  result.ttp_param = ttp_param;
  if (ttp_param)
    result.ttp_expansions = argument_expansions;
  result.placeholder = placeholder;
  result.self_type = self_type;
  result.member_path = member_path;
  if (self_type || result.decltype_expr)
    return result;
  if (ttp_param) {
    for (auto &arg : arguments) {
      if (arg.value)
        result.ttp_args.emplace_back(rebind_expression(arg.value, ctx, scope));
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
          t.params.empty() ||
          (arity > t.params.size() && !t.params.back().pack))
        return false;
      for (auto &p : t.params) {
        if (p.pack && &p != &t.params.back())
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
        if (!t.params[i].pack && !t.params[i].default_type &&
            !t.params[i].default_value)
          return false;
      return true;
    };
    if (!def || def->record != class_application ||
        !resolved_in_restore(*def, arguments.size()))
      invalid(location, "template-id");
    DependentApplication call{def, location};
    call.expansions = argument_expansions;
    for (auto &arg : arguments) {
      auto i = call.arguments.size();
      auto &param = def->params[std::min(i, def->params.size() - 1)];
      if (i < argument_expansions.size() && !argument_expansions[i].empty() &&
          (!param.pack || param.template_params))
        invalid(location, "template argument expansion");
      if (param.type == bool(arg.value) ||
          bool(param.template_params) != bool(arg.template_argument) ||
          (arg.template_argument &&
           param.template_kind != arg.template_argument->kind))
        invalid(location, "template argument kind");
      if (arg.value)
        call.arguments.emplace_back(rebind_expression(arg.value, ctx, scope));
      else
        call.arguments.emplace_back(arg.intern(ctx, scope));
    }
    result.nested = std::make_shared<DependentApplication>(std::move(call));
  }
  return result;
}

vector<TemplateParam> ModuleDeclarations::TemplateParameter::intern_all(
    Context &ctx, const ModuleScope &scope,
    std::span<const TemplateParameter> params, const Loc &loc, bool function,
    std::span<const TemplateParam> outer) {
  vector<TemplateParam> out;
  out.reserve(params.size());
  for (size_t pi = 0; pi < params.size(); ++pi) {
    auto &item = params[pi];
    if (item.is_pack &&
        ((!function && pi + 1 != params.size()) || item.has_default()))
      invalid(loc, "invalid template parameter pack");
    auto &param = out.emplace_back();
    param.name = item.name;
    param.type = item.is_type() || item.template_kind;
    param.pack = item.is_pack;
    if (item.template_kind) {
      param.template_kind = *item.template_kind;
      if ((item.is_pack && param.template_kind != TemplateKind::Concept) ||
          item.template_params.empty() || item.fallback || item.default_value)
        invalid(loc, "invalid template template parameter");
      vector<TemplateParam> enclosing(outer.begin(), outer.end());
      enclosing.insert(enclosing.end(), out.begin(), out.end() - 1);
      param.template_params =
          intern_all(ctx, scope, item.template_params, loc, false, enclosing);
      param.template_scope = scope.prefix;
      param.template_constraint_expr =
          rebind_expression(item.head_constraint, ctx, scope);
      if (item.outer_constraint ||
          std::ranges::any_of(item.template_params,
                              &TemplateParameter::outer_default)) {
        auto combined = std::make_shared<Template>();
        combined->scope = scope.prefix;
        combined->params = std::move(enclosing);
        combined->params.insert(combined->params.end(),
                                param.template_params->begin(),
                                param.template_params->end());
        if (item.outer_constraint)
          param.template_constraint_context = combined;
        for (size_t i = 0; i < item.template_params.size(); ++i)
          if (item.template_params[i].outer_default)
            (*param.template_params)[i].default_context = combined;
      }
    } else if (!item.is_type()) {
      if (item.value_pattern) {
        auto head = std::make_shared<Template>();
        head->scope = scope.prefix;
        if (item.outer_type)
          head->params.assign(outer.begin(), outer.end());
        else
          head->params.assign(out.begin(), out.end() - 1);
        auto pattern = item.value_pattern->intern(ctx, scope);
        if (!pattern.parameter || *pattern.parameter >= head->params.size())
          invalid(loc, "dependent constant parameter type");
        // Projection is for matching and declaration identity. Binding
        // substitutes the stored type without reparsing the projection.
        param.declared = pattern.canonical_tokens(*head);
        param.value_pattern =
            std::make_shared<DependentType>(std::move(pattern));
        if (item.outer_type)
          param.value_context = std::move(head);
      } else if (item.value_type_desc) {
        auto t = item.value_type_desc->intern(ctx, scope, loc);
        bool is_ptr_ref = t->plain == t && (t->k == K::Ptr || t->k == K::Ref) &&
                          t->elem && !t->elem->ptr() && !t->elem->ref() &&
                          !t->elem->array() &&
                          (t->elem->k != K::Fn || t->k == K::Ptr) &&
                          (t->k != K::Ref || t->elem->k != K::Void);
        bool is_struct = t->plain == t && t->object() && !t->unit_local &&
                         (!t->record->complete || structural(t));
        if (!is_ptr_ref && !is_struct)
          invalid(loc, "pointer, reference, or structural parameter type");
        if (is_struct && item.default_value)
          invalid(loc, "structural class parameter default");
        if (is_ptr_ref && item.default_value &&
            (t->k != K::Ptr || item.default_value->left ||
             item.default_value->parameter ||
             item.default_value->literal_kind != K::Null))
          invalid(loc, "pointer or reference parameter default");
        param.value_type = t;
      } else if (item.enum_value_type) {
        auto found = ctx.names.find(scope.prefix + "::" + item.value_type);
        if (found == ctx.names.end() || found->second->k != K::Enum)
          invalid(loc, "enumeration parameter type");
        param.value_type = found->second->plain;
      } else if (item.value_type == "auto") {
        param.value_type = nullptr;
        param.declared = {Token{Kind::Id, "auto", loc}};
      } else {
        auto found = ctx.types.builtins.find(item.value_type);
        if (found == ctx.types.builtins.end() ||
            (!found->second->integral() && !found->second->real() &&
             found->second->k != K::Null))
          invalid(loc, "scalar parameter type");
        param.value_type = found->second->plain;
      }
      param.default_value = rebind_expression(item.default_value, ctx, scope);
    }
    if (item.default_template)
      param.default_type = std::make_shared<DependentType>(
          item.default_template->intern(ctx, scope));
    else if (item.fallback)
      param.default_type =
          std::make_shared<DependentType>(item.fallback->intern(ctx, scope));
  }
  return out;
}

void ModuleDeclarations::restore_templates(Context &ctx, ModuleScope &scope,
                                           unsigned base) const {
  // Parameter order and the permitted forms were checked when reading
  // the declaration. Rebind each type and default in its provider scope.
  auto restore_parameters =
      [&](std::span<const ClassTemplate::TemplateMethodParam> params) {
        vector<DependentParameter> result;
        result.reserve(params.size());
        for (auto &p : params)
          result.push_back({p.name, p.location, p.type.intern(ctx, scope),
                            rebind_expression(p.default_value, ctx, scope),
                            p.is_object_param, p.expansion});
        return result;
      };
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
      if (entry.record && entry.record->is_union !=
                              (class_template_key(*partial_primary) == "union"))
        invalid(entry.location, "partial specialization class key");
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
    def.first_declaration =
        entry.order ? base + entry.order : ++ctx.declarations.epoch;
    def.is_concept = entry.is_concept;
    def.partial = entry.is_partial;
    def.record = entry.record.has_value();
    def.forward = entry.forward;
    def.variable = entry.variable.has_value() || entry.is_concept;
    def.alias = !def.record && !def.variable && !fn_template;
    def.constraint_expr = rebind_expression(entry.constraint, ctx, scope);
    def.params = TemplateParameter::intern_all(ctx, scope, entry.parameters,
                                               entry.location, fn_template);
    // The predicate of a concept is its definition, not a constraint on
    // the concept itself. For other declarations restore the same grouped
    // head used by signature comparison and partial ordering in source.
    if (!def.is_concept && def.constraint_expr) {
      Parser::add_constraint(def, def.constraint_expr->canonical_tokens(def));
      def.semantic_constraint = true;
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
        pattern->packing = body.packing;
        pattern->end_packing = body.end_packing;
        for (auto &b : body.bases) {
          if (body.is_union)
            invalid(b.location, "base class on union template");
          auto bt = b.type.intern(ctx, scope);
          if (!bt.layers.empty() || bt.cv != DependentType::Cv{} ||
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
                {e.name, e.location, rebind_expression(e.value, ctx, scope)});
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
          pattern->aliases.push_back({a.name, a.location,
                                      a.type.intern(ctx, scope), a.access,
                                      a.statics_before});
        for (auto &s : body.statics) {
          pattern->statics.push_back({s.name, s.location,
                                      s.type.intern(ctx, scope),
                                      rebind_expression(s.value, ctx, scope),
                                      s.access, s.shared_auto});
        }
        for (auto &sa : body.static_asserts) {
          if (!sa.condition)
            invalid(sa.location, "static_assert condition in template");
          pattern->static_asserts.push_back(
              {sa.location, rebind_expression(sa.condition, ctx, scope),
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
          if (!bt.layers.empty() || bt.cv != DependentType::Cv{} ||
              (bt.fixed && !bt.fixed->object() &&
               (bt.fixed->k != K::Enum || mu.kind != MemberUsingKind::Name)))
            invalid(mu.location, "using-declaration base type");
          pattern->member_usings.push_back(
              {std::move(bt), mu.name, mu.location, mu.access, mu.kind});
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
               rebind_expression(eq.noexcept_expr, ctx, scope),
               rebind_expression(eq.constraint_expr, ctx, scope)});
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
               rebind_expression(a.noexcept_expr, ctx, scope),
               rebind_expression(a.constraint_expr, ctx, scope)});
        }
        for (auto &d : body.dtors) {
          bool valid_kind = (d.is_defaulted && !d.is_deleted && !d.body) ||
                            (!d.is_defaulted && d.is_deleted && !d.body) ||
                            (!d.is_defaulted && !d.is_deleted && bool(d.body));
          if ((d.is_noexcept && d.noexcept_expr) || !valid_kind ||
              (!d.deletion_message.empty() &&
               (!d.is_deleted || ctx.opt.dialect.year < 26)))
            invalid(d.location, "invalid destructor in template");
          pattern->dtors.push_back(DependentClass::SpecialDtor{
              d.location, d.access, d.is_constexpr, d.is_noexcept,
              d.is_defaulted, d.is_deleted, d.deletion_message,
              rebind_expression(d.noexcept_expr, ctx, scope),
              rebind_expression(d.constraint_expr, ctx, scope),
              rebind_expression(d.body, ctx, scope)});
        }
        for (auto &c : body.ctors) {
          if ((body.is_union && c.inits.size() > 1) ||
              (c.is_explicit && c.explicit_expr) ||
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
          dc.explicit_expr = rebind_expression(c.explicit_expr, ctx, scope);
          dc.noexcept_expr = rebind_expression(c.noexcept_expr, ctx, scope);
          dc.constraint_expr = rebind_expression(c.constraint_expr, ctx, scope);
          dc.params = restore_parameters(c.params);
          for (auto &ci : c.inits) {
            if (ci.base_index && *ci.base_index >= body.bases.size())
              invalid(ci.location,
                      "invalid base initializer index in template");
            DependentCtorInit dci;
            dci.target = ci.target;
            dci.base_index = ci.base_index;
            dci.loc = ci.location;
            dci.value_init = ci.value_init;
            dci.delegating = ci.delegating;
            for (auto &a : ci.args)
              dci.args.push_back(rebind_expression(a, ctx, scope));
            dc.inits.push_back(std::move(dci));
          }
          if (c.body)
            dc.body = rebind_expression(c.body, ctx, scope);
          pattern->ctors.push_back(std::move(dc));
        }
        for (auto &m : body.methods) {
          if ((!m.is_deleted && !m.return_expr) ||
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
              m.deduced_result == DeducedType::None
                  ? m.result.intern(ctx, scope)
                  : DependentType{},
              {},
              rebind_expression(m.return_expr, ctx, scope),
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
              rebind_expression(m.explicit_expr, ctx, scope),
              rebind_expression(m.noexcept_expr, ctx, scope),
              rebind_expression(m.constraint_expr, ctx, scope)};
          dm.params = restore_parameters(m.params);
          pattern->methods.push_back(std::move(dm));
        }
        for (auto &mt : body.member_templates) {
          if (!mt.return_expr || mt.template_params.empty() ||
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
          dmt.template_params = TemplateParameter::intern_all(
              ctx, scope, mt.template_params, mt.location, true);
          dmt.deduced_result = mt.deduced_result;
          if (mt.deduced_result == DeducedType::None)
            dmt.result = mt.result.intern(ctx, scope);
          dmt.params = restore_parameters(mt.params);
          dmt.return_expr = rebind_expression(mt.return_expr, ctx, scope);
          dmt.constraint_expr =
              rebind_expression(mt.constraint_expr, ctx, scope);
          dmt.access = mt.access;
          dmt.is_static = mt.is_static;
          dmt.is_const = mt.is_const;
          dmt.is_constexpr = mt.is_constexpr;
          dmt.is_consteval = mt.is_consteval;
          dmt.is_noexcept = mt.is_noexcept;
          dmt.ref_qualifier = mt.ref_qualifier;
          dmt.noexcept_expr = rebind_expression(mt.noexcept_expr, ctx, scope);
          pattern->member_templates.push_back(std::move(dmt));
        }
        for (auto &field : body.fields)
          pattern->fields.push_back(
              {field.name, field.location, field.mutable_field,
               field.type.intern(ctx, scope), field.init_location,
               rebind_expression(field.default_value, ctx, scope), field.access,
               field.no_unique_address,
               rebind_expression(field.bit_width, ctx, scope),
               rebind_expression(field.alignment_expr, ctx, scope),
               field.packing});
        return pattern;
      };
      // Nested applications already see the primary during restoration.
      // Keep it local to this definition until every pattern is valid.
      struct Binding {
        const Template *&slot;
        const Template *saved;
        ~Binding() { slot = saved; }
      } binding{scope.defining_class, scope.defining_class};
      if (!def.partial)
        scope.defining_class = &def;
      def.class_pattern =
          restore_class(restore_class, *entry.record, entry.declaration, 0);
    } else if (entry.variable) {
      def.var_pattern = std::make_shared<DependentVariable>(DependentVariable{
          entry.declaration, entry.variable->type.intern(ctx, scope),
          rebind_expression(entry.variable->value, ctx, scope),
          entry.variable->is_inline});
    } else if (entry.is_concept) {
      if (!def.constraint_expr)
        invalid(entry.location, "concept constraint");
    } else if (entry.function) {
      auto &ft = *entry.function;
      bool has_body = !entry.forward && !ft.is_deleted;
      if ((entry.forward && ft.is_deleted) ||
          has_body != bool(ft.return_expr) ||
          (ft.is_constexpr && ft.is_consteval) ||
          (ft.is_noexcept && ft.noexcept_expr) ||
          (!ft.deletion_message.empty() &&
           (!ft.is_deleted || ctx.opt.dialect.year < 26)))
        invalid(entry.location, "invalid function template");
      auto fp = std::make_shared<DependentFunction>();
      fp->loc = entry.declaration;
      fp->deduced_result = ft.deduced_result;
      if (ft.deduced_result == DeducedType::None)
        fp->result = ft.result.intern(ctx, scope);
      fp->params = restore_parameters(ft.params);
      fp->return_expr = rebind_expression(ft.return_expr, ctx, scope);
      fp->trailing_constraint =
          rebind_expression(ft.trailing_constraint, ctx, scope);
      fp->is_constexpr = ft.is_constexpr;
      fp->is_consteval = ft.is_consteval;
      fp->is_inline = ft.is_inline;
      fp->is_noexcept = ft.is_noexcept;
      fp->is_deleted = ft.is_deleted;
      fp->deletion_message = ft.deletion_message;
      fp->noexcept_expr = rebind_expression(ft.noexcept_expr, ctx, scope);
      if (fp->noexcept_expr || fp->trailing_constraint)
        def.semantic_constraint = true;
      def.body = fp->canonical_signature(def);
      if (fp->trailing_constraint)
        def.trailing = fp->trailing_constraint->canonical_tokens(def);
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
          auto val = rebind_expression(arg.value, ctx, scope);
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
    if (entry.definition_order && def.func_pattern)
      def.capture_lookup(base + entry.definition_order);
    ctx.generic[id].push_back(&def);
    if (entry.exported && !entry.is_partial)
      scope.publish_template(ctx, id, def);
  }
}
} // namespace cf::front
