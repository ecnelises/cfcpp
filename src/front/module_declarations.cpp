#include "front/lower.hpp"
#include "front/match.hpp"
#include "front/modules.hpp"
#include "front/reflection.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
[[noreturn]] void ModuleDeclarations::unsupported(const Loc &loc,
                                                  string feature) {
  fail(loc, "semantic-only module cannot represent " + std::move(feature),
       "E.module.semantic");
}

namespace {
bool placeholder_parameter(const TemplateParam &param) {
  return !param.type && param.declared.size() == 1 &&
         param.declared.front().is("auto");
}
} // namespace

vector<ModuleDeclarations::Type::Argument>
ModuleDeclarations::Type::capture_arguments(
    const Context &ctx, const ModuleScope &scope, const Template &primary,
    const vector<TemplateArgument> &args, const Loc &loc, unsigned depth) {
  if (args.size() != primary.params.size())
    unsupported(loc, "a concrete class template specialization");
  vector<Argument> out;
  out.reserve(primary.params.size());
  for (size_t i = 0; i < primary.params.size(); ++i) {
    auto &param = primary.params[i];
    auto &arg = args[i];
    if (param.pack || param.template_params)
      unsupported(loc, "a concrete class template specialization");
    if (param.type) {
      if (!arg.type)
        unsupported(loc, "a concrete class template specialization");
      out.push_back({std::make_shared<Type>(
          capture(ctx, scope, arg.type, loc, depth + 1))});
    } else {
      if (!DependentValue::supported(param) || !arg.value || !arg.type)
        unsupported(loc, "a concrete class template specialization");
      bool deduced = placeholder_parameter(param);
      auto declared =
          (deduced || param.value_pattern) ? arg.type : param.value_type;
      if (!declared || declared->plain->k == K::Auto)
        unsupported(loc, "an unresolved template argument type");
      auto value_type = declared->plain;
      auto save = [&](Argument item) {
        if (deduced)
          item.deduced_type = std::make_shared<Type>(
              capture(ctx, scope, value_type, loc, depth + 1));
        out.push_back(std::move(item));
      };
      auto vkind = value_type->k;
      if (vkind == K::Ptr || vkind == K::Ref) {
        if (vkind == K::Ptr && arg.value->kind == N::Literal &&
            arg.value->bits == 0) {
          Argument item;
          item.ptr_arg = true;
          save(std::move(item));
        } else if (vkind == K::Ptr && value_type->elem->k == K::Fn) {
          if (arg.value->kind != N::ConstantAddress || arg.value->bits != 0)
            unsupported(loc, "a concrete class template specialization");
          auto prefix = scope.prefix + "::";
          string found_rel;
          for (auto &fn : ctx.functions) {
            if (!fn.name.starts_with(prefix) || fn.owner || fn.local ||
                fn.is_deleted || fn.symbol != arg.value->text)
              continue;
            auto expected = value_type->elem;
            bool same_sig = fn.result == expected->elem &&
                            fn.variadic == expected->variadic &&
                            fn.vector_call == expected->vector_call &&
                            fn.no_throw == expected->no_throw &&
                            !expected->function_const &&
                            !expected->function_volatile &&
                            expected->function_ref == K::Void &&
                            fn.params.size() == expected->params.size();
            if (same_sig)
              for (size_t pi = 0; pi < fn.params.size(); ++pi)
                if (fn.params[pi]->type->plain != expected->params[pi]) {
                  same_sig = false;
                  break;
                }
            if (!same_sig)
              unsupported(loc, "a mismatched function template argument");
            found_rel = fn.name.substr(prefix.size());
            break;
          }
          if (found_rel.empty())
            unsupported(loc, "an unbound template function argument");
          Argument item;
          item.fn_arg = true;
          item.target_object = std::move(found_rel);
          save(std::move(item));
        } else {
          Expr addr =
              vkind == K::Ptr ? arg.value
              : (arg.value->kind == N::Deref && !arg.value->children.empty())
                  ? arg.value->arg()
                  : nullptr;
          if (!addr || addr->kind != N::ConstantAddress || addr->bits > INT_MAX)
            unsupported(loc, "a concrete class template specialization");
          auto prefix = scope.prefix + "::";
          string found_rel;
          for (auto &[id, v] : ctx.globals) {
            if (!id.starts_with(prefix) ||
                !ctx.declarations.objects.contains(id) ||
                v->symbol != addr->text)
              continue;
            if (v->storage != Storage::Global || v->is_static ||
                v->thread_storage || v->type->ref() || v->owner)
              unsupported(loc, "an unexported template object argument");
            found_rel = id.substr(prefix.size());
            break;
          }
          if (found_rel.empty())
            unsupported(loc, "an unbound template object argument");
          Argument item;
          item.ptr_arg = vkind == K::Ptr;
          item.ref_arg = vkind == K::Ref;
          item.target_object = std::move(found_rel);
          item.target_offset = int(addr->bits);
          save(std::move(item));
        }
        continue;
      }
      if (value_type->object()) {
        if (arg.value->kind != N::Name || !arg.value->var ||
            !arg.value->var->image)
          unsupported(loc, "a concrete class template specialization");
        auto &img = *arg.value->var->image;
        if (!img.inactive.empty() || img.bytes.size() > Object::max_bytes ||
            !Object::valid_union_value(value_type, img.bytes, img.active))
          unsupported(loc, "a concrete class template specialization");
        if (!img.fixups.empty() && !img.active.empty())
          unsupported(loc,
                      "a union template argument with pointer relocations");
        auto captured =
            Object::capture_fixups(ctx, scope, value_type, img, loc);
        Argument item;
        item.object_arg = true;
        item.object_bytes = img.bytes;
        for (auto &a : captured) {
          if (a.is_string)
            unsupported(loc, "a string pointer in a template argument");
          item.object_addresses.push_back(a);
        }
        for (auto &state : img.active) {
          if (state.offset < 0 || state.index < 0)
            unsupported(loc, "a concrete class template specialization");
          auto rel = ModuleVisibility::relative(state.type);
          auto found = ctx.names.find(scope.prefix + "::" + string(rel));
          if (found == ctx.names.end() || !found->second->object() ||
              !found->second->record->is_union ||
              found->second->plain->name != state.type)
            unsupported(loc, "an unbound union template variant");
          item.object_active.push_back(
              {state.offset, string(rel), state.index});
        }
        save(std::move(item));
        continue;
      }
      if (arg.value->kind != N::Literal || !arg.value->type ||
          (!arg.value->type->plain->integral() &&
           !arg.value->type->plain->real() &&
           arg.value->type->plain->k != K::Null &&
           arg.value->type->plain->k != K::Enum))
        unsupported(loc, "a concrete class template specialization");
      bool is_enum_arg = vkind == K::Enum;
      if (is_enum_arg) {
        auto rel_enum = ModuleVisibility::relative(value_type->name);
        auto enum_it = ctx.names.find(scope.prefix + "::" + string(rel_enum));
        if (enum_it == ctx.names.end() || enum_it->second != value_type)
          unsupported(loc, "an unbound enumeration template argument");
        out.push_back({nullptr, string(rel_enum), true, arg.value->bits});
      } else {
        out.push_back({nullptr, string(DependentValue::scalar_name(vkind)),
                       false, arg.value->bits});
      }
    }
  }
  return out;
}

ModuleDeclarations::Type
ModuleDeclarations::Type::capture(const Context &ctx, const ModuleScope &scope,
                                  Ty type, const Loc &loc, unsigned depth) {
  if (depth >= 96)
    unsupported(loc, "a deeply nested type");
  ModuleDeclarations::Type result;
  while (type->ptr() || type->ref() || type->array() || type->member()) {
    if (result.layers.size() >= ModuleDeclarations::max_layers)
      unsupported(loc, "a deeply nested type");
    // Array cv is wholly determined by the element type.
    if (type->array())
      result.layers.push_back({K::Array, false, false, type->count});
    else if (type->member()) {
      if (!type->record || type->record->type->unit_local)
        unsupported(loc, "a pointer to member of a local class");
      auto owner_rel = string(ModuleVisibility::relative(type->record->name));
      auto it = ctx.names.find(scope.prefix + "::" + owner_rel);
      if (it == ctx.names.end() || it->second != type->record->type->plain)
        unsupported(loc, "a pointer to member of an unbound class");
      result.layers.push_back({K::Member, type->is_const, type->is_volatile, 0,
                               std::move(owner_rel)});
    } else
      result.layers.push_back({type->k, type->is_const, type->is_volatile});
    if (!type->array())
      result.layers.back().unaligned = type->is_unaligned;
    type = type->elem;
  }
  if (type->object()) {
    if (type->record->primary_template) {
      auto primary = type->record->primary_template;
      if (type->unit_local || primary->owner || primary->unit_local ||
          primary->partial || !primary->class_pattern)
        unsupported(loc, "a concrete class template specialization");
      auto inst = ctx.instances.find(type->plain);
      if (inst == ctx.instances.end() ||
          (!inst->second.from_primary &&
           !(inst->second.explicit_specialization &&
             inst->second.explicit_class &&
             !inst->second.explicit_class->owner &&
             !inst->second.explicit_class->unit_local)) ||
          inst->second.args.size() != primary->params.size())
        unsupported(loc, "a concrete class template specialization");
      auto rel = ModuleVisibility::relative(primary->name);
      if (find_type_template(ctx, scope, string(rel)) != primary)
        unsupported(loc, "an unbound class template specialization");
      result.record = true;
      result.specialization = true;
      result.complete = type->record->complete;
      result.base = rel;
      result.arguments = capture_arguments(ctx, scope, *primary,
                                           inst->second.args, loc, depth);
    } else {
      result.record = true;
      result.base = ModuleVisibility::relative(type->plain->name);
      auto it = ctx.names.find(scope.prefix + "::" + result.base);
      if (it == ctx.names.end() || it->second != type->plain)
        unsupported(loc, "an unbound class type");
    }
  } else if (type->k == K::Enum) {
    if (type->unit_local || type->plain->name.contains(".__local."))
      unsupported(loc, "a local enumeration type");
    auto rel = ModuleVisibility::relative(type->plain->name);
    auto it = ctx.names.find(scope.prefix + "::" + string(rel));
    if (it == ctx.names.end() || it->second != type->plain)
      unsupported(loc, "an unbound enumeration type");
    result.is_enum = true;
    result.base = rel;
  } else if (type->k == K::Fn) {
    result.is_function = true;
    result.fn_variadic = type->variadic;
    result.fn_vector_call = type->vector_call;
    result.fn_noexcept = type->no_throw;
    result.fn_const = type->function_const;
    result.fn_volatile = type->function_volatile;
    result.fn_ref = type->function_ref;
    result.fn_result =
        std::make_shared<Type>(capture(ctx, scope, type->elem, loc, depth + 1));
    result.fn_params.reserve(type->params.size());
    for (auto p : type->params)
      result.fn_params.push_back(capture(ctx, scope, p, loc, depth + 1));
    std::ranges::reverse(result.layers);
    return result;
  } else {
    if (type->k > K::Null)
      unsupported(loc, "type '" + type->name + "'");
    result.base = type->plain->name;
  }
  result.constant = type->is_const;
  result.vol = type->is_volatile;
  result.unaligned = type->is_unaligned;
  std::ranges::reverse(result.layers);
  return result;
}

