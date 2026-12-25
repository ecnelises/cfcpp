#include "front/dependent.hpp"
#include "front/layout.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
std::shared_ptr<const DependentClass>
DependentClass::parse(Context &ctx, const Template &def) {
  auto body = std::span(def.body);
  if (def.forward || def.partial || def.owner || def.params.empty() ||
      body.size() < 5 || !body.back().is(";") ||
      !body[body.size() - 2].is("}") ||
      !(body[0].is("struct") || body[0].is("class") || body[0].is("union")) ||
      !body[1].is(unqualified(def.name)) ||
      std::ranges::any_of(def.params, [](const auto &param) {
        return param.pack || param.template_params ||
               (!param.type && !DependentValue::supported(param));
      }))
    return {};
  auto result = std::make_shared<DependentClass>();
  result->loc = body.front().loc;
  result->is_class = body[0].is("class");
  result->is_union = body[0].is("union");
  result->is_final = body[2].is("final");
  auto open = result->is_final ? 3u : 2u;
  if (!body[open].is("{"))
    return {};
  auto members = body.subspan(open + 1, body.size() - open - 3);
  bool accessible = !result->is_class;
  size_t initialized_fields = 0;
  FileSet local{body[1].text};
  vector<string> earlier_fields;
  while (!members.empty()) {
    if (members.front().is(";")) {
      members = members.subspan(1);
      continue;
    }
    if (members.size() >= 2 && members.front().is("public") &&
        members[1].is(":")) {
      accessible = true;
      members = members.subspan(2);
      continue;
    }
    if (!accessible)
      return {};
    bool mut = members.front().is("mutable");
    if (mut)
      members = members.subspan(1);
    auto end = std::ranges::find(members, ";", &Token::text);
    if (end == members.end() || end - members.begin() < 2)
      return {};
    auto init = std::find_if(members.begin(), end, [](auto &word) {
      return word.is("=") || word.is("{");
    });
    // A single identifier directly precedes the array suffix, default
    // member initializer, or semicolon. Leave other forms to the full grammar.
    auto bracket = std::find_if(members.begin(), init,
                                [](auto &word) { return word.is("["); });
    if (bracket == members.begin())
      return {};
    auto &name = *(bracket - 1);
    if (!name.id() || keyword(name.text) ||
        std::ranges::find(def.params, name.text, &TemplateParam::name) !=
            def.params.end())
      return {};
    Tokens type(members.begin(), bracket - 1);
    type.insert(type.end(), bracket, init);
    // An injected class name or an earlier field can hide a namespace
    // binding. The class-scope parser handles those forms.
    if (std::ranges::any_of(type, [&](auto &word) {
          return word.id() && local.contains(word.text);
        }))
      return {};
    auto pattern = DependentType::parse(ctx, def, type);
    if (!pattern)
      return {};
    Field field{name.text, name.loc, mut, std::move(*pattern)};
    if (init != end) {
      if (result->is_union && ++initialized_fields > 1)
        return {};
      bool equal = init->is("=");
      field.init_loc = init->loc;
      auto rest = std::span(&*(init + 1), size_t(end - (init + 1)));
      if (rest.empty())
        return {};
      if (equal && rest.front().is("{")) {
        if (rest.size() == 2 && rest.back().is("}")) {
          field.value_init = true;
          field.brace_init = false;
        } else if (!result->is_union && rest.back().is("}")) {
          field.brace_init = false;
          field.default_value =
              DependentValue::parse(ctx, def, rest, earlier_fields, true);
          if (!field.default_value)
            return {};
        } else
          return {};
      } else if (!equal) {
        if (!rest.back().is("}"))
          return {};
        field.brace_init = true;
        auto inner = rest.first(rest.size() - 1);
        if (inner.empty())
          field.value_init = true;
        else {
          auto allowed_fields =
              result->is_union ? std::span<const string>{} : earlier_fields;
          field.default_value =
              DependentValue::parse(ctx, def, inner, allowed_fields, false);
          if (!field.default_value && !result->is_union) {
            auto braced = std::span(&*init, size_t(end - init));
            field.default_value =
                DependentValue::parse(ctx, def, braced, earlier_fields, true);
          }
          if (!field.default_value)
            return {};
        }
      } else {
        field.brace_init = false;
        field.default_value = DependentValue::parse(
            ctx, def, rest,
            result->is_union ? std::span<const string>{} : earlier_fields);
        if (!field.default_value)
          return {};
      }
    }
    local.insert(name.text);
    if (!result->is_union)
      earlier_fields.push_back(name.text);
    result->fields.push_back(std::move(field));
    members = members.subspan(size_t(end - members.begin()) + 1);
  }
  return result;
}

void Parser::instantiate_fields(const Template &def, Record &record) {
  auto &pattern = *def.class_pattern;
  record.is_class = pattern.is_class;
  record.is_union = pattern.is_union;
  record.is_final = pattern.is_final;
  for (auto &field : pattern.fields) {
    auto type = require_input(field.type.substitute(ctx, def, scopes.back()));
    auto &loc = field.loc;
    if (field.mutable_field)
      check_mutable(type, loc);
    if (type->k == K::Void)
      diagnostic(loc, "object cannot have type void");
    complete_class(type, loc);
    if (type->object() && type->record->abstract)
      diagnostic(loc, "object of abstract class type '" + type->name + "'",
                 "E.class.abstract");
    if (type->incomplete())
      diagnostic(loc, "incomplete object type '" + type->name + "'");
    auto v = ctx.variable(field.name, type, loc, Storage::Field);
    v->owner = &record;
    v->declared_at = ++record.declaration_count;
    v->mutable_field = field.mutable_field;
    if (field.has_initializer()) {
      v->pending_default = true;
      ctx.dependent_defaults.emplace(
          v, Context::DependentDefault{
                 &def, scopes.back(), &record, field.init_loc, field.value_init,
                 field.brace_init, field.default_value, template_depth});
    }
    add_field(record, *v);
  }
  record.size = int(align_up(std::max(1, record.size), record.align));
  record.complete = true;
  observe_layout(ctx, record, "definition");
  complete_special_members(record);
}
} // namespace cf::front
