#include "front/dependent.hpp"
#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
namespace {
Json location(Loc loc) {
  loc.site = 0;
  return loc.json();
}
Json object(const Variable &v) {
  auto info = v.json();
  info["location"] = location(v.loc);
  if (v.mutable_field)
    info["mutable"] = true;
  if (v.packing)
    info["packing"] = int(v.packing);
  if (v.storage == Storage::Field && v.declared_alignment.requested > 0)
    info["explicitly_aligned"] = true;
  if (v.storage == Storage::Field && v.has_initializer())
    info["has_default_initializer"] = true;
  return info;
}

// Preserve a declaration's written pattern as token spellings. Constraints,
// return types and non-type defaults need not have concrete types yet.
Json spell(const Tokens &tokens) {
  Json::Array words;
  for (auto &t : tokens)
    words.emplace_back(t.text);
  return words;
}

Json type_pattern(const DependentType &type, const Map<string> &domains);

Json function_parameters(std::span<const DependentParameter> params,
                         const Map<string> &domains) {
  Json::Array rows;
  for (auto &p : params) {
    Json row{{"name", p.name},
             {"location", location(p.loc)},
             {"type", type_pattern(p.type, domains)}};
    if (p.is_object_param)
      row["object"] = true;
    if (!p.expansion.empty())
      row["pack"] = true;
    if (p.default_value)
      row["default"] = p.default_value->json();
    rows.push_back(std::move(row));
  }
  return rows;
}

Json parameters(const vector<TemplateParam> &params, const Map<string> &domains,
                bool semantic) {
  Json::Array result;
  for (auto &p : params) {
    Json param{{"name", p.name},
               {"kind", p.template_kind == TemplateKind::Concept
                            ? "concept-template"
                        : p.template_params ? "template"
                        : p.type            ? "type"
                                            : "value"},
               {"pack", p.pack}};
    if (p.template_params)
      param["parameters"] = parameters(*p.template_params, domains, semantic);
    // A replay interface may re-export a declaration-only dependency.
    if (p.value_pattern && semantic) {
      param["parameter_type"] = type_pattern(*p.value_pattern, domains);
      if (p.value_context)
        param["outer_type"] = true;
    } else if (p.value_type && (semantic || p.declared.empty()))
      param["value_type"] = p.value_type->name;
    else if (!p.declared.empty())
      param["declaration"] = spell(p.declared);
    if (p.default_context)
      param["outer_default"] = true;
    if (p.template_constraint_context)
      param["outer_constraint"] = true;
    if (p.template_constraint_expr &&
        (semantic || p.template_constraint.empty()))
      param["head_constraint"] = p.template_constraint_expr->json();
    else if (!p.template_constraint.empty())
      param["constraint"] = spell(p.template_constraint);
    if (!semantic && !p.fallback.empty())
      param["default"] = spell(p.fallback);
    if (p.default_type)
      param["default_type"] = type_pattern(*p.default_type, domains);
    if (p.default_value)
      param["default_value"] = p.default_value->json();
    result.push_back(std::move(param));
  }
  return result;
}

string module_owner(const Map<string> &domains, const string &name) {
  auto it = domains.find(name.substr(0, name.find("::")));
  return it == domains.end() ? string{} : it->second;
}

// Record the application as written, including arguments discarded by an
// alias. Its target is an entity reference. Following that target's body
// would duplicate declarations and expand the graph unnecessarily.
Json type_pattern(const DependentType &type, const Map<string> &domains) {
  Json result{{"location", location(type.loc)},
              {"const", type.cv.constant},
              {"volatile", type.cv.vol}};
  if (type.cv.unaligned)
    result["unaligned"] = true;
  if (type.deduced()) {
    result["kind"] =
        type.placeholder == DeducedType::Auto ? "auto" : "decltype(auto)";
  } else if (type.self_type) {
    result["kind"] = "self";
  } else if (type.ttp_param) {
    result["kind"] = "template-param";
    result["index"] = int(*type.ttp_param);
    Json::Array arguments;
    for (const auto &arg : type.ttp_args) {
      if (auto t = std::get_if<DependentType>(&arg))
        arguments.push_back(type_pattern(*t, domains));
      else
        arguments.push_back(std::get<ValuePattern>(arg)->json());
    }
    for (size_t i = 0; i < arguments.size(); ++i)
      if (!type.ttp_expansions[i].empty())
        arguments[i]["expand"] = true;
    result["arguments"] = std::move(arguments);
  } else if (type.decltype_expr) {
    result["kind"] = "decltype";
    result["expression"] = type.decltype_expr->json();
  } else if (type.parameter && type.pack_index) {
    result["kind"] = "pack-index";
    result["index"] = int(*type.parameter);
    result["pack_index"] = type.pack_index->json();
  } else if (type.parameter) {
    result["kind"] = "parameter";
    result["index"] = int(*type.parameter);
  } else if (type.fixed && type.fixed->deduction) {
    auto &target = *type.fixed->deduction;
    auto owner = module_owner(domains, target.name);
    result["kind"] = target.kind() == TemplateKind::Concept ? "concept-template"
                                                            : "template";
    result["owner"] = owner;
    result["name"] = owner.empty()
                         ? target.name
                         : target.name.substr(target.name.find("::") + 2);
  } else if (type.fixed) {
    result["kind"] = "type";
    result["name"] = type.fixed->name;
  } else {
    const auto &application = *type.nested;
    auto &pattern = *application.pattern;
    auto owner = module_owner(domains, pattern.name);
    result["kind"] = pattern.record ? "class" : "alias";
    result["owner"] = owner;
    result["name"] = owner.empty()
                         ? pattern.name
                         : pattern.name.substr(pattern.name.find("::") + 2);
    result["declaration"] = location(pattern.loc);
    Json::Array arguments;
    for (const auto &arg : application.arguments) {
      if (auto type = std::get_if<DependentType>(&arg))
        arguments.push_back(type_pattern(*type, domains));
      else
        arguments.push_back(std::get<ValuePattern>(arg)->json());
    }
    for (size_t i = 0; i < application.expansions.size(); ++i)
      if (!application.expansions[i].empty())
        arguments[i]["expand"] = true;
    result["arguments"] = std::move(arguments);
    if (application.arguments.size() < application.arity())
      result["defaults"] =
          int(application.arity() - application.arguments.size());
  }
  if (!type.member_path.empty()) {
    Json::Array members;
    for (const auto &m : type.member_path)
      members.emplace_back(m);
    result["members"] = std::move(members);
  }
  Json::Array layers;
  for (const auto &layer : type.layers) {
    auto kind = layer.kind == K::Array ? "array"
                : layer.kind == K::Ptr ? "pointer"
                : layer.kind == K::Ref ? "lvalue-reference"
                                       : "rvalue-reference";
    layers.emplace_back(Json{{"kind", kind},
                             {"location", location(layer.loc)},
                             {"const", layer.cv.constant},
                             {"volatile", layer.cv.vol}});
    if (layer.cv.unaligned)
      layers.back()["unaligned"] = true;
    if (layer.bound)
      layers.back()["bound"] = layer.bound->json();
  }
  result["layers"] = std::move(layers);
  return result;
}

Json layout(const Record &r, const Loc &forward) {
  Loc loc = r.primary_template ? r.primary_template->loc : r.loc;
  bool complete = r.complete && !forward;
  Json info{{"location", location(forward ? forward : loc)},
            {"complete", complete},
            {"union", r.is_union}};
  if (r.intrin_type)
    info["intrin_type"] = true;
  if (r.novtable)
    info["novtable"] = true;
  if (complete) {
    Json::Array fields;
    for (auto field : r.fields)
      fields.push_back(object(*field));
    info["size"] = r.size;
    info["alignment"] = r.align;
    if (r.packing)
      info["packing"] = int(r.packing);
    if (r.end_packing)
      info["end_packing"] = int(r.end_packing);
    info["fields"] = std::move(fields);
    info["aggregate"] = r.aggregate();
    if (r.is_final)
      info["final"] = true;
  }
  return info;
}
} // namespace