namespace {
// Other imports can put additional overloads in the same namespace.
// Anchor the target to its declaration in the partition. An occurrence
// number distinguishes declarations produced at one macro expansion.
struct PartitionTarget {
  unsigned epoch;
  Loc location;
  bool at(const Loc &site) const {
    return location.file == site.file && location.line == site.line &&
           location.column == site.column;
  }
};
vector<PartitionTarget> partition_targets(const Context &ctx,
                                          const ModuleScope &scope,
                                          const string &name,
                                          const string &kind) {
  vector<PartitionTarget> result;
  if (kind == "function") {
    if (auto it = ctx.overloads.find(name); it != ctx.overloads.end())
      for (auto *f : it->second) {
        auto old = scope.partition_functions.find(f);
        if (f->name == name && old != scope.partition_functions.end())
          result.push_back({f->first_declaration, old->second.declaration});
      }
  } else if (kind == "template") {
    if (auto it = ctx.generic.find(name); it != ctx.generic.end())
      for (auto *def : it->second)
        if (def->name == name && scope.inherited(def->first_declaration))
          result.push_back({def->first_declaration, def->loc});
  }
  std::ranges::sort(result, {}, &PartitionTarget::epoch);
  return result;
}
} // namespace

ModuleDeclarations ModuleDeclarations::capture(Context &ctx,
                                               const ModuleUnit &unit,
                                               const ModuleScope &scope) {
  ModuleDeclarations result;
  result.location = unit.location;
  // Without a replay stream every declaration needed by an importer
  // must be accounted for. This includes hidden declarations that a
  // later implementation unit can find in the same module.
  if (unit.header || !unit.interface)
    unsupported(unit.location, "an implementation partition or header unit");
  for (auto &d : unit.directives) {
    if (d.kind == ModuleDirective::Private)
      break;
    if (d.kind == ModuleDirective::Import) {
      if (!d.provider || !d.provider->declarations)
        unsupported(d.loc,
                    "import '" + d.name + "' without a semantic interface");
      result.imports.push_back({d.name, d.loc, d.exported});
    }
  }
  if (scope.unsupported_using)
    unsupported(scope.unsupported_using, "a using-declaration");
  // Includes in a global fragment may supply the implementation of a
  // generator. Its result must be self-contained in the named purview.
  for (auto &d : unit.directives)
    if (d.kind == ModuleDirective::Named) {
      auto limit = unit.import_limit();
      for (auto i = d.end; i < limit; ++i)
        if (unit.tokens[i].loc.file != unit.path)
          unsupported(unit.tokens[i].loc,
                      "a textual include in module purview");
      break;
    }
  if (ctx.reflections && !ctx.reflections->annotations.empty())
    unsupported(unit.location, "annotations");

  auto prefix = scope.prefix + "::";
  auto belongs = [&](const string &name) {
    return name == scope.prefix || name.starts_with(prefix);
  };
  auto &index = ctx.declarations;
  auto is_inline_ns = [&](const string &full_name) {
    auto parent = scope_of(full_name);
    if (parent.empty())
      parent = scope.prefix;
    auto it = ctx.inline_namespaces.find(parent);
    if (it == ctx.inline_namespaces.end())
      return false;
    return std::ranges::find(it->second, full_name) != it->second.end();
  };
  for (auto &[name, point] : index.spaces) {
    if (!name.starts_with(prefix))
      continue;
    if (auto ait = ctx.namespace_alias.find(name);
        ait != ctx.namespace_alias.end()) {
      if (!ait->second.starts_with(prefix) ||
          !ctx.namespaces.contains(ait->second))
        unsupported(point.site, "external namespace aliases");
      result.namespace_aliases.emplace(
          name.substr(prefix.size()),
          NamespaceAlias{point.site, ait->second.substr(prefix.size()),
                         ctx.modules->exported_names.contains(name)});
      continue;
    }
    result.spaces.emplace(name.substr(prefix.size()),
                          Space{point.site,
                                ctx.modules->exported_names.contains(name),
                                point.imported || scope.inherited(point.epoch),
                                is_inline_ns(name)});
  }
  for (auto &[name, nested] : ctx.inline_namespaces)
    if (belongs(name))
      for (auto &child : nested)
        if (!child.starts_with(prefix))
          unsupported(unit.location, "inline namespaces");
  auto rel_of = [&](const string &full) -> string {
    if (full == scope.prefix)
      return {};
    return full.starts_with(prefix) ? full.substr(prefix.size()) : full;
  };
  for (auto &d : scope.using_directives) {
    if (!belongs(d.space) || !d.target.starts_with(prefix) ||
        !ctx.namespaces.contains(d.target))
      unsupported(d.loc, "external using-directives");
    result.using_directives.push_back(
        {rel_of(d.space), rel_of(d.target), d.loc});
  }
  for (auto &[name, uses] : ctx.namespace_uses)
    if (belongs(name))
      for (auto &target : uses) {
        if (!std::ranges::any_of(scope.using_directives, [&](const auto &d) {
              return d.space == name && d.target == target;
            }))
          unsupported(unit.location, "using-directives");
      }
  for (auto &ue : scope.using_enums) {
    if (!belongs(ue.space) || !ue.enum_name.starts_with(prefix))
      unsupported(ue.loc, "external using enum");
    result.using_enums.push_back(
        {rel_of(ue.space), rel_of(ue.enum_name), ue.loc, ue.exported});
  }
  FileSet using_type_names, using_intro_names;
  for (auto &u : scope.using_decls) {
    if (!u.name.starts_with(prefix) || !u.target.starts_with(prefix))
      unsupported(u.loc, "external using-declarations");
    auto rel_name = u.name.substr(prefix.size());
    auto rel_target = u.target.substr(prefix.size());
    if (u.name == u.target)
      continue;
    auto prev =
        std::ranges::find_if(result.using_declarations, [&](const auto &entry) {
          return entry.name == rel_name && entry.target == rel_target &&
                 entry.kind == u.kind && entry.entity == u.entity;
        });
    if (prev != result.using_declarations.end()) {
      prev->exported |= u.exported;
      continue;
    }
    unsigned order = 0;
    if (u.entity) {
      auto it = index.introductions.find(u.name);
      if (it == index.introductions.end() || !it->second.contains(u.entity))
        unsupported(u.loc, "a missing using-declaration binding");
      order = it->second.at(u.entity).epoch;
    }
    result.using_declarations.push_back(
        {rel_name, rel_target, u.kind, u.loc, u.exported, u.entity, order});
    if (u.kind == "type")
      using_type_names.insert(rel_name);
    if (u.kind == "function" || u.kind == "template")
      using_intro_names.insert(u.name);
  }
  for (auto &[name, uses] : index.introductions)
    if (belongs(name))
      for (auto &[entity, point] : uses)
        if (!point.imported && !scope.inherited(point.epoch) &&
            !using_intro_names.contains(name))
          unsupported(point.site, "using-declarations");
  for (auto &[name, point] : index.types) {
    if (!name.starts_with(prefix) ||
        ((point.imported || scope.inherited(point.epoch)) &&
         !scope.partition_forwards.contains(name)))
      continue;
    if (using_type_names.contains(name.substr(prefix.size())))
      continue;
    auto found = ctx.names.find(name);
    if (found == ctx.names.end() || !point.epoch)
      unsupported(point.site, "a type declaration");
    auto target = found->second;
    if (scope.partition_forwards.contains(name) &&
        (!target->object() || !target->record->complete))
      continue;
    if (target->name != name)
      if (auto ait = ctx.type_access.find(name);
          ait != ctx.type_access.end() && ait->second.first &&
          ait->second.first->name.starts_with(prefix) &&
          index.types.contains(ait->second.first->name))
        continue;
    if (target->k == K::Enum && target->name == name)
      continue;
    if (target->object() && target->name == name) {
      auto capture_nested = [&](auto &&self, const Record &owner) -> void {
        vector<std::pair<size_t, string>> ordered;
        for (auto &[full, decl_at] : owner.declared_types)
          ordered.emplace_back(decl_at, full);
        std::ranges::sort(ordered);
        for (auto &[decl_at, full] : ordered) {
          (void)decl_at;
          auto it = ctx.names.find(full);
          if (it == ctx.names.end() || !it->second ||
              it->second->name != full || !it->second->object() ||
              it->second->record->anonymous_union ||
              it->second->record->anonymous_struct)
            continue;
          if (!full.starts_with(prefix))
            continue;
          auto rel = full.substr(prefix.size());
          if (!result.records.contains(rel))
            result.records.emplace(
                rel, Aggregate::capture(ctx, scope, *it->second->record));
          self(self, *it->second->record);
        }
      };
      result.records.emplace(name.substr(prefix.size()),
                             Aggregate::capture(ctx, scope, *target->record));
      capture_nested(capture_nested, *target->record);
      continue;
    }
    auto location = point.site;
    if (ctx.reflections) {
      auto &sites = ctx.reflections->locations;
      if (auto site = sites.find(name); site != sites.end())
        location = site->second;
    }
    result.aliases.emplace(
        name.substr(prefix.size()),
        Alias{location, Type::capture(ctx, scope, found->second, location),
              ctx.modules->exported_names.contains(name)});
  }
  result.capture_enums(ctx, scope);
  result.capture_objects(ctx, scope);
  result.capture_templates(ctx, scope);
  result.capture_specializations(ctx, scope);
  result.capture_var_specializations(ctx, scope);
  std::unordered_set<const Record *> spec_owners;
  for (auto &[ty, info] : ctx.instances) {
    if (!ty->object())
      continue;
    if (info.explicit_specialization) {
      if (info.explicit_class &&
          info.explicit_class->name.starts_with(prefix) &&
          !info.explicit_class->owner && !info.explicit_class->unit_local)
        spec_owners.insert(ty->record);
    } else if (auto *primary = ty->record->primary_template;
               primary && primary->class_pattern &&
               primary->name.starts_with(prefix) && !primary->owner &&
               !primary->unit_local) {
      spec_owners.insert(ty->record);
    }
  }
  for (auto &[name, entry] : scope.published)
    if (!entry.namespace_alias.empty()) {
      if (!result.namespace_aliases.contains(name))
        result.namespace_aliases.emplace(
            name,
            NamespaceAlias{unit.location,
                           entry.namespace_alias.starts_with(prefix)
                               ? entry.namespace_alias.substr(prefix.size())
                               : entry.namespace_alias,
                           true});
      else
        result.namespace_aliases.at(name).exported = true;
    }

  std::unordered_set<unsigned> function_templates;
  for (const auto &entry : result.templates)
    if (entry.function && entry.order)
      function_templates.insert(entry.order);
  for (auto &f : ctx.functions) {
    if (!f.name.starts_with(prefix))
      continue;
    if (auto it = scope.partition_functions.find(&f);
        it != scope.partition_functions.end()) {
      auto &prior = it->second;
      size_t defaults = 0;
      for (auto param : f.params)
        defaults += param->has_initializer();
      if (f.defined == prior.defined && f.exported == prior.exported &&
          defaults == prior.defaults)
        continue;
      if (defaults < prior.defaults || (prior.defined && !f.defined) ||
          f.local || f.instantiated || f.weak || f.inline_decl || f.defaulted ||
          f.is_deleted || f.contracts || f.c_link || f.coroutine ||
          f.block_only || f.ctor || f.dtor ||
          unqualified(f.name).starts_with("operator") ||
          ctx.dll_imports.contains(f.symbol))
        unsupported(f.loc, "this redeclaration of a partition function");
      FunctionUpdate update{f.name.substr(prefix.size()),
                            prior.declaration,
                            f.loc,
                            {},
                            prior.defaults,
                            f.defined && !prior.defined,
                            f.exported && !prior.exported};
      for (size_t i = 0; i < f.params.size(); ++i) {
        auto p = f.params[i];
        Parameter item{p->name, p->loc,
                       Type::capture(ctx, scope, p->type, p->loc)};
        if (p->has_initializer() && i < f.params.size() - prior.defaults) {
          if (!capture_default(ctx, scope, *p, item.default_bytes,
                               item.default_expr))
            unsupported(p->loc, "a default argument added after a partition");
          item.has_default = true;
        }
        update.parameters.push_back(std::move(item));
      }
      result.function_updates.push_back(std::move(update));
      continue;
    }
    if (f.owner) {
      if (result.records.contains(f.owner->name.substr(prefix.size())) ||
          spec_owners.contains(f.owner))
        continue;
      unsupported(f.loc, "function '" + unqualified(f.name) + "'");
    }
    // [temp.explicit] Instantiating a function template introduces no
    // new overload. Its provider body stays in the object file. An importer
    // forms its own calls from the captured template, including deduction
    // and constraints. A specialization or extern template needs more state.
    if (f.instantiated && f.function_template && f.pattern && !f.exported &&
        !f.explicit_specialization &&
        f.instantiation != Instantiation::Declaration &&
        f.name == f.pattern->name &&
        (function_templates.contains(f.pattern->first_declaration) ||
         scope.inherited(f.pattern->first_declaration)))
      continue;
    bool defaulted_eq = f.defaulted && !f.defaulted_late &&
                        unqualified(f.name) == "operator==" &&
                        f.result->k == K::Bool && f.params.size() == 2 &&
                        f.params[0]->type == f.params[1]->type;
    bool synth_eq =
        defaulted_eq &&
        std::ranges::any_of(ctx.functions, [&](const Function &o) {
          return &o != &f && o.defaulted && !o.owner &&
                 unqualified(o.name) == "operator<=>" &&
                 o.loc.file == f.loc.file && o.loc.line == f.loc.line &&
                 o.loc.column == f.loc.column && o.hidden_in == f.hidden_in &&
                 o.params.size() == 2 && o.params[0]->type == f.params[0]->type;
        });
    if (synth_eq)
      continue;
    string ord;
    bool defaulted_spaceship = f.defaulted && !f.defaulted_late &&
                               unqualified(f.name) == "operator<=>" &&
                               f.params.size() == 2 &&
                               f.params[0]->type == f.params[1]->type &&
                               f.result && f.result->object();
    if (defaulted_spaceship) {
      if (f.result->plain->name == "std::strong_ordering")
        ord = "strong_ordering";
      else if (f.result->plain->name == "std::weak_ordering")
        ord = "weak_ordering";
      else if (f.result->plain->name == "std::partial_ordering")
        ord = "partial_ordering";
      else
        defaulted_spaceship = false;
    }
    bool defaulted_cmp = defaulted_eq || defaulted_spaceship;
    bool is_inline_or_constexpr =
        !defaulted_cmp && !f.defaulted && !f.is_deleted && !f.variadic &&
        !f.c_link && (f.constant || f.immediate || f.inline_decl || f.weak);
    ValuePattern return_expr;
    if (is_inline_or_constexpr)
      return_expr = capture_return_expr(ctx, scope, f);
    bool simple_inline = is_inline_or_constexpr && bool(return_expr);
    if ((f.defaulted && !defaulted_cmp) ||
        (!f.hidden_in.empty() && !defaulted_cmp) ||
        (f.weak && !f.is_deleted && !defaulted_cmp && !simple_inline) ||
        f.local || f.block_only ||
        (f.inline_decl && !defaulted_cmp && !simple_inline) ||
        (f.constant && !defaulted_cmp && !simple_inline) ||
        (f.immediate && !simple_inline) || f.instantiated || f.contracts ||
        f.coroutine || f.return_pattern || f.literal_max || f.constrained ||
        !f.return_constraint.empty() || f.name.contains("::operator ") ||
        f.symbol != ctx.mangle(f))
      unsupported(f.loc, "function '" + unqualified(f.name) + "'");
    vector<string> hidden_in;
    for (auto *hr : f.hidden_in) {
      if (!hr || !hr->name.starts_with(prefix) ||
          !result.records.contains(hr->name.substr(prefix.size())))
        unsupported(f.loc, "an unsupported hidden friend class");
      hidden_in.push_back(hr->name.substr(prefix.size()));
    }
    std::ranges::sort(hidden_in);
    auto dup = std::ranges::unique(hidden_in);
    hidden_in.erase(dup.begin(), dup.end());
    Signature signature{f.name.substr(prefix.size()),
                        f.loc,
                        defaulted_spaceship
                            ? Type{"void"}
                            : Type::capture(ctx, scope, f.result, f.loc),
                        {},
                        f.exported,
                        f.defined,
                        f.variadic,
                        f.no_throw,
                        f.explicit_noexcept,
                        f.no_return,
                        f.vector_call,
                        f.c_link,
                        f.is_deleted,
                        f.deletion_message,
                        defaulted_cmp,
                        simple_inline && f.constant,
                        simple_inline && f.immediate,
                        simple_inline && (f.inline_decl || f.weak),
                        std::move(return_expr),
                        std::move(hidden_in),
                        std::move(ord),
                        ctx.dll_imports.contains(f.symbol)};
    for (auto param : f.params) {
      if (param->indeterminate)
        unsupported(param->loc, "attributed parameters");
      Parameter item{param->name, param->loc,
                     Type::capture(ctx, scope, param->type, param->loc)};
      if (param->has_initializer()) {
        if (!capture_default(ctx, scope, *param, item.default_bytes,
                             item.default_expr))
          unsupported(param->loc, "default arguments");
        item.has_default = true;
      }
      signature.parameters.push_back(std::move(item));
    }
    signature.order = f.first_declaration;
    result.functions.push_back(std::move(signature));
  }
  // Serialize interleaved declarations and introductions in relative
  // order. A using-declaration introduces each overload visible at its
  // own point, even when a later declaration adds another overload.
  vector<unsigned> points;
  for (auto &entry : result.templates)
    points.push_back(entry.order);
  for (auto &fn : result.functions)
    points.push_back(fn.order);
  for (auto &u : result.using_declarations)
    if (u.order)
      points.push_back(u.order);
  std::ranges::sort(points);
  auto rank = [&](unsigned epoch) {
    return unsigned(std::upper_bound(points.begin(), points.end(), epoch) -
                    points.begin());
  };
  for (auto &id : ctx.modules->global_names) {
    if (!id.starts_with(prefix))
      continue;
    auto name = id.substr(prefix.size());
    if (result.records.contains(name) || result.enums.contains(name) ||
        result.objects.contains(name))
      result.global_names.push_back(std::move(name));
  }
  std::ranges::sort(result.global_names);
  auto declaration_order = [&](unsigned epoch) {
    auto order = rank(epoch);
    if (ctx.modules->global_overloads.contains(epoch))
      result.global_overloads.push_back(order);
    return order;
  };
  for (auto &entry : result.templates) {
    entry.order = declaration_order(entry.order);
    entry.definition_order = rank(entry.definition_order);
  }
  for (auto &fn : result.functions)
    fn.order = declaration_order(fn.order);
  std::ranges::sort(result.global_overloads);
  auto from_partition = [&](const auto &points, const string &name) {
    auto it = points.find(prefix + name);
    return it != points.end() && scope.inherited(it->second.epoch);
  };
  for (auto &ue : result.using_enums) {
    auto it = result.enums.find(ue.enum_name);
    if ((it == result.enums.end() || !it->second.defined) &&
        !from_partition(index.types, ue.enum_name))
      unsupported(ue.location, "using enum target '" + ue.enum_name + "'");
  }
  FileSet introduced_types;
  for (auto &u : result.using_declarations) {
    if (u.order) {
      u.order = rank(u.order);
      if (scope.inherited(u.entity)) {
        auto prior = partition_targets(ctx, scope, prefix + u.target, u.kind);
        auto selected =
            std::ranges::find(prior, u.entity, &PartitionTarget::epoch);
        if (selected == prior.end() || !selected->location)
          unsupported(u.location,
                      "using-declaration target '" + u.target + "'");
        u.partition_declaration = selected->location;
        u.entity =
            1 +
            unsigned(std::count_if(prior.begin(), selected, [&](auto &item) {
              return item.at(u.partition_declaration);
            }));
        continue;
      }
      u.entity = rank(u.entity);
    }
    if (u.kind == "type") {
      if (!result.enums.contains(u.target) &&
          !result.records.contains(u.target) &&
          !result.aliases.contains(u.target) &&
          !introduced_types.contains(u.target) &&
          !from_partition(index.types, u.target))
        unsupported(u.location, "using-declaration target '" + u.target + "'");
      introduced_types.insert(u.name);
    } else if (u.kind == "object") {
      if (!result.objects.contains(u.target) &&
          !from_partition(index.objects, u.target))
        unsupported(u.location, "using-declaration target '" + u.target + "'");
    } else if (u.kind == "enumerator") {
      auto split = u.target.rfind("::");
      bool ok = false;
      if (split != string::npos) {
        auto it = result.enums.find(u.target.substr(0, split));
        auto ename = u.target.substr(split + 2);
        if (it != result.enums.end() && it->second.defined)
          ok = std::ranges::any_of(it->second.enumerators, [&](const auto &e) {
            return e.name == ename;
          });
        else
          ok = from_partition(index.types, u.target.substr(0, split)) &&
               ctx.globals.contains(prefix + u.target);
      }
      if (!ok)
        unsupported(u.location, "using-declaration target '" + u.target + "'");
    } else if (u.kind == "function") {
      if (!std::ranges::any_of(result.functions, [&](const auto &f) {
            return f.name == u.target && f.order == u.entity;
          }))
        unsupported(u.location, "using-declaration target '" + u.target + "'");
    } else if (u.kind == "template") {
      if (!std::ranges::any_of(result.templates, [&](const auto &t) {
            return t.name == u.target && t.order == u.entity;
          }))
        unsupported(u.location, "using-declaration target '" + u.target + "'");
    } else {
      unsupported(u.location, "using-declaration kind '" + u.kind + "'");
    }
  }
  return result;
}

vector<TemplateArgument> ModuleDeclarations::Type::intern_arguments(
    Context &ctx, const ModuleScope &scope, const Template &primary,
    const vector<Argument> &arguments, const Loc &loc, unsigned depth) {
  if (arguments.size() != primary.params.size())
    fail(loc, "invalid template argument count in module interface",
         "E.module.image");
  auto &types = ctx.types;
  vector<TemplateArgument> values;
  values.reserve(arguments.size());
  for (size_t i = 0; i < arguments.size(); ++i) {
    auto &param = primary.params[i];
    auto &arg = arguments[i];
    if (param.pack || param.template_params || param.type != bool(arg.type))
      fail(loc, "invalid template argument in module interface",
           "E.module.image");
    auto value_type = param.value_type ? param.value_type->plain : nullptr;
    bool deduced = placeholder_parameter(param);
    if (param.value_pattern) {
      auto declared = param.value_pattern->substitute(ctx, primary, {}, nullptr,
                                                      nullptr, &values);
      if (!declared)
        fail(loc, "invalid dependent argument type in module interface",
             "E.module.image");
      value_type = (*declared)->plain;
      if (value_type->array() || value_type->k == K::Fn)
        value_type = types.decay(value_type);
    }
    if (arg.deduced_type) {
      if (!deduced || !(arg.ptr_arg || arg.fn_arg || arg.object_arg))
        fail(loc, "unexpected deduced argument type in module interface",
             "E.module.image");
      value_type = arg.deduced_type->intern(ctx, scope, loc, depth + 1);
      if (value_type != value_type->plain || value_type->ref())
        fail(loc, "invalid deduced argument type in module interface",
             "E.module.image");
    }
    if (arg.type)
      values.push_back({arg.type->intern(ctx, scope, loc, depth + 1)});
    else if (arg.fn_arg) {
      if (!value_type || value_type->k != K::Ptr || !value_type->elem ||
          value_type->elem->k != K::Fn || arg.target_object.empty())
        fail(loc, "invalid function template argument in module interface",
             "E.module.image");
      auto ov = ctx.overloads.find(scope.prefix + "::" + arg.target_object);
      if (ov == ctx.overloads.end())
        fail(loc, "unknown template function argument in module interface",
             "E.module.image");
      Function *matched = nullptr;
      for (auto *fn : ov->second) {
        if (fn->owner || fn->local || fn->is_deleted)
          continue;
        if (fn->type(ctx.types) == value_type->elem) {
          if (matched)
            fail(loc,
                 "ambiguous template function argument in module interface",
                 "E.module.image");
          matched = fn;
        }
      }
      if (!matched)
        fail(loc, "unmatched template function argument in module interface",
             "E.module.image");
      auto expr =
          ctx.make(N::ConstantAddress, loc, value_type, {}, matched->symbol);
      expr->bits = 0;
      values.push_back({value_type, expr});
    } else if (arg.ptr_arg || arg.ref_arg) {
      if (!value_type || (arg.ptr_arg && value_type->k != K::Ptr) ||
          (arg.ref_arg && value_type->k != K::Ref))
        fail(loc,
             "invalid pointer/reference template argument in module interface",
             "E.module.image");
      if (arg.ptr_arg && arg.target_object.empty()) {
        if (arg.target_offset != 0)
          fail(loc, "invalid null pointer offset in module interface",
               "E.module.image");
        values.push_back({value_type, ctx.literal(loc, value_type, 0)});
      } else {
        auto dest_it =
            ctx.globals.find(scope.prefix + "::" + arg.target_object);
        if (dest_it == ctx.globals.end())
          fail(loc, "unknown template object argument in module interface",
               "E.module.image");
        auto dest = dest_it->second;
        if (dest->storage != Storage::Global || dest->is_static ||
            dest->thread_storage || dest->type->ref() || dest->owner ||
            arg.target_offset < 0 ||
            (dest->type->incomplete() ? arg.target_offset != 0
                                      : arg.target_offset > dest->type->size()))
          fail(loc, "invalid template object argument in module interface",
               "E.module.image");
        if (arg.ptr_arg) {
          auto expr =
              ctx.make(N::ConstantAddress, loc, value_type, {}, dest->symbol);
          expr->bits = uint64_t(arg.target_offset);
          values.push_back({value_type, expr});
        } else if (arg.target_offset == 0 &&
                   dest->type->plain == value_type->elem->plain) {
          values.push_back({value_type, ctx.use(dest, loc)});
        } else {
          auto addr = ctx.make(N::ConstantAddress, loc,
                               types.ptr(value_type->elem), {}, dest->symbol);
          addr->bits = uint64_t(arg.target_offset);
          auto ref_expr = ctx.make(N::Deref, loc, value_type->elem, {addr});
          ref_expr->lvalue = true;
          values.push_back({value_type, ref_expr});
        }
      }
    } else if (arg.object_arg) {
      if (!value_type || !value_type->object() ||
          !value_type->record->complete || !structural(value_type) ||
          arg.object_bytes.size() > Object::max_bytes)
        fail(loc, "invalid structural template argument in module interface",
             "E.module.image");
      if (!arg.object_addresses.empty() && !arg.object_active.empty())
        fail(loc, "invalid union template relocation in module interface",
             "E.module.image");
      vector<ir::UnionState> active;
      active.reserve(arg.object_active.size());
      for (auto &a : arg.object_active) {
        auto found = ctx.names.find(scope.prefix + "::" + a.type);
        if (found == ctx.names.end() || !found->second->object() ||
            !found->second->record->complete ||
            !found->second->record->is_union || a.offset < 0 || a.index < 0 ||
            size_t(a.index) >= found->second->record->fields.size() ||
            size_t(a.offset) + size_t(found->second->size()) >
                arg.object_bytes.size())
          fail(loc, "invalid union variant in module interface",
               "E.module.image");
        active.push_back({a.offset, found->second->plain->name,
                          found->second->size(), a.index});
      }
      if (!Object::valid_union_value(value_type, arg.object_bytes, active))
        fail(loc, "invalid structural template argument in module interface",
             "E.module.image");
      Variable temp{"template parameter", types.qualify(value_type, true), loc,
                    Storage::Global};
      temp.constant = true;
      temp.inline_storage = true;
      temp.image = static_storage(temp);
      temp.image->bytes = arg.object_bytes;
      temp.image->active = std::move(active);
      Object::restore_fixups(ctx, scope, value_type, arg.object_addresses,
                             *temp.image, loc);
      auto formed_val = parameter_image(ctx, std::move(temp));
      values.push_back({value_type, formed_val.expression});
    } else if (arg.enum_value_type) {
      auto found = ctx.names.find(scope.prefix + "::" + arg.value_type);
      if (found == ctx.names.end() || found->second->k != K::Enum ||
          (!deduced && (!value_type || found->second->plain != value_type)))
        fail(loc, "invalid enumeration template argument in module interface",
             "E.module.image");
      auto expr = ctx.literal(loc, found->second->plain, arg.bits);
      expr->integer_literal = false;
      values.push_back({found->second->plain, expr});
    } else {
      auto found = types.builtins.find(arg.value_type);
      if (found == types.builtins.end() ||
          (!found->second->integral() && !found->second->real() &&
           found->second->k != K::Null) ||
          (!deduced && (!value_type || found->second->plain != value_type)))
        fail(loc, "invalid constant template argument in module interface",
             "E.module.image");
      if (found->second->k == K::Bool && arg.bits > 1)
        fail(loc, "invalid bool template argument in module interface",
             "E.module.image");
      if (found->second->k == K::Null && arg.bits != 0)
        fail(loc, "invalid nullptr_t template argument in module interface",
             "E.module.image");
      auto expr = ctx.literal(loc, found->second->plain, arg.bits);
      expr->integer_literal =
          found->second->integral() && found->second->k != K::Bool;
      values.push_back({found->second->plain, expr});
    }
  }
  return values;
}