// This index belongs to the module boundary. It contains no Context-local
// pointers, declaration epochs, or ids allocated by the lookup tracer.
Json ModuleGraph::export_index(const PublicNames &names, bool semantic,
                               const Map<string> &domains,
                               const vector<ir::Data> &strings) const {
  auto owner = [&](const string &name) { return module_owner(domains, name); };
  Json::Array visible;
  for (auto &[name, binding] : names) {
    Json item{{"name", name}};
    if (auto t = binding.type) {
      item["type"] = t->name;
      item["type_owner"] = owner(binding.type_domain);
      if (t->k == K::Record)
        item["record"] =
            layout(*t->record, binding.header_class.value_or(Loc{}));
    }
    if (auto v = binding.value) {
      item["variable"] = v->type->name;
      item["object"] = object(*v);
      item["object"]["owner"] = owner(v->name);
      if (semantic) {
        auto &entry = item["object"];
        entry["defined"] = !v->external;
        entry["alignment"] = v->declared_alignment.requested;
        entry["inline"] = v->inline_storage;
        auto value = ModuleDeclarations::Object::representation(*v);
        if (!value.empty()) {
          entry["value"] = hex_bytes(value);
          if (v->image && !v->image->fixups.empty()) {
            Json::Object bindings;
            for (auto &fix : v->image->fixups) {
              Json binding{
                  {"addend", fix.addend}, {"lo", fix.lo}, {"hi", fix.hi}};
              if (auto it =
                      std::ranges::find(strings, fix.symbol, &ir::Data::name);
                  it != strings.end()) {
                binding["string"] = hex_bytes(it->bytes);
                binding["align"] = it->align;
              } else {
                binding["symbol"] = fix.symbol;
              }
              bindings.emplace(to_string(fix.offset), std::move(binding));
            }
            entry["addresses"] = std::move(bindings);
          }
        }
      }
    }
    if (binding.is_namespace)
      item["namespace"] = true;
    if (!binding.namespace_alias.empty())
      item["namespace_alias"] = binding.namespace_alias;
    if (!binding.functions.empty()) {
      Json::Array symbols, signatures;
      for (auto f : binding.functions) {
        symbols.emplace_back(f->symbol);
        Json::Array params;
        for (auto param : f->params)
          params.emplace_back(param->type->name);
        signatures.push_back({{"owner", owner(f->name)},
                              {"location", location(f->loc)},
                              {"result", f->result->name},
                              {"parameters", std::move(params)},
                              {"variadic", f->variadic},
                              {"constexpr", f->constant},
                              {"consteval", f->immediate},
                              {"noexcept", f->no_throw},
                              {"noreturn", f->no_return}});
        if (f->vector_call)
          signatures.back()["vectorcall"] = true;
      }
      item["functions"] = std::move(symbols);
      item["signatures"] = std::move(signatures);
    }
    if (!binding.templates.empty()) {
      Json::Array patterns;
      for (auto t : binding.templates) {
        auto kind = t->alias        ? "alias"
                    : t->record     ? "class"
                    : t->is_concept ? "concept"
                    : t->variable   ? "variable"
                                    : "function";
        Json pattern{{"kind", kind},
                     {"owner", owner(t->name)},
                     {"location", location(t->loc)},
                     {"forward", t->forward},
                     {"parameters", parameters(t->params, domains, semantic)}};
        if (t->partial)
          pattern["partial"] = true;
        if (t->alias_type)
          pattern["target"] = type_pattern(*t->alias_type, domains);
        if (t->var_pattern && (semantic || t->body.empty())) {
          auto &vp = *t->var_pattern;
          Json vrow{{"location", location(vp.loc)},
                    {"inline", vp.is_inline},
                    {"value", vp.value->json()}};
          if (vp.type.plain_auto())
            vrow["deduced"] = true;
          else
            vrow["type"] = type_pattern(vp.type, domains);
          pattern["variable"] = std::move(vrow);
        }
        if (t->func_pattern && (semantic || t->body.empty())) {
          auto &fp = *t->func_pattern;
          Json frow{{"location", location(fp.loc)},
                    {"parameters", function_parameters(fp.params, domains)},
                    {"constexpr", fp.is_constexpr},
                    {"consteval", fp.is_consteval},
                    {"inline", fp.is_inline},
                    {"noexcept", fp.is_noexcept}};
          if (t->forward)
            frow["declaration_only"] = true;
          else if (fp.is_deleted)
            frow["deleted"] = true;
          else
            frow["return_expr"] = fp.return_expr->json();
          if (!fp.deletion_message.empty())
            frow["deletion_message"] = fp.deletion_message;
          if (fp.deduced_result != DeducedType::None)
            frow["deduced_result"] =
                fp.deduced_result == DeducedType::DecltypeAuto
                    ? "decltype(auto)"
                    : "auto";
          else
            frow["result"] = type_pattern(fp.result, domains);
          if (fp.trailing_constraint)
            frow["trailing_constraint"] = fp.trailing_constraint->json();
          if (fp.noexcept_expr)
            frow["noexcept_expr"] = fp.noexcept_expr->json();
          pattern["function"] = std::move(frow);
        }
        if (t->class_pattern && t->forward && (semantic || t->body.empty()))
          pattern["class_key"] = t->class_pattern->is_union   ? "union"
                                 : t->class_pattern->is_class ? "class"
                                                              : "struct";
        else if (t->class_pattern && (semantic || t->body.empty())) {
          auto export_class = [&](auto &&self_ec,
                                  const DependentClass &r) -> Json {
            Json::Array fields;
            for (auto &f : r.fields) {
              Json item{{"name", f.name},
                        {"location", location(f.loc)},
                        {"mutable", f.mutable_field},
                        {"type", type_pattern(f.type, domains)}};
              if (f.access != Access::Public)
                item["access"] =
                    f.access == Access::Private ? "private" : "protected";
              if (f.no_unique_address)
                item["no_unique_address"] = true;
              if (f.bit_width)
                item["bit_width"] = f.bit_width->json();
              if (f.packing)
                item["packing"] = int(f.packing);
              if (f.alignment_expr)
                item["alignment"] = f.alignment_expr->json();
              if (f.default_value)
                item["initializer"] = f.default_value->member_initializer();
              fields.push_back(std::move(item));
            }
            Json rec{{"key", r.is_union   ? "union"
                             : r.is_class ? "class"
                                          : "struct"},
                     {"location", location(r.loc)},
                     {"final", r.is_final},
                     {"fields", std::move(fields)}};
            if (r.packing)
              rec["packing"] = int(r.packing);
            if (r.end_packing)
              rec["end_packing"] = int(r.end_packing);
            if (!r.bases.empty()) {
              Json::Array bases;
              for (auto &b : r.bases) {
                Json brow{{"type", type_pattern(b.type, domains)},
                          {"location", location(b.loc)}};
                if (b.access != Access::Public)
                  brow["access"] =
                      b.access == Access::Private ? "private" : "protected";
                if (b.is_virtual)
                  brow["virtual"] = true;
                bases.push_back(std::move(brow));
              }
              rec["bases"] = std::move(bases);
            }
            if (!r.nested_enums.empty()) {
              Json::Array nes;
              for (auto &ne : r.nested_enums) {
                Json::Array items;
                for (auto &e : ne.enumerators) {
                  Json erow{{"name", e.name}, {"location", location(e.loc)}};
                  if (e.value)
                    erow["value"] = e.value->json();
                  items.push_back(std::move(erow));
                }
                Json nrow{{"name", ne.name},
                          {"location", location(ne.loc)},
                          {"scoped", ne.scoped},
                          {"fixed_base", ne.fixed_base},
                          {"underlying", string(DependentValue::integral_name(
                                             ne.underlying))},
                          {"enumerators", std::move(items)}};
                if (ne.access != Access::Public)
                  nrow["access"] =
                      ne.access == Access::Private ? "private" : "protected";
                nes.push_back(std::move(nrow));
              }
              rec["nested_enums"] = std::move(nes);
            }
            if (!r.aliases.empty()) {
              Json::Array aliases;
              for (auto &a : r.aliases) {
                Json arow{{"name", a.name},
                          {"location", location(a.loc)},
                          {"type", type_pattern(a.type, domains)}};
                if (a.access != Access::Public)
                  arow["access"] =
                      a.access == Access::Private ? "private" : "protected";
                aliases.push_back(std::move(arow));
              }
              rec["aliases"] = std::move(aliases);
            }
            if (!r.statics.empty()) {
              Json::Array statics;
              for (auto &s : r.statics) {
                Json srow{{"name", s.name},
                          {"location", location(s.loc)},
                          {"value", s.value->json()}};
                if (s.type.plain_auto())
                  srow["deduced"] = true;
                else
                  srow["type"] = type_pattern(s.type, domains);
                if (s.shared_auto)
                  srow["shared_auto"] = true;
                if (s.access != Access::Public)
                  srow["access"] =
                      s.access == Access::Private ? "private" : "protected";
                statics.push_back(std::move(srow));
              }
              rec["statics"] = std::move(statics);
            }
            if (!r.static_asserts.empty()) {
              Json::Array sas;
              for (auto &sa : r.static_asserts) {
                Json sarow{{"location", location(sa.loc)},
                           {"condition", sa.condition->json()}};
                if (!sa.message.empty())
                  sarow["message"] = sa.message;
                sas.push_back(std::move(sarow));
              }
              rec["static_asserts"] = std::move(sas);
            }
            if (!r.using_enums.empty()) {
              Json::Array ues;
              for (auto &ue : r.using_enums) {
                Json urow{
                    {"enum", string(ModuleVisibility::relative(ue.type->name))},
                    {"location", location(ue.loc)}};
                if (ue.access != Access::Public)
                  urow["access"] =
                      ue.access == Access::Private ? "private" : "protected";
                ues.push_back(std::move(urow));
              }
              rec["using_enums"] = std::move(ues);
            }
            if (!r.member_usings.empty()) {
              Json::Array mus;
              for (auto &mu : r.member_usings) {
                Json mrow{{"base", type_pattern(mu.base, domains)},
                          {"name", mu.name},
                          {"location", location(mu.loc)}};
                if (mu.kind == MemberUsingKind::Constructor)
                  mrow["constructor"] = true;
                if (mu.kind == MemberUsingKind::Type)
                  mrow["typename"] = true;
                if (mu.access != Access::Public)
                  mrow["access"] =
                      mu.access == Access::Private ? "private" : "protected";
                mus.push_back(std::move(mrow));
              }
              rec["member_usings"] = std::move(mus);
            }
            if (!r.defaulted_eqs.empty()) {
              Json::Array eqs;
              for (auto &eq : r.defaulted_eqs) {
                Json eqrow{{"location", location(eq.loc)},
                           {"friend", eq.is_friend},
                           {"by_value", eq.by_value},
                           {"noexcept", eq.is_noexcept}};
                if (eq.is_spaceship)
                  eqrow["spaceship"] = true;
                if (!eq.ordering.empty())
                  eqrow["ordering"] = eq.ordering;
                if (eq.noexcept_expr)
                  eqrow["noexcept_expr"] = eq.noexcept_expr->json();
                if (eq.constraint_expr)
                  eqrow["constraint_expr"] = eq.constraint_expr->json();
                if (eq.access != Access::Public)
                  eqrow["access"] =
                      eq.access == Access::Private ? "private" : "protected";
                eqs.push_back(std::move(eqrow));
              }
              rec["defaulted_eqs"] = std::move(eqs);
            }
            if (!r.ctors.empty()) {
              Json::Array cs;
              for (auto &c : r.ctors) {
                Json::Array inits;
                for (auto &ci : c.inits) {
                  Json::Array args;
                  for (auto &a : ci.args)
                    args.push_back(a->json());
                  Json irow{{"location", location(ci.loc)},
                            {"value_init", ci.value_init},
                            {"arguments", std::move(args)}};
                  if (ci.delegating)
                    irow["delegating"] = true;
                  else if (ci.base_index)
                    irow["base_index"] = int(*ci.base_index);
                  else
                    irow["target"] = ci.target;
                  inits.push_back(std::move(irow));
                }
                Json crow{
                    {"location", location(c.loc)},
                    {"parameters", function_parameters(c.params, domains)},
                    {"initializers", std::move(inits)},
                    {"explicit", c.is_explicit},
                    {"constexpr", c.is_constexpr},
                    {"consteval", c.is_consteval},
                    {"noexcept", c.is_noexcept},
                    {"defaulted", c.is_defaulted},
                    {"deleted", c.is_deleted},
                    {"copy", c.is_copy},
                    {"move", c.is_move}};
                if (c.body)
                  crow["body"] = c.body->json();
                if (!c.deletion_message.empty())
                  crow["deletion_message"] = c.deletion_message;
                if (c.explicit_expr)
                  crow["explicit_expr"] = c.explicit_expr->json();
                if (c.noexcept_expr)
                  crow["noexcept_expr"] = c.noexcept_expr->json();
                if (c.constraint_expr)
                  crow["constraint_expr"] = c.constraint_expr->json();
                if (c.access != Access::Public)
                  crow["access"] =
                      c.access == Access::Private ? "private" : "protected";
                cs.push_back(std::move(crow));
              }
              rec["constructors"] = std::move(cs);
            }
            if (!r.assigns.empty()) {
              Json::Array as;
              for (auto &a : r.assigns) {
                Json arow{
                    {"location", location(a.loc)}, {"move", a.is_move},
                    {"constexpr", a.is_constexpr}, {"noexcept", a.is_noexcept},
                    {"defaulted", a.is_defaulted}, {"deleted", a.is_deleted}};
                if (a.noexcept_expr)
                  arow["noexcept_expr"] = a.noexcept_expr->json();
                if (!a.deletion_message.empty())
                  arow["deletion_message"] = a.deletion_message;
                if (a.constraint_expr)
                  arow["constraint_expr"] = a.constraint_expr->json();
                if (a.access != Access::Public)
                  arow["access"] =
                      a.access == Access::Private ? "private" : "protected";
                as.push_back(std::move(arow));
              }
              rec["assignments"] = std::move(as);
            }
            if (!r.dtors.empty()) {
              Json::Array ds;
              for (auto &d : r.dtors) {
                Json drow{{"location", location(d.loc)},
                          {"constexpr", d.is_constexpr},
                          {"noexcept", d.is_noexcept},
                          {"defaulted", d.is_defaulted},
                          {"deleted", d.is_deleted}};
                if (d.noexcept_expr)
                  drow["noexcept_expr"] = d.noexcept_expr->json();
                if (d.constraint_expr)
                  drow["constraint_expr"] = d.constraint_expr->json();
                if (d.body)
                  drow["body"] = d.body->json();
                if (!d.deletion_message.empty())
                  drow["deletion_message"] = d.deletion_message;
                if (d.access != Access::Public)
                  drow["access"] =
                      d.access == Access::Private ? "private" : "protected";
                ds.push_back(std::move(drow));
              }
              rec["destructors"] = std::move(ds);
            }
            if (!r.methods.empty()) {
              Json::Array ms;
              for (auto &m : r.methods) {
                Json mrow{
                    {"name", m.name},
                    {"location", location(m.loc)},
                    {"parameters", function_parameters(m.params, domains)},
                    {"static", m.is_static},
                    {"const", m.is_const},
                    {"constexpr", m.is_constexpr},
                    {"consteval", m.is_consteval},
                    {"noexcept", m.is_noexcept}};
                if (m.is_deleted)
                  mrow["deleted"] = true;
                else
                  mrow["return_expr"] = m.return_expr->json();
                if (!m.deletion_message.empty())
                  mrow["deletion_message"] = m.deletion_message;
                if (m.deduced_result != DeducedType::None)
                  mrow["deduced_result"] =
                      m.deduced_result == DeducedType::DecltypeAuto
                          ? "decltype(auto)"
                          : "auto";
                else
                  mrow["result"] = type_pattern(m.result, domains);
                if (m.ref_qualifier != K::Void)
                  mrow["ref"] =
                      m.ref_qualifier == K::RRef ? "rvalue" : "lvalue";
                if (m.is_conversion)
                  mrow["conversion"] = true;
                if (m.is_explicit)
                  mrow["explicit"] = true;
                if (m.explicit_expr)
                  mrow["explicit_expr"] = m.explicit_expr->json();
                if (m.noexcept_expr)
                  mrow["noexcept_expr"] = m.noexcept_expr->json();
                if (m.constraint_expr)
                  mrow["constraint_expr"] = m.constraint_expr->json();
                if (m.access != Access::Public)
                  mrow["access"] =
                      m.access == Access::Private ? "private" : "protected";
                ms.push_back(std::move(mrow));
              }
              rec["methods"] = std::move(ms);
            }
            if (!r.member_templates.empty()) {
              Json::Array mts;
              for (auto &mt : r.member_templates) {
                Json mtrow{
                    {"name", mt.name},
                    {"location", location(mt.loc)},
                    {"template_parameters",
                     parameters(mt.template_params, domains, semantic)},
                    {"parameters", function_parameters(mt.params, domains)},
                    {"return_expr", mt.return_expr->json()},
                    {"static", mt.is_static},
                    {"const", mt.is_const},
                    {"constexpr", mt.is_constexpr},
                    {"consteval", mt.is_consteval},
                    {"noexcept", mt.is_noexcept}};
                if (mt.deduced_result != DeducedType::None)
                  mtrow["deduced_result"] =
                      mt.deduced_result == DeducedType::DecltypeAuto
                          ? "decltype(auto)"
                          : "auto";
                else
                  mtrow["result"] = type_pattern(mt.result, domains);
                if (mt.ref_qualifier != K::Void)
                  mtrow["ref"] =
                      mt.ref_qualifier == K::RRef ? "rvalue" : "lvalue";
                if (mt.noexcept_expr)
                  mtrow["noexcept_expr"] = mt.noexcept_expr->json();
                if (mt.constraint_expr)
                  mtrow["constraint_expr"] = mt.constraint_expr->json();
                if (mt.access != Access::Public)
                  mtrow["access"] =
                      mt.access == Access::Private ? "private" : "protected";
                mts.push_back(std::move(mtrow));
              }
              rec["member_templates"] = std::move(mts);
            }
            if (!r.nested_classes.empty()) {
              Json::Array ncs;
              for (auto &nc : r.nested_classes) {
                Json nrow{{"name", nc.name},
                          {"location", location(nc.loc)},
                          {"record", self_ec(self_ec, *nc.pattern)}};
                if (nc.access != Access::Public)
                  nrow["access"] =
                      nc.access == Access::Private ? "private" : "protected";
                ncs.push_back(std::move(nrow));
              }
              rec["nested_classes"] = std::move(ncs);
            }
            return rec;
          };
          pattern["record"] = export_class(export_class, *t->class_pattern);
        }
        if (t->constraint_expr && (semantic || t->constraint.empty()))
          pattern["constraint_expr"] = t->constraint_expr->json();
        else if (!t->constraint.empty())
          pattern["constraint"] = spell(t->constraint);
        if (!t->trailing.empty() &&
            !(t->func_pattern && t->func_pattern->trailing_constraint))
          pattern["trailing"] = spell(t->trailing);
        patterns.push_back(std::move(pattern));
      }
      item["templates"] = int(patterns.size());
      item["patterns"] = std::move(patterns);
    }
    visible.push_back(std::move(item));
  }
  return visible;
}
} // namespace cf::front