void ModuleDeclarations::capture_specializations(Context &ctx,
                                                 const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  vector<std::pair<Ty, const TemplateInstance *>> ordered;
  for (auto &[ty, info] : ctx.instances) {
    if (!info.explicit_specialization || !info.explicit_class)
      continue;
    if (!info.explicit_class->name.starts_with(prefix) ||
        info.explicit_class->owner || info.explicit_class->unit_local)
      continue;
    if (!ty->object() || !ty->record->primary_template)
      unsupported(info.explicit_class->loc,
                  "an unsupported explicit specialization");
    ordered.emplace_back(ty, &info);
  }
  std::ranges::sort(ordered, [](const auto &a, const auto &b) {
    return std::tuple(a.second->explicit_class->first_declaration,
                      a.first->name) <
           std::tuple(b.second->explicit_class->first_declaration,
                      b.first->name);
  });
  for (auto &[ty, info] : ordered) {
    auto *primary = ty->record->primary_template;
    auto *exact = info->explicit_class;
    auto rel = ModuleVisibility::relative(primary->name);
    if (find_type_template(ctx, scope, string(rel)) != primary ||
        info->args.size() != primary->params.size())
      unsupported(exact->loc, "an unbound explicit class specialization");
    auto arguments =
        Type::capture_arguments(ctx, scope, *primary, info->args, exact->loc);
    auto body = Aggregate::capture(ctx, scope, *ty->record, true);
    body.exported = exact->exported;
    specializations.push_back(
        {string(rel), exact->loc, std::move(arguments), std::move(body)});
  }
}

void ModuleDeclarations::capture_var_specializations(Context &ctx,
                                                     const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  vector<const Template *> ordered;
  for (auto &[id, items] : ctx.generic) {
    if (!id.starts_with(prefix))
      continue;
    for (auto *def : items) {
      if (def->name == id && def->variable && !def->is_concept &&
          def->partial && def->params.empty() && !def->owner &&
          !def->unit_local)
        ordered.push_back(def);
    }
  }
  std::ranges::sort(ordered, [](const auto *a, const auto *b) {
    return std::tuple(a->first_declaration, a->loc.line, a->loc.column) <
           std::tuple(b->first_declaration, b->loc.line, b->loc.column);
  });
  for (auto *def : ordered) {
    const Template *primary = nullptr;
    for (auto *cand : ctx.generic.at(def->name)) {
      if (!cand->partial && cand->variable && !cand->is_concept &&
          cand->var_pattern && !cand->owner && !cand->unit_local) {
        if (primary)
          unsupported(def->loc, "an explicit variable template specialization");
        primary = cand;
      }
    }
    if (!primary || primary->params.empty())
      unsupported(def->loc, "an explicit variable template specialization");
    for (auto &param : primary->params)
      if (param.pack || param.template_params ||
          (!param.type && !DependentValue::supported(param)))
        unsupported(def->loc, "an explicit variable template specialization");
    if (!def->explicit_variable ||
        def->explicit_variable->arguments.size() != primary->params.size())
      unsupported(def->loc, "an explicit variable template specialization");
    auto &key = def->explicit_variable->key;
    auto &args = def->explicit_variable->arguments;
    if (!ctx.globals.contains(key)) {
      try {
        Parser binding(ctx, {});
        binding.ns = def->scope;
        binding.scopes = def->environment;
        binding.apply_variable(*primary, def->loc, TemplateArguments(args),
                               binding, 0);
      } catch (const Error &) {
        unsupported(def->loc, "an explicit variable template specialization");
      }
    }
    auto git = ctx.globals.find(key);
    if (git == ctx.globals.end())
      unsupported(def->loc, "an explicit variable template specialization");
    auto *v = git->second;
    if (v->external || v->storage != Storage::Global || v->owner ||
        v->thread_storage || v->type->ref())
      unsupported(def->loc, "an explicit variable template specialization");
    auto bytes = Object::representation(*v);
    if (bytes.empty())
      unsupported(def->loc,
                  "an explicit variable template specialization initializer");
    vector<Object::Address> addresses;
    if (v->image && !v->image->fixups.empty())
      addresses =
          Object::capture_fixups(ctx, scope, v->type, *v->image, def->loc);
    auto arguments =
        Type::capture_arguments(ctx, scope, *primary, args, def->loc);
    Object obj{v->loc,
               Type::capture(ctx, scope, v->type, v->loc),
               v->declared_alignment.requested,
               false,
               true,
               v->constant,
               v->inline_storage,
               v->thread_storage,
               std::move(bytes),
               std::move(addresses)};
    var_specializations.push_back(
        {string(ModuleVisibility::relative(primary->name)), def->loc,
         std::move(arguments), std::move(obj)});
  }
}

void ModuleDeclarations::restore_var_specializations(Context &ctx,
                                                     ModuleScope &scope) const {
  if (var_specializations.empty())
    return;
  FileSet seen_keys;
  for (auto &vspec : var_specializations) {
    auto it = ctx.generic.find(scope.prefix + "::" + vspec.primary);
    if (it == ctx.generic.end())
      fail(vspec.location,
           "unknown primary variable template for specialization in module "
           "interface",
           "E.module.image");
    const Template *primary = nullptr;
    for (auto *cand : it->second) {
      if (cand->variable && !cand->is_concept && !cand->partial &&
          cand->var_pattern) {
        if (primary)
          fail(vspec.location,
               "ambiguous primary variable template in module interface",
               "E.module.image");
        primary = cand;
      }
    }
    if (!primary || primary->params.size() != vspec.arguments.size())
      fail(vspec.location,
           "unknown primary variable template for specialization in module "
           "interface",
           "E.module.image");
    auto values = Type::intern_arguments(ctx, scope, *primary, vspec.arguments,
                                         vspec.location);
    Parser binding(ctx, {});
    auto formed_key =
        TemplateMatch::bind_resolved(binding, *primary, values, vspec.location);
    if (!formed_key)
      fail(vspec.location, formed_key.error().what(), "E.module.image");
    auto &key = *formed_key;
    if (!seen_keys.insert(key).second || ctx.globals.contains(key))
      fail(vspec.location,
           "duplicate explicit variable specialization in module interface",
           "E.module.image");
    auto &obj = vspec.value;
    auto type = obj.type.intern(ctx, scope, obj.location);
    auto elem = type;
    while (elem->array())
      elem = elem->elem;
    if (elem->object() && !elem->record->complete) {
      try {
        Parser(ctx, {}).complete_class(elem, obj.location);
      } catch (const Error &e) {
        fail(obj.location, e.what(), "E.module.image");
      }
    }
    if (type->k == K::RRef || type->k == K::Void || type->ref() ||
        type->incomplete())
      fail(obj.location, "invalid variable specialization type",
           "E.module.image");
    auto align = obj.alignment;
    if (align < -1 || align > 4096 ||
        (align > 0 &&
         (!std::has_single_bit(unsigned(align)) || align < type->align())))
      fail(obj.location, "invalid variable specialization alignment",
           "E.module.image");
    if (obj.value.empty() || (!obj.constant && !obj.inline_storage) ||
        !Object::valid_value(type, obj.value))
      fail(obj.location, "invalid variable specialization initializer",
           "E.module.image");
    auto v = ctx.variable(key, type, obj.location, Storage::Global);
    v->declared_alignment.requested = align;
    v->alignment = std::max(align, 0);
    v->constant = obj.constant;
    v->inline_storage = obj.inline_storage;
    v->is_static = !v->inline_storage;
    v->imported = false;
    v->external = false;
    v->thread_storage = obj.thread_storage;
    v->symbol = v->object_symbol(ctx);
    v->image = static_storage(*v);
    v->image->bytes = obj.value;
    if (!obj.addresses.empty())
      Object::restore_fixups(ctx, scope, type, obj.addresses, *v->image,
                             obj.location);
    else if (type->scalar() && const_object(type) &&
             (v->constant || type->integral() || type->k == K::Enum)) {
      v->folded = ctx.literal(obj.location, type->plain,
                              Object::scalar_bits(obj.value));
      v->init = v->folded;
    }
    ctx.globals.emplace(key, v);
  }
}

vector<Record *>
ModuleDeclarations::declare_specializations(Context &ctx,
                                            ModuleScope &scope) const {
  vector<Record *> out;
  out.reserve(specializations.size());
  std::unordered_set<Ty> seen;
  for (auto &spec : specializations) {
    auto *primary = find_type_template(ctx, scope, spec.primary);
    if (!primary || !primary->record ||
        primary->params.size() != spec.arguments.size())
      fail(spec.location,
           "unknown primary class template for specialization in module "
           "interface",
           "E.module.image");
    auto values = Type::intern_arguments(ctx, scope, *primary, spec.arguments,
                                         spec.location);
    auto formed =
        TemplateMatch::apply_type(ctx, *primary, values, spec.location);
    if (!formed)
      fail(spec.location, formed.error().what(), "E.module.image");
    Ty type = *formed;
    if (!seen.insert(type).second || !type->object())
      fail(spec.location,
           "duplicate explicit specialization in module interface",
           "E.module.image");
    if (type->record->is_union != spec.body.is_union)
      fail(spec.location, "class key does not match the primary template",
           "E.module.image");
    auto &info = ctx.instances.at(type);
    if (info.explicit_class)
      fail(spec.location,
           "duplicate explicit specialization in module interface",
           "E.module.image");
    auto &def =
        declare_specialization(ctx, type, spec.location, !spec.body.complete);
    def.exported = spec.body.exported;
    if (def.exported)
      scope.publish_template(ctx, def.name, def);
    auto &r = *type->record;
    r.loc = spec.body.location;
    r.is_class = spec.body.is_class;
    r.is_union = spec.body.is_union;
    r.is_final = spec.body.is_final;
    r.declared_alignment.requested = spec.body.alignment;
    if (spec.body.complete)
      ctx.pending_classes.erase(type);
    out.push_back(&r);
  }
  return out;
}

Ty ModuleDeclarations::Type::intern(Context &ctx, const ModuleScope &scope,
                                    const Loc &loc, unsigned depth) const {
  if (depth >= 96)
    fail(loc, "deeply nested type in module interface", "E.module.image");
  auto &types = ctx.types;
  if (!types.target.windows_x64() &&
      (unaligned || std::ranges::any_of(layers, &Layer::unaligned)))
    fail(loc, "unexpected __unaligned type in module interface",
         "E.module.image");
  Ty target;
  if (specialization) {
    auto def = find_type_template(ctx, scope, base);
    if (!def || !def->record || def->params.size() != arguments.size())
      fail(loc, "unknown class template specialization in module interface",
           "E.module.image");
    auto values = intern_arguments(ctx, scope, *def, arguments, loc, depth);
    auto formed = TemplateMatch::apply_type(ctx, *def, values, loc);
    if (!formed)
      fail(loc, formed.error().what(), "E.module.image");
    target = *formed;
  } else if (is_function) {
    if (!fn_result || constant || vol || unaligned ||
        (fn_vector_call && (fn_variadic || !ctx.opt.target.windows_x64())))
      fail(loc, "invalid function type in module interface", "E.module.image");
    auto res = fn_result->intern(ctx, scope, loc, depth + 1);
    if (res->array() || res->k == K::Fn)
      fail(loc, "invalid function return type in module interface",
           "E.module.image");
    Types params;
    params.reserve(fn_params.size());
    for (auto &p : fn_params) {
      auto pt = p.intern(ctx, scope, loc, depth + 1);
      if (pt->k == K::Void || pt->array() || pt->k == K::Fn)
        fail(loc, "invalid function parameter type in module interface",
             "E.module.image");
      params.push_back(pt);
    }
    target = types.function(res, params, fn_variadic, fn_vector_call);
    if (fn_const || fn_volatile || fn_ref != K::Void || fn_noexcept)
      target =
          types.signature(target, fn_const, fn_volatile, fn_ref, fn_noexcept);
  } else if (is_enum) {
    auto found = ctx.names.find(scope.prefix + "::" + base);
    if (found == ctx.names.end() || found->second->k != K::Enum ||
        ModuleVisibility::relative(found->second->name) != base)
      fail(loc, "unknown enumeration type in module interface",
           "E.module.image");
    target = found->second;
  } else if (record) {
    auto found = ctx.names.find(scope.prefix + "::" + base);
    if (found == ctx.names.end() || !found->second->object() ||
        ModuleVisibility::relative(found->second->name) != base)
      fail(loc, "unknown class type in module interface", "E.module.image");
    target = found->second;
  } else {
    auto found = types.builtins.find(base);
    if (found == types.builtins.end() || found->second->k > K::Null)
      fail(loc, "invalid fundamental type in module interface",
           "E.module.image");
    target = found->second;
  }
  auto type =
      is_function ? target : types.qualify(target, constant, vol, unaligned);
  for (auto &layer : layers) {
    if (type->ref() || (layer.kind != K::Ptr && layer.kind != K::Member &&
                        (layer.constant || layer.vol || layer.unaligned)))
      fail(loc, "invalid reference layer in module interface",
           "E.module.image");
    if (layer.kind == K::Member) {
      if (type->k == K::Void || type->ref() || layer.member_owner.empty())
        fail(loc, "invalid member pointer type in module interface",
             "E.module.image");
      auto found = ctx.names.find(scope.prefix + "::" + layer.member_owner);
      if (found == ctx.names.end() || !found->second->object())
        fail(loc, "unknown member pointer owner in module interface",
             "E.module.image");
      type = types.qualify(types.member(found->second->record, type),
                           layer.constant, layer.vol, layer.unaligned);
      continue;
    }
    if (layer.kind == K::Array) {
      if (type->k == K::Fn)
        fail(loc, "array of functions in module interface", "E.module.image");
      try {
        type = types.array(type, layer.count, loc);
      } catch (const Error &e) {
        fail(loc, e.what(), "E.module.image");
      }
      continue;
    }
    auto next = types.indirect(type, layer.kind, loc);
    if (!next)
      fail(loc, "invalid indirect type in module interface", "E.module.image");
    type = types.qualify(*next, layer.constant, layer.vol, layer.unaligned);
  }
  return type;
}

void ModuleDeclarations::capture_enums(const Context &ctx,
                                       const ModuleScope &scope) {
  auto prefix = scope.prefix + "::";
  auto add_enum = [&](const string &name, const Loc &fallback_loc,
                      bool imported) {
    if (!name.starts_with(prefix) || imported)
      return;
    if (enums.contains(name.substr(prefix.size())))
      return;
    auto found = ctx.names.find(name);
    if (found == ctx.names.end())
      return;
    auto t = found->second;
    if (t->k != K::Enum || t->name != name)
      return;
    if (t->unit_local || t->name.contains(".__local."))
      unsupported(fallback_loc, "a local enumeration");
    string enclosing_record;
    Access enum_access = Access::Public;
    if (auto ait = ctx.type_access.find(name); ait != ctx.type_access.end()) {
      auto *enclosing = ait->second.first;
      if (!enclosing || !enclosing->name.starts_with(prefix) ||
          !records.contains(enclosing->name.substr(prefix.size())) ||
          name != enclosing->name + "::" + unqualified(name))
        unsupported(fallback_loc, "a nested enumeration");
      enclosing_record = enclosing->name.substr(prefix.size());
      enum_access = ait->second.second;
    }
    if (!t->elem || !t->elem->plain->integral())
      unsupported(fallback_loc, "an enumeration without an integral base");
    auto location = fallback_loc;
    if (ctx.opt.dialect.year >= 26 && ctx.reflections) {
      if (auto site = ctx.reflections->enum_locations.find(t);
          site != ctx.reflections->enum_locations.end())
        location = site->second.first;
    }
    Enum entry{location,
               t->elem->plain->name,
               ctx.modules->exported_names.contains(name),
               ctx.enumerators.contains(t),
               t->scoped,
               t->fixed_base,
               {},
               std::move(enclosing_record),
               enum_access};
    if (auto id = ctx.type_uuids.find(t); id != ctx.type_uuids.end())
      entry.uuid = id->second;
    if (entry.defined) {
      for (auto *v : ctx.enumerators.at(t)) {
        if (!v->folded)
          unsupported(v->loc, "an enumerator without a constant value");
        entry.enumerators.push_back({v->name, v->loc, v->folded->bits});
      }
    }
    enums.emplace(name.substr(prefix.size()), std::move(entry));
  };
  for (auto &[name, point] : ctx.declarations.types)
    add_enum(name, point.site, point.imported || scope.inherited(point.epoch));
  for (auto &[rname, rentry] : records) {
    auto r = ctx.names.at(prefix + rname)->record;
    for (auto &[full, decl_at] : r->declared_types) {
      (void)decl_at;
      add_enum(full, rentry.location, false);
    }
  }
}

void ModuleDeclarations::restore_enums(Context &ctx, ModuleScope &scope) const {
  for (auto &[name, entry] : enums) {
    auto id = scope.prefix + "::" + name;
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
        ctx.overloads.contains(id) || ctx.generic.contains(id) ||
        ctx.globals.contains(id))
      fail(entry.location, "conflicting enumeration in module interface",
           "E.module.image");
    auto base_it = ctx.types.builtins.find(entry.underlying);
    if (base_it == ctx.types.builtins.end() || !base_it->second->integral())
      fail(entry.location, "invalid enumeration base in module interface",
           "E.module.image");
    auto base = base_it->second;
    auto t = ctx.types.add({K::Enum, id, base->size(), base->align()});
    t->elem = base;
    t->scoped = entry.scoped;
    t->fixed_base = entry.fixed_base;
    ctx.names.emplace(id, t);
    if (!entry.uuid.empty()) {
      if (!ctx.opt.target.windows_x64() || !ctx.opt.ms_extensions)
        fail(entry.location, "enum UUID requires Windows extensions",
             "E.module.image");
      ctx.type_uuids.emplace(t, entry.uuid);
    }
    ctx.declarations.bind(ctx.declarations.types, id, entry.location);
    Record *enclosing = nullptr;
    if (!entry.enclosing_record.empty()) {
      auto eit = ctx.names.find(scope.prefix + "::" + entry.enclosing_record);
      if (scope_of(name) != entry.enclosing_record || eit == ctx.names.end() ||
          !eit->second->object())
        fail(entry.location,
             "unknown enclosing record for enumeration in module interface",
             "E.module.image");
      enclosing = eit->second->record;
      ctx.type_access[id] = {enclosing, entry.access};
      enclosing->declared_types.try_emplace(id, ++enclosing->declaration_count);
    }
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).enum_locations.try_emplace(t, entry.location, nullptr);
    if (entry.exported && !enclosing)
      scope.publish_type(ctx, id, t);
    if (entry.defined) {
      auto &members = ctx.enumerators[t];
      for (auto &e : entry.enumerators) {
        auto v = ctx.variable(e.name, t, e.location, Storage::Enumerator);
        v->constant = true;
        v->folded = ctx.literal(e.location, t, e.bits);
        if (!ctx.globals.emplace(id + "::" + e.name, v).second)
          fail(e.location, "duplicate enumerator in module interface",
               "E.module.image");
        members.push_back(v);
        if (!entry.scoped) {
          auto encl_id = enclosing ? enclosing->name + "::" + e.name
                                   : scope.prefix + "::" +
                                         (scope_of(name).empty()
                                              ? e.name
                                              : scope_of(name) + "::" + e.name);
          if (!ctx.globals.emplace(encl_id, v).second)
            fail(e.location, "conflicting enumerator in module interface",
                 "E.module.image");
          if (enclosing)
            ctx.declarations.member_enumerators.emplace(
                encl_id, std::pair{enclosing, entry.access});
          ctx.declarations.bind(ctx.declarations.objects, encl_id, e.location);
          if (entry.exported && !enclosing)
            scope.publish_object(ctx, encl_id, *v);
        }
      }
    }
  }
}

void ModuleDeclarations::restore(Context &ctx, ModuleScope &scope) const {
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  for (auto &[name, space] : spaces) {
    auto id = path(name);
    // Import edges have already introduced their namespaces. A local
    // namespace extension shares the first point with the import.
    auto &index = ctx.declarations;
    if (ctx.namespaces.contains(id) != space.imported)
      fail(space.location, "inconsistent module namespace", "E.module.image");
    if (space.imported) {
      const auto &point = index.spaces.at(id);
      if ((!point.imported && !scope.inherited(point.epoch)) ||
          point.site.file != space.location.file ||
          point.site.line != space.location.line ||
          point.site.column != space.location.column)
        fail(space.location, "inconsistent namespace origin", "E.module.image");
    } else {
      ctx.namespaces.insert(id);
      index.bind(index.spaces, id, space.location);
    }
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(id, space.location);
    if (space.exported) {
      ctx.modules->exported_names.insert(id);
      scope.binding(id).is_namespace = true;
    }
    if (space.is_inline) {
      auto parent = scope_of(id);
      if (parent.empty())
        parent = scope.prefix;
      auto &children = ctx.inline_namespaces[parent];
      if (std::ranges::find(children, id) == children.end())
        children.push_back(id);
      if (space.exported)
        scope.binding(id).is_inline = true;
    }
  }
  for (auto &[name, alias] : namespace_aliases) {
    auto id = path(name);
    auto target_id = path(alias.target);
    if (!ctx.namespaces.contains(target_id))
      fail(alias.location, "unknown namespace alias target in module interface",
           "E.module.image");
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
        ctx.globals.contains(id) || ctx.overloads.contains(id))
      fail(alias.location, "conflicting namespace alias in module interface",
           "E.module.image");
    ctx.namespace_alias[id] = target_id;
    ctx.declarations.bind(ctx.declarations.spaces, id, alias.location);
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(id, alias.location);
    if (alias.exported) {
      ctx.modules->exported_names.insert(id);
      scope.binding(id).namespace_alias = target_id;
    }
  }
  declare_records(ctx, scope);
  restore_enums(ctx, scope);
  auto base = ctx.declarations.epoch;
  auto count = functions.size() + templates.size();
  for (auto &u : using_declarations)
    if (u.order)
      ++count;
  if (count > UINT_MAX - base)
    fail({}, "too many declarations in module interface", "E.module.image");
  ctx.declarations.epoch += unsigned(count);
  for (auto &id : global_names)
    ctx.modules->global_names.insert(path(id));
  for (auto order : global_overloads)
    ctx.modules->global_overloads.insert(base + order);
  restore_templates(ctx, scope, base);
  auto spec_records = declare_specializations(ctx, scope);
  define_records(ctx, scope, spec_records);
  restore_nested_aliases(ctx, scope, spec_records);
  for (auto &entry : templates) {
    auto id = path(entry.name);
    for (auto *def : ctx.generic.at(id)) {
      for (auto &param : def->params) {
        if (!param.type && param.value_type &&
            param.value_type->plain->object()) {
          auto t = param.value_type->plain;
          if (!t->record->complete || !structural(t))
            fail(entry.location,
                 "invalid structural parameter type in module type template",
                 "E.module.image");
        }
      }
    }
  }
  auto type_uses_late_arg = [](auto &&self, const Type &t) -> bool {
    if (t.fn_result && self(self, *t.fn_result))
      return true;
    for (auto &p : t.fn_params)
      if (self(self, p))
        return true;
    for (auto &a : t.arguments)
      if (a.fn_arg || a.ptr_arg || a.ref_arg || a.object_arg ||
          (a.type && self(self, *a.type)))
        return true;
    return false;
  };
  auto sig_uses_late_arg = [&](const Signature &sig) {
    if (type_uses_late_arg(type_uses_late_arg, sig.result))
      return true;
    for (auto &p : sig.parameters)
      if (type_uses_late_arg(type_uses_late_arg, p.type))
        return true;
    return false;
  };
  std::unordered_set<string> symbols;
  vector<std::pair<Record *, Function *>> friend_comparisons;
  auto restore_fn = [&](const Signature &signature) {
    auto &loc = signature.location;
    Function f;
    f.name = path(signature.name);
    f.loc = loc;
    f.result = signature.result.intern(ctx, scope, loc);
    if (f.result->array())
      fail(loc, "array return in module interface", "E.module.image");
    f.defined = signature.defined;
    f.imported = true;
    f.variadic = signature.variadic;
    f.vector_call = signature.vector_call;
    if (f.vector_call && (f.variadic || !ctx.opt.target.windows_x64()))
      fail(loc, "invalid calling convention in module interface",
           "E.module.image");
    f.no_throw = signature.no_throw;
    f.explicit_noexcept = signature.explicit_noexcept;
    f.no_return = signature.no_return;
    f.c_link = signature.c_link;
    f.is_deleted = signature.is_deleted;
    f.deletion_message = signature.deletion_message;
    f.defaulted = signature.is_defaulted;
    if (f.is_deleted)
      f.weak = true;
    for (auto &p : signature.parameters) {
      auto type = p.type.intern(ctx, scope, p.location);
      if (type->k == K::Void || type->array())
        fail(p.location, "invalid parameter in module interface",
             "E.module.image");
      f.params.push_back(
          ctx.variable(p.name, type, p.location, Storage::Parameter));
    }
    FileSet seen_hidden;
    for (const auto &h : signature.hidden_in) {
      if (!seen_hidden.insert(h).second)
        fail(loc, "duplicate hidden friend record in module interface",
             "E.module.image");
      auto it = ctx.names.find(path(h));
      if (it == ctx.names.end() || !it->second->object() ||
          !it->second->record->complete)
        fail(loc, "unknown hidden friend record in module interface",
             "E.module.image");
      f.hidden_in.push_back(it->second->record);
    }
    Record *comparison_owner = nullptr;
    if (signature.is_defaulted) {
      auto uq = unqualified(signature.name);
      bool is_eq = uq == "operator==" && f.result->k == K::Bool;
      bool is_cmp = uq == "operator<=>" && !signature.ordering.empty();
      if ((!is_eq && !is_cmp) || f.params.size() != 2 ||
          f.params[0]->type != f.params[1]->type || f.variadic || f.c_link)
        fail(loc, "invalid defaulted comparison friend in module interface",
             "E.module.image");
      if (is_cmp) {
        if (signature.ordering != "strong_ordering" &&
            signature.ordering != "weak_ordering" &&
            signature.ordering != "partial_ordering")
          fail(loc, "invalid defaulted three-way comparison friend",
               "E.module.image");
        auto ord_it = ctx.names.find("std::" + signature.ordering);
        if (ord_it == ctx.names.end())
          fail(loc, "defaulted three-way comparison needs <compare>",
               "E.compare.header");
        f.result = ord_it->second;
      }
      auto param = f.params[0]->type;
      auto ptype = param->ref() ? param->elem : param;
      if (!ptype->object() || !ptype->record->complete ||
          (param->ref() && (param->k != K::Ref || !ptype->is_const)))
        fail(loc, "invalid defaulted comparison friend in module interface",
             "E.module.image");
      f.constant = true;
      f.weak = true;
      f.defined = true;
      f.imported = f.is_deleted;
      f.inline_decl = !f.is_deleted;
      comparison_owner = ptype->record;
    } else if (signature.return_expr) {
      if (signature.is_defaulted || signature.is_deleted ||
          signature.variadic || signature.c_link || !signature.defined ||
          !(signature.is_constexpr || signature.is_consteval ||
            signature.is_inline))
        fail(loc, "invalid inline function in module interface",
             "E.module.image");
      f.constant = signature.is_constexpr;
      f.immediate = signature.is_consteval;
      f.inline_decl = signature.is_inline || f.constant;
      f.weak = true;
      f.defined = true;
      f.imported = false;
    }
    // The image never chooses an arbitrary linker symbol. Recompute
    // it using the same canonical types and owner as a source declaration.
    if (signature.order)
      f.first_declaration = base + signature.order;
    f.symbol = ctx.mangle(f);
    bool generic_ok =
        !ctx.generic.contains(f.name) ||
        std::ranges::all_of(ctx.generic.at(f.name), [](const Template *e) {
          return !e->record && !e->alias && !e->variable;
        });
    if (!symbols.insert(f.symbol).second || !generic_ok ||
        ctx.namespaces.contains(f.name) || ctx.names.contains(f.name) ||
        ctx.globals.contains(f.name))
      fail(loc, "conflicting module declarations", "E.module.image");
    auto entry = ctx.introduce_function(std::move(f));
    if (signature.order)
      entry->first_declaration = base + signature.order;
    ctx.check_c_name(*entry, entry->defined, loc);
    if (signature.dll_import)
      ctx.dll_linkage(entry->symbol, DllStorage::Import, loc,
                      entry->defined && !entry->inline_decl, false);
    if (comparison_owner && !entry->is_deleted)
      friend_comparisons.emplace_back(comparison_owner, entry);
    if (signature.exported)
      scope.publish_function(ctx, entry->name, *entry);
  };
  for (auto &signature : functions)
    if (!sig_uses_late_arg(signature))
      restore_fn(signature);
  restore_objects(ctx, scope, spec_records);
  restore_var_specializations(ctx, scope);
  for (auto &[name, alias] : aliases) {
    auto id = path(name);
    auto type = alias.target.intern(ctx, scope, alias.location);
    if (alias.target.specialization && alias.target.complete &&
        alias.target.layers.empty() && type->object() &&
        !type->record->complete) {
      try {
        Parser(ctx, {}).complete_class(type, alias.location);
      } catch (const Error &e) {
        fail(alias.location, e.what(), "E.module.image");
      }
    }
    if (ctx.namespaces.contains(id) || ctx.overloads.contains(id) ||
        !ctx.names.emplace(id, type).second)
      fail(alias.location, "conflicting module alias", "E.module.image");
    ctx.declarations.bind(ctx.declarations.types, id, alias.location);
    ctx.modules->type_aliases.insert(id);
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(id, alias.location);
    if (alias.exported)
      scope.publish_type(ctx, id, type);
  }
  for (auto &signature : functions)
    if (sig_uses_late_arg(signature))
      restore_fn(signature);
  restore_friends(ctx, scope, spec_records);
  if (!friend_comparisons.empty()) {
    Parser parser(ctx, {});
    for (auto &[rec, comp] : friend_comparisons) {
      rec->comparisons.push_back(comp);
      try {
        parser.define_comparisons(*rec);
      } catch (const Error &e) {
        fail(comp->loc, e.what(), "E.module.image");
      }
    }
  }
  // Extend a previously restored declaration in place. Call expressions
  // and using-declarations may already refer to this exact Function.
  std::unordered_set<Function *> updated;
  for (auto &change : function_updates) {
    auto invalid = [&] {
      fail(change.location, "invalid partition function redeclaration",
           "E.module.image");
    };
    const auto name = path(change.name);
    Function *entry = nullptr;
    for (auto &[candidate, old] : scope.partition_functions) {
      if (candidate->name != name ||
          old.declaration.file != change.declaration.file ||
          old.declaration.line != change.declaration.line ||
          old.declaration.column != change.declaration.column ||
          candidate->params.size() != change.parameters.size())
        continue;
      bool match = true;
      for (size_t i = 0; i < change.parameters.size(); ++i) {
        auto &p = change.parameters[i];
        if (p.type.intern(ctx, scope, p.location)->plain !=
            candidate->params[i]->type->plain) {
          match = false;
          break;
        }
      }
      if (!match)
        continue;
      if (entry || old.defaults != change.inherited_defaults)
        invalid();
      entry = candidate;
    }
    if (!entry || !updated.insert(entry).second || !entry->imported ||
        entry->weak || entry->inline_decl || entry->is_deleted ||
        entry->defaulted || entry->c_link || entry->ctor || entry->dtor ||
        ctx.dll_imports.contains(entry->symbol) ||
        (change.definition && entry->defined) ||
        (change.publish && (entry->owner || entry->exported)))
      invalid();
    if (change.definition) {
      entry->defined = true;
      entry->loc = change.location;
    }
    Parser parser(ctx, {});
    for (size_t i = 0; i < change.parameters.size(); ++i) {
      auto &p = change.parameters[i];
      auto *parameter = entry->params[i];
      if (parameter->has_initializer() !=
          (i >= change.parameters.size() - change.inherited_defaults))
        invalid();
      if (p.has_default)
        parameter->init =
            restore_default(ctx, parser, scope, parameter->type,
                            p.default_bytes, p.default_expr, p.location);
      if (change.definition) {
        parameter->name = p.name;
        parameter->loc = p.location;
      }
    }
    if (change.publish)
      scope.publish_function(ctx, name, *entry);
  }
  restore_record_initializers(ctx, scope, spec_records);
  for (auto &d : using_directives) {
    auto sp = d.space.empty() ? scope.prefix : path(d.space);
    auto target = path(d.target);
    if (!ctx.namespaces.contains(sp) || !ctx.namespaces.contains(target))
      fail(d.location, "unknown namespace in using-directive",
           "E.module.image");
    auto &uses = ctx.namespace_uses[sp];
    if (std::ranges::find(uses, target) == uses.end()) {
      uses.push_back(target);
      ctx.declarations.bind(ctx.declarations.directives[sp], target,
                            d.location);
    }
  }
  for (auto &ue : using_enums) {
    auto sp = ue.space.empty() ? scope.prefix : path(ue.space);
    auto enum_id = path(ue.enum_name);
    auto it = ctx.names.find(enum_id);
    if (!enums.contains(ue.enum_name)) {
      auto point = ctx.declarations.types.find(enum_id);
      if (point == ctx.declarations.types.end() ||
          !scope.inherited(point->second.epoch))
        fail(ue.location, "unknown partition enumeration in using enum",
             "E.module.image");
    }
    if (it == ctx.names.end() || it->second->k != K::Enum ||
        !ctx.enumerators.contains(it->second->plain))
      fail(ue.location, "unknown enumeration in using enum", "E.module.image");
    for (auto *member : ctx.enumerators.at(it->second->plain)) {
      if (ue.exported &&
          name_linkage(ctx, it->second->plain) != NameLinkage::External)
        fail(ue.location, "invalid linkage in exported using enum",
             "E.module.image");
      auto id = sp + "::" + member->name;
      auto [ins, added] = ctx.globals.emplace(id, member);
      if (!added && ins->second != member)
        fail(ue.location, "conflicting using enum in module interface",
             "E.module.image");
      ctx.declarations.bind(ctx.declarations.objects, id, ue.location);
      if (ctx.opt.dialect.year >= 26) {
        ctx.declarations.using_names.insert(id);
        if (ue.exported)
          scope.binding(id).from_using = true;
      }
      if (ue.exported)
        scope.publish_object(ctx, id, *member);
    }
  }
  auto check_using = [&](const UsingDeclaration &u, const auto &entity) {
    if (u.exported && name_linkage(ctx, entity) != NameLinkage::External)
      fail(u.location, "invalid linkage in exported using-declaration",
           "E.module.image");
  };
  for (auto &u : using_declarations) {
    auto id = path(u.name);
    auto target = path(u.target);
    unsigned selected = 0;
    if (u.partition_declaration) {
      auto occurrence = u.entity;
      for (auto &item : partition_targets(ctx, scope, target, u.kind)) {
        if (!item.at(u.partition_declaration))
          continue;
        if (--occurrence == 0) {
          selected = item.epoch;
          break;
        }
      }
      if (!selected)
        fail(u.location, "unknown partition target in using-declaration",
             "E.module.image");
    } else if (u.entity)
      selected = base + u.entity;
    if (u.kind == "type") {
      auto it = ctx.names.find(target);
      if (it == ctx.names.end())
        fail(u.location, "unknown type in using-declaration", "E.module.image");
      auto [ins, added] = ctx.names.emplace(id, it->second);
      if (!added && ins->second != it->second)
        fail(u.location, "conflicting type using-declaration",
             "E.module.image");
      ctx.declarations.bind(ctx.declarations.types, id, u.location);
      if (ctx.modules->type_aliases.contains(target))
        ctx.modules->type_aliases.insert(id);
      else
        check_using(u, it->second);
      if (u.exported)
        scope.publish_type(ctx, id, it->second);
    } else if (u.kind == "object") {
      auto it = ctx.globals.find(target);
      if (it == ctx.globals.end() || it->second->storage != Storage::Global)
        fail(u.location, "unknown object in using-declaration",
             "E.module.image");
      auto [ins, added] = ctx.globals.emplace(id, it->second);
      if (!added && ins->second != it->second)
        fail(u.location, "conflicting object using-declaration",
             "E.module.image");
      ctx.declarations.bind(ctx.declarations.objects, id, u.location);
      check_using(u, *it->second);
      if (u.exported)
        scope.publish_object(ctx, id, *it->second);
    } else if (u.kind == "enumerator") {
      auto it = ctx.globals.find(target);
      if (it == ctx.globals.end() || it->second->storage != Storage::Enumerator)
        fail(u.location, "unknown enumerator in using-declaration",
             "E.module.image");
      auto [ins, added] = ctx.globals.emplace(id, it->second);
      if (!added && ins->second != it->second)
        fail(u.location, "conflicting enumerator using-declaration",
             "E.module.image");
      ctx.declarations.bind(ctx.declarations.objects, id, u.location);
      check_using(u, it->second->type->plain);
      if (u.exported)
        scope.publish_object(ctx, id, *it->second);
    } else if (u.kind == "function") {
      auto it = ctx.overloads.find(target);
      if (it == ctx.overloads.end() || it->second.empty())
        fail(u.location, "unknown function in using-declaration",
             "E.module.image");
      auto &source = it->second;
      auto &dest = ctx.overloads[id];
      bool found = false;
      for (auto *f : source) {
        if (selected && f->first_declaration != selected)
          continue;
        found = true;
        if (std::ranges::find(dest, f) == dest.end()) {
          dest.push_back(f);
          ctx.declarations.introduce(id, f->first_declaration, u.location,
                                     u.order ? base + u.order : 0);
        }
        check_using(u, *f);
        if (u.exported)
          scope.publish_function(ctx, id, *f);
      }
      if (!found)
        fail(u.location, "unknown function in using-declaration",
             "E.module.image");
    } else if (u.kind == "template") {
      auto it = ctx.generic.find(target);
      if (it == ctx.generic.end() || it->second.empty())
        fail(u.location, "unknown template in using-declaration",
             "E.module.image");
      auto &source = it->second;
      auto &dest = ctx.generic[id];
      bool found = false;
      for (auto *def : source) {
        if (selected && def->first_declaration != selected)
          continue;
        found = true;
        if (std::ranges::find(dest, def) == dest.end()) {
          dest.push_back(def);
          ctx.declarations.introduce(id, def->first_declaration, u.location,
                                     u.order ? base + u.order : 0);
        }
        check_using(u, *def);
        if (u.exported)
          scope.publish_template(ctx, id, *def);
      }
      if (!found)
        fail(u.location, "unknown template in using-declaration",
             "E.module.image");
    } else {
      fail(u.location, "invalid using-declaration kind in module interface",
           "E.module.image");
    }
    if (ctx.opt.dialect.year >= 26) {
      ctx.declarations.using_names.insert(id);
      if (u.exported)
        scope.binding(id).from_using = true;
    }
  }
}
} // namespace cf::front
