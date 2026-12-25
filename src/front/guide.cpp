#include "front/guide.hpp"
#include "front/match.hpp"
#include <algorithm>
#include <unordered_set>

namespace cf::front {
namespace {
// [temp.local], [over.match.class.deduct] The fictional function is
// formed in namespace scope. Spell out the current specialization when
// the injected class name denotes a type in its parameter list.
Tokens injected_type(const Template &def, const string &name, const Loc &loc) {
  Tokens result{{Kind::Id, name, loc}, {Kind::Punct, "<", loc}};
  for (auto &p : def.params) {
    if (result.size() > 2)
      result.push_back({Kind::Punct, ",", loc});
    result.push_back({Kind::Id, p.name, loc});
    if (p.pack)
      result.push_back({Kind::Punct, "...", loc});
  }
  result.push_back({Kind::Punct, ">", loc});
  return result;
}
void expand_injected(Tokens &tokens, const Tokens &type) {
  auto &name = type.front().text;
  Tokens result;
  size_t start = 0;
  for (size_t i = 0; i < tokens.size(); ++i) {
    if (!tokens[i].is(name) ||
        (i + 1 < tokens.size() && tokens[i + 1].is("<")) ||
        (i && (tokens[i - 1].is("::") || tokens[i - 1].is(".") ||
               tokens[i - 1].is("->"))))
      continue;
    result.insert(result.end(), tokens.begin() + start, tokens.begin() + i);
    result.insert(result.end(), type.begin(), type.end());
    start = i + 1;
  }
  if (start) {
    result.insert(result.end(), tokens.begin() + start, tokens.end());
    tokens = std::move(result);
  }
}

size_t find_array_bracket(const Tokens &form) {
  int paren = 0, angle = 0;
  for (size_t i = 0; i < form.size(); ++i) {
    if (form[i].is("("))
      ++paren;
    else if (form[i].is(")") && paren > 0)
      --paren;
    else if (form[i].is("<"))
      ++angle;
    else if (form[i].is(">") && angle > 0)
      --angle;
    else if (form[i].is(">>") && angle > 0)
      angle = angle >= 2 ? angle - 2 : 0;
    else if (form[i].is("[") && paren == 0 && angle == 0)
      return i;
  }
  return form.size();
}

Tokens strip_member_name(Tokens prefix) {
  if (prefix.size() >= 2 && prefix.back().id() &&
      !keyword(prefix.back().text) && !prefix[prefix.size() - 2].is("::"))
    prefix.pop_back();
  return prefix;
}

size_t parse_small_array_bound(const Tokens &form, size_t bracket) {
  if (bracket + 3 != form.size() || !form[bracket + 2].is("]") ||
      form[bracket + 1].kind != Kind::Number)
    return 0;
  auto text = string_view(form[bracket + 1].text);
  size_t value = 0;
  size_t i = 0;
  while (i < text.size() && (text[i] >= '0' && text[i] <= '9')) {
    value = value * 10 + size_t(text[i] - '0');
    if (value > 16)
      return 0;
    ++i;
  }
  if (i == 0 || value == 0)
    return 0;
  for (; i < text.size(); ++i) {
    char ch = text[i];
    if (ch != 'u' && ch != 'U' && ch != 'l' && ch != 'L')
      return 0;
  }
  return value;
}

Tokens rewrite_array_parameter(Tokens form, const Loc &loc) {
  size_t bracket = find_array_bracket(form);
  if (bracket == form.size() || (bracket > 0 && form[bracket - 1].is(")")))
    return form;
  Tokens prefix(form.begin(), form.begin() + bracket);
  prefix = strip_member_name(std::move(prefix));
  if (prefix.empty())
    return form;
  bool has_star = false;
  bool has_const = false;
  int angle = 0, paren = 0;
  for (const auto &t : prefix) {
    if (t.is("<"))
      ++angle;
    else if (t.is(">") && angle > 0)
      --angle;
    else if (t.is(">>") && angle > 0)
      angle = angle >= 2 ? angle - 2 : 0;
    else if (t.is("("))
      ++paren;
    else if (t.is(")") && paren > 0)
      --paren;
    else if (angle == 0 && paren == 0) {
      if (t.is("*"))
        has_star = true;
      else if (t.is("const"))
        has_const = true;
    }
  }
  if (has_star ? !prefix.back().is("const") : !has_const)
    prefix.push_back({Kind::Id, "const", loc});
  prefix.push_back({Kind::Punct, "(", loc});
  prefix.push_back({Kind::Punct, "&", loc});
  prefix.push_back({Kind::Punct, ")", loc});
  prefix.insert(prefix.end(), form.begin() + bracket, form.end());
  return prefix;
}

Tokens type_to_tokens(Ty type, const Loc &loc) {
  Tokens out;
  if (!type)
    return out;
  if (type->array()) {
    out = type_to_tokens(type->elem, loc);
    out.push_back({Kind::Punct, "[", loc});
    if (type->count > 0)
      out.push_back({Kind::Number, to_string(type->count), loc});
    out.push_back({Kind::Punct, "]", loc});
    return out;
  }
  if (type->ptr()) {
    out = type_to_tokens(type->elem, loc);
    out.push_back({Kind::Punct, "*", loc});
    if (type->is_const)
      out.push_back({Kind::Id, "const", loc});
    if (type->is_volatile)
      out.push_back({Kind::Id, "volatile", loc});
    return out;
  }
  if (type->ref()) {
    out = type_to_tokens(type->elem, loc);
    out.push_back({Kind::Punct, type->k == K::RRef ? "&&" : "&", loc});
    return out;
  }
  if (type->is_const)
    out.push_back({Kind::Id, "const", loc});
  if (type->is_volatile)
    out.push_back({Kind::Id, "volatile", loc});
  auto name = string_view(type->plain->name);
  size_t pos = 0;
  while (pos < name.size()) {
    while (pos < name.size() && name[pos] == ' ')
      ++pos;
    if (pos >= name.size())
      break;
    if (name.substr(pos, 2) == "::") {
      out.push_back({Kind::Punct, "::", loc});
      pos += 2;
      continue;
    }
    size_t start = pos;
    while (pos < name.size() && name[pos] != ' ' && name.substr(pos, 2) != "::")
      ++pos;
    out.push_back({Kind::Id, string(name.substr(start, pos - start)), loc});
  }
  return out;
}

struct AggregateElement {
  Tokens form;
  string field_name;
  bool is_base = false;
  Tokens elem_type;
  size_t fixed_array_count = 0;
};

AggregateElement make_member_element(Tokens form, string name = {}) {
  AggregateElement elem;
  elem.form = std::move(form);
  elem.field_name = std::move(name);
  size_t bracket = find_array_bracket(elem.form);
  if (bracket < elem.form.size() &&
      !(bracket > 0 && elem.form[bracket - 1].is(")"))) {
    size_t count = parse_small_array_bound(elem.form, bracket);
    if (count > 0) {
      elem.elem_type = strip_member_name(
          Tokens(elem.form.begin(), elem.form.begin() + bracket));
      elem.fixed_array_count = count;
    }
  }
  return elem;
}

struct ScannedClass {
  bool is_class = false;
  bool aggregate_bases = true;
  bool aggregate_members = true;
  bool has_ctor = false;
  vector<Tokens> bases;
  vector<AggregateElement> members;
};

bool is_instance_of_template(const Context &ctx, Expr arg,
                             const Template &primary) {
  if (!arg || !arg->type || !arg->type->object())
    return false;
  auto it = ctx.instances.find(arg->type->plain);
  return it != ctx.instances.end() && it->second.name == primary.name;
}

bool is_same_or_derived_from(Expr arg, Ty base_type) {
  if (!arg || !arg->type || !arg->type->object() || !base_type ||
      !base_type->object())
    return false;
  if (arg->type->plain == base_type->plain)
    return true;
  return arg->type->record->offset_to(base_type->record, false) >= 0;
}

bool flatten_record_elements(const Record &record, const Loc &loc,
                             vector<AggregateElement> &out,
                             unsigned depth = 0) {
  if (depth >= 8 || !record.complete || record.is_union || !record.aggregate())
    return false;
  for (auto field : record.fields) {
    if (field->is_base) {
      if (!flatten_record_elements(*field->type->record, loc, out, depth + 1))
        return false;
    } else {
      out.push_back(
          make_member_element(type_to_tokens(field->type, loc), field->name));
    }
  }
  return true;
}

void append_parameter(Tokens &list, size_t &count, const Tokens &param,
                      const Loc &loc) {
  if (count++)
    list.push_back({Kind::Punct, ",", loc});
  list.insert(list.end(), param.begin(), param.end());
}
} // namespace

vector<DeductionGuide>
DeductionGuide::collect(Parser &use, const Template &target, const Args &args,
                        bool designated, const Loc &loc) {
  vector<DeductionGuide> guides;
  vector<const Template *> path;
  gather(use, target, target, {}, args, designated, false, loc, path, guides);
  return guides;
}

void DeductionGuide::gather(Parser &use, const Template &target,
                            const Template &def,
                            const vector<Tokens> &arguments, const Args &args,
                            bool designated, bool inherited, const Loc &loc,
                            vector<const Template *> &path,
                            vector<DeductionGuide> &out) {
  if (path.size() >= 96 || std::ranges::find(path, &def) != path.end())
    return;
  path.push_back(&def);
  auto &ctx = use.ctx;
  // Compose the arguments along an alias or base-class chain while
  // the names still denote template parameters. Resolve each class name
  // in the scope that supplied its template-id.
  auto follow = [&](Tokens type, bool base) {
    Parser p(ctx, std::move(type));
    p.scopes = def.environment;
    p.ns = def.scope;
    p.owner = def.owner;
    p.take("typename");
    string id = p.take("::") ? "::" : "";
    while (p.peek().id()) {
      id += p.pop().text;
      if (!p.take("::"))
        break;
      id += "::";
      p.take("template");
    }
    if (id.empty() || !p.is("<"))
      return;
    auto actual = p.template_args();
    if (!p.done())
      return;
    const Template *next = nullptr;
    for (auto &key : p.paths(id)) {
      if (!ctx.generic.contains(key))
        continue;
      for (auto d : ctx.generic.at(key))
        if (d->alias || (d->record && !d->partial)) {
          next = d;
          break;
        }
      break;
    }
    if (!next)
      return;
    if (&def != &target) {
      Map<Tokens> replacements;
      size_t index = 0;
      for (auto &param : def.params) {
        Tokens value;
        if (param.pack) {
          for (; index < arguments.size(); ++index) {
            if (!value.empty())
              value.push_back({Kind::Punct, ",", loc});
            value.insert(value.end(), arguments[index].begin(),
                         arguments[index].end());
          }
        } else if (index < arguments.size())
          value = arguments[index++];
        else if (!param.fallback.empty()) {
          value = param.fallback;
          substitute(value, replacements);
        } else
          return;
        replacements.emplace(param.name, std::move(value));
      }
      if (index != arguments.size())
        return;
      vector<Tokens> expanded;
      for (auto &part : actual) {
        substitute(part, replacements);
        auto forms = split_arguments(part);
        expanded.insert(expanded.end(), forms.begin(), forms.end());
      }
      actual = std::move(expanded);
    }
    gather(use, target, *next, actual, args, designated, inherited || base, loc,
           path, out);
  };
  if (def.alias) {
    auto eq = std::ranges::find(def.body, "=", &Token::text);
    if (eq != def.body.end() && def.body.back().is(";"))
      follow(Tokens(eq + 1, def.body.end() - 1), false);
    else if (def.alias_type)
      if (auto projected = TemplateMatch::project(*def.alias_type, def))
        follow(std::move(*projected), false);
    path.pop_back();
    return;
  }
  auto name = unqualified(def.name);
  auto injected = injected_type(def, name, loc);
  vector<GuideMember> aliases;
  vector<DeductionGuide> guides;
  for (auto t : ctx.generic.at(def.name))
    if (t->guide)
      guides.push_back({*t, &def});
  bool user_guides = !guides.empty();
  auto implicit = [&](Tokens signature) {
    auto &guide = guides.emplace_back(def, &def);
    guide.pattern.record = false;
    for (auto &p : guide.pattern.params)
      p.class_parameter = true;
    guide.pattern.body = std::move(signature);
    guide.members = aliases;
    guide.injected = injected;
  };

  // The hypothetical C(C) competes with user guides and constructor
  // templates. The usual copy of a specialization can still lose to a
  // more specialized or equally specialized user-declared guide.
  if (args.size() == 1 && !designated) {
    Tokens parameters{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
    parameters.insert(parameters.end(), injected.begin(), injected.end());
    parameters.push_back({Kind::Punct, ")", loc});
    implicit(std::move(parameters));
    guides.back().copy = true;
  }

  // Form implicit candidates from the uninstantiated member declarations.
  // Keep the original parameter spelling for deduction and overload ranking.
  Parser scan(ctx, def.body);
  bool is_class = def.class_pattern ? def.class_pattern->is_class : false;
  bool aggregate_bases = true;
  bool aggregate_members = true;
  vector<Tokens> bases;
  while (!scan.done() && !scan.is("{") && !scan.is(":")) {
    if (scan.is("class"))
      is_class = true;
    else if (scan.is("struct") || scan.is("union"))
      is_class = false;
    scan.pop();
  }
  if (scan.take(":")) {
    auto begin = scan.pos;
    while (!scan.done() && !scan.is("{")) {
      if (scan.is("("))
        scan.group("(", ")");
      else if (scan.is("<"))
        scan.template_args();
      else
        scan.pop();
    }
    bases = split_arguments(
        Tokens(scan.tokens.begin() + begin, scan.tokens.begin() + scan.pos));
    for (auto &base : bases) {
      bool is_public = !is_class;
      for (const auto &t : base) {
        if (t.is("private") || t.is("protected") || t.is("virtual"))
          aggregate_bases = false;
        if (t.is("public"))
          is_public = true;
      }
      if (!is_public)
        aggregate_bases = false;
      std::erase_if(base, [](const Token &t) {
        return t.is("public") || t.is("protected") || t.is("private") ||
               t.is("virtual");
      });
    }
  }
  // A constructor using-declaration excludes aggregate deduction even
  // in C++20, before constructors can also contribute inherited guides.
  bool inherits = false;
  auto inherit = [&](Tokens spelling) {
    if (spelling.size() < 3 || !spelling.back().id() ||
        !spelling[spelling.size() - 2].is("::"))
      return;
    auto id = spelling.back().text;
    spelling.resize(spelling.size() - 2);
    auto class_name = [](const Tokens &type) {
      auto angle = std::ranges::find(type, "<", &Token::text);
      return angle == type.begin() ? string{} : (angle - 1)->text;
    };
    auto name = class_name(spelling);
    auto written = name;
    for (auto &alias : aliases) {
      if (name == alias.name && !alias.constant) {
        spelling = alias.spelling;
        name = class_name(spelling);
        break;
      }
    }
    if (id != written && id != name)
      return;
    // Prefer the written specialization. Several direct bases can
    // share the same class name or even the same primary template.
    // An injected name such as D::B can also denote a unique base.
    const Tokens *chosen = nullptr;
    size_t matches = 0;
    for (auto &base : bases) {
      if (class_name(base) != name)
        continue;
      chosen = &base;
      ++matches;
      if (std::ranges::equal(base, spelling, {}, &Token::text, &Token::text)) {
        matches = 1;
        break;
      }
    }
    if (matches == 1) {
      inherits = true;
      if (ctx.opt.dialect.year >= 23)
        follow(*chosen, true);
    }
  };
  vector<AggregateElement> elements;
  if (!designated) {
    for (auto &base : bases) {
      AggregateElement elem;
      elem.form = base;
      elem.is_base = true;
      elements.push_back(std::move(elem));
    }
  }
  bool current_public = !is_class;
  bool has_ctor = false;
  if (def.class_pattern && def.body.empty()) {
    // A declaration-only class has no body to scan. Project just the
    // parameter forms needed by the fictional function.
    aggregate_bases =
        std::ranges::all_of(def.class_pattern->bases, [](auto &b) {
          return b.access == Access::Public && !b.is_virtual;
        });
    if (aggregate_bases &&
        std::ranges::all_of(
            def.class_pattern->fields,
            [](auto &f) { return f.access == Access::Public; }) &&
        std::ranges::none_of(def.params, &TemplateParam::pack)) {
      vector<AggregateElement> projected;
      bool ok = true;
      if (!designated) {
        for (auto &base : def.class_pattern->bases) {
          auto form = TemplateMatch::project(base.type, def);
          if (!form) {
            ok = false;
            break;
          }
          AggregateElement elem;
          elem.form = std::move(*form);
          elem.is_base = true;
          projected.push_back(std::move(elem));
        }
      }
      if (ok) {
        for (auto &field : def.class_pattern->fields) {
          auto form = TemplateMatch::project(field.type, def, &field);
          if (!form) {
            ok = false;
            break;
          }
          projected.push_back(
              make_member_element(std::move(*form), field.name));
        }
      }
      if (ok)
        elements = std::move(projected);
    }
  } else if (scan.take("{")) {
    while (!scan.done() && !scan.is("}")) {
      if (scan.take(";"))
        continue;
      if (scan.is(":", 1) &&
          (scan.is("public") || scan.is("private") || scan.is("protected"))) {
        current_public = scan.is("public");
        scan.pos += 2;
        continue;
      }
      // Attributes on a data member do not become part of its type in
      // the fictional function's parameter list.
      while (scan.is("[") && scan.is("[", 1))
        scan.group("[", "]");
      auto start = scan.pos;
      bool field = true;
      Template member;
      if (scan.take("template")) {
        field = false;
        member.loc = scan.peek().loc;
        scan.template_parameters(member);
        if (scan.is("requires"))
          scan.add_constraint(member, scan.requires_clause());
      }
      size_t end = start;
      Tokens specifier;
      while (!scan.done() && !scan.is("}") && !scan.is(";")) {
        if (scan.is("static") || scan.is("using") || scan.is("template") ||
            scan.is("friend") || scan.is("typedef"))
          field = false;
        if (scan.is("explicit")) {
          specifier.push_back(scan.pop());
          if (scan.is("(")) {
            auto condition = scan.group("(", ")", true);
            specifier.insert(specifier.end(), condition.begin(),
                             condition.end());
          }
          continue;
        }
        if (scan.is("(")) {
          if (scan.pos > start && scan.tokens[scan.pos - 1].is(name) &&
              (scan.pos == start + 1 || !scan.tokens[scan.pos - 2].is("~"))) {
            has_ctor = true;
            Tokens sig = std::move(specifier);
            sig.push_back(scan.tokens[scan.pos - 1]);
            auto params = scan.group("(", ")", true);
            expand_injected(params, injected);
            size_t offset = sig.size() + 1;
            sig.insert(sig.end(), params.begin(), params.end());
            implicit(std::move(sig));
            if (!aliases.empty()) {
              auto forms =
                  split_arguments(Tokens(params.begin() + 1, params.end() - 1));
              for (auto &form : forms) {
                auto next = offset + form.size() + 1;
                form.erase(parameter_default(form), form.end());
                auto id = parameter_id(form);
                if (id != form.size())
                  guides.back().parameter_names.push_back(offset + id);
                offset = next;
              }
            }
            if (scan.take("noexcept") && scan.is("("))
              scan.group("(", ")");
            if (scan.is("requires"))
              guides.back().pattern.trailing = scan.requires_clause();
            if (!member.params.empty()) {
              // Deduce both parameter lists, but instantiate the class with
              // only its own arguments. Keep the priority of an implicit guide.
              auto &guide = guides.back().pattern;
              guide.constructor = true;
              guide.params.insert(guide.params.end(), member.params.begin(),
                                  member.params.end());
              guides.back().head = std::move(member.constraint);
              auto &out = guide.body;
              out.push_back({Kind::Punct, "->", loc});
              out.insert(out.end(), injected.begin(), injected.end());
              out.push_back({Kind::Punct, ";", loc});
            }
            // A delegation such as C(*it, last) supplies expressions
            // to the chosen constructor. It cannot introduce a guide.
            scan.skip_ctor_initializers();
          } else
            scan.group("(", ")");
          field = false;
          continue;
        }
        if (scan.is("{")) {
          if (!end || end == start)
            end = scan.pos;
          scan.group("{", "}");
          break;
        }
        if (scan.is("=") && end == start)
          end = scan.pos;
        scan.pop();
      }
      if (end == start)
        end = scan.pos;
      auto first = scan.tokens.begin() + start;
      auto last = scan.tokens.begin() + scan.pos;
      if (!bases.empty() && last - first >= 4 && first->is("using") &&
          !first[2].is("=")) {
        for (auto &entry : split_arguments(Tokens(first + 1, last)))
          inherit(entry);
      }
      if (last - first >= 4 && first->is("using") && first[1].id() &&
          first[2].is("="))
        aliases.push_back({first[1].text, Tokens(first + 3, last)});
      if (last - first >= 3 && first->is("typedef") && last[-1].id())
        aliases.push_back({last[-1].text, Tokens(first + 1, last - 1)});
      // A static constant in a nested template-id is a non-deduced
      // expression. Qualify it for matching, then look up its declaration
      // only when this candidate's class parameters have been deduced.
      auto init_pos = scan.tokens.begin() + end;
      if (end > start && end < scan.pos && init_pos[-1].id() &&
          (init_pos->is("=") || init_pos->is("{")) &&
          std::ranges::find(first, init_pos, "static", &Token::text) !=
              init_pos) {
        auto qualified = injected;
        qualified.push_back({Kind::Punct, "::", loc});
        qualified.push_back(init_pos[-1]);
        aliases.push_back({init_pos[-1].text, std::move(qualified), true});
      }
      // [over.match.class.deduct] Each initializer contributes one
      // parameter. Designated initialization can skip earlier members,
      // including members whose types depend on default template arguments.
      if (field && end > start) {
        if (!current_public)
          aggregate_members = false;
        Tokens form(first, init_pos);
        strip_parameter_attributes(form);
        if (!form.empty()) {
          size_t bracket = find_array_bracket(form);
          string field_name;
          if (bracket < form.size() &&
              !(bracket > 0 && form[bracket - 1].is(")"))) {
            if (bracket > 0 && form[bracket - 1].id())
              field_name = form[bracket - 1].text;
          } else if (form.back().id())
            field_name = form.back().text;
          elements.push_back(
              make_member_element(std::move(form), std::move(field_name)));
        }
      }
      scan.take(";");
    }
  }
  if (!has_ctor && aggregate_bases && aggregate_members &&
      ((!user_guides && !inherits) || args.empty())) {
    Tokens fields{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
    size_t supplied_fields = 0;
    for (auto &elem : elements) {
      if (supplied_fields == args.size())
        break;
      if (designated &&
          (elem.is_base || elem.field_name != args[supplied_fields]->text))
        continue;
      Tokens param =
          elem.is_base ? elem.form : rewrite_array_parameter(elem.form, loc);
      append_parameter(fields, supplied_fields, param, loc);
    }
    fields.push_back({Kind::Punct, ")", loc});
    implicit(std::move(fields));
    guides.back().aggregate = true;
    guides.back().members = aliases;

    // [over.match.class.deduct] Brace elision can flatten aggregate bases
    // and fixed-bound array members when flat arguments are supplied.
    if (!designated && !args.empty()) {
      auto scan_aggregate =
          [&](const Template &tdef) -> std::optional<ScannedClass> {
        ScannedClass result;
        if (tdef.class_pattern && tdef.body.empty()) {
          result.is_class = tdef.class_pattern->is_class;
          if (tdef.class_pattern->is_union ||
              std::ranges::any_of(tdef.params, &TemplateParam::pack) ||
              std::ranges::any_of(tdef.class_pattern->bases,
                                  [](auto &b) {
                                    return b.access != Access::Public ||
                                           b.is_virtual;
                                  }) ||
              std::ranges::any_of(tdef.class_pattern->fields, [](auto &f) {
                return f.access != Access::Public;
              }))
            return std::nullopt;
          for (auto &base : tdef.class_pattern->bases) {
            auto form = TemplateMatch::project(base.type, tdef);
            if (!form)
              return std::nullopt;
            result.bases.push_back(std::move(*form));
          }
          for (auto &field : tdef.class_pattern->fields) {
            auto form = TemplateMatch::project(field.type, tdef, &field);
            if (!form)
              return std::nullopt;
            result.members.push_back(
                make_member_element(std::move(*form), field.name));
          }
          return result;
        }
        Parser sub(ctx, tdef.body);
        while (!sub.done() && !sub.is("{") && !sub.is(":")) {
          if (sub.is("union"))
            return std::nullopt;
          if (sub.is("class"))
            result.is_class = true;
          else if (sub.is("struct"))
            result.is_class = false;
          sub.pop();
        }
        if (sub.take(":")) {
          auto begin = sub.pos;
          while (!sub.done() && !sub.is("{")) {
            if (sub.is("("))
              sub.group("(", ")");
            else if (sub.is("<"))
              sub.template_args();
            else
              sub.pop();
          }
          result.bases = split_arguments(
              Tokens(sub.tokens.begin() + begin, sub.tokens.begin() + sub.pos));
          for (auto &base : result.bases) {
            bool is_public = !result.is_class;
            for (const auto &t : base) {
              if (t.is("private") || t.is("protected") || t.is("virtual"))
                result.aggregate_bases = false;
              if (t.is("public"))
                is_public = true;
            }
            if (!is_public)
              result.aggregate_bases = false;
            std::erase_if(base, [](const Token &t) {
              return t.is("public") || t.is("protected") || t.is("private") ||
                     t.is("virtual");
            });
          }
        }
        auto tname = unqualified(tdef.name);
        bool pub = !result.is_class;
        if (sub.take("{")) {
          while (!sub.done() && !sub.is("}")) {
            if (sub.take(";"))
              continue;
            if (sub.is(":", 1) && (sub.is("public") || sub.is("private") ||
                                   sub.is("protected"))) {
              pub = sub.is("public");
              sub.pos += 2;
              continue;
            }
            while (sub.is("[") && sub.is("[", 1))
              sub.group("[", "]");
            auto start = sub.pos;
            bool field = true;
            if (sub.take("template"))
              field = false;
            size_t end = start;
            while (!sub.done() && !sub.is("}") && !sub.is(";")) {
              if (sub.is("static") || sub.is("using") || sub.is("template") ||
                  sub.is("friend") || sub.is("typedef"))
                field = false;
              if (sub.is("(")) {
                if (sub.pos > start && sub.tokens[sub.pos - 1].is(tname) &&
                    (sub.pos == start + 1 ||
                     !sub.tokens[sub.pos - 2].is("~"))) {
                  result.has_ctor = true;
                  sub.group("(", ")");
                  if (sub.take("noexcept") && sub.is("("))
                    sub.group("(", ")");
                  if (sub.is("requires"))
                    sub.requires_clause();
                  sub.skip_ctor_initializers();
                } else
                  sub.group("(", ")");
                field = false;
                continue;
              }
              if (sub.is("{")) {
                if (!end || end == start)
                  end = sub.pos;
                sub.group("{", "}");
                break;
              }
              if (sub.is("=") && end == start)
                end = sub.pos;
              sub.pop();
            }
            if (end == start)
              end = sub.pos;
            if (field && end > start) {
              if (!pub)
                result.aggregate_members = false;
              Tokens form(sub.tokens.begin() + start, sub.tokens.begin() + end);
              strip_parameter_attributes(form);
              if (!form.empty()) {
                string fname = form.back().id() ? form.back().text : string{};
                result.members.push_back(
                    make_member_element(std::move(form), std::move(fname)));
              }
            }
            sub.take(";");
          }
        }
        return result;
      };
      std::unordered_set<const Template *> visited{&def};
      auto flatten_base = [&](auto &&self_fn, const Template &owner_def,
                              const Tokens &base_tokens, Expr arg,
                              vector<AggregateElement> &out,
                              unsigned depth) -> bool {
        if (depth >= 8 || base_tokens.empty())
          return false;
        // Case 1: Primary class template application Base<A1, ...>.
        {
          Parser p(ctx, base_tokens);
          p.scopes = owner_def.environment;
          p.ns = owner_def.scope;
          p.owner = owner_def.owner;
          p.take("typename");
          string id = p.take("::") ? "::" : "";
          while (p.peek().id()) {
            id += p.pop().text;
            if (!p.take("::"))
              break;
            id += "::";
            p.take("template");
          }
          if (!id.empty() && p.is("<")) {
            auto actual = p.template_args();
            if (p.done()) {
              const Template *primary = nullptr;
              for (auto &key : p.paths(id)) {
                auto it = ctx.generic.find(key);
                if (it == ctx.generic.end())
                  continue;
                for (auto d : it->second)
                  if (d->record && !d->partial && !d->forward) {
                    primary = d;
                    break;
                  }
                break;
              }
              if (primary && !visited.contains(primary) &&
                  !is_instance_of_template(ctx, arg, *primary)) {
                bool ok = true;
                Map<Tokens> replacements;
                size_t index = 0;
                for (auto &param : primary->params) {
                  if (param.pack) {
                    ok = false;
                    break;
                  }
                  Tokens value;
                  if (index < actual.size())
                    value = actual[index++];
                  else if (!param.fallback.empty()) {
                    value = param.fallback;
                    substitute(value, replacements);
                  } else {
                    ok = false;
                    break;
                  }
                  replacements.emplace(param.name, std::move(value));
                }
                if (ok && index == actual.size()) {
                  auto scanned = scan_aggregate(*primary);
                  if (scanned && !scanned->has_ctor &&
                      scanned->aggregate_bases && scanned->aggregate_members &&
                      (!scanned->bases.empty() || !scanned->members.empty())) {
                    visited.insert(primary);
                    vector<AggregateElement> expanded;
                    for (auto b : scanned->bases) {
                      substitute(b, replacements);
                      if (!self_fn(self_fn, *primary, b, arg, expanded,
                                   depth + 1)) {
                        AggregateElement elem;
                        elem.form = std::move(b);
                        elem.is_base = true;
                        expanded.push_back(std::move(elem));
                      }
                    }
                    for (auto m : scanned->members) {
                      substitute(m.form, replacements);
                      substitute(m.elem_type, replacements);
                      expanded.push_back(std::move(m));
                    }
                    visited.erase(primary);
                    out.insert(out.end(), expanded.begin(), expanded.end());
                    return true;
                  }
                }
              }
            }
          }
        }
        // Case 2: Non-template complete aggregate class type.
        bool mentions_param =
            std::ranges::any_of(base_tokens, [&](const Token &t) {
              return t.id() && std::ranges::find(owner_def.params, t.text,
                                                 &TemplateParam::name) !=
                                   owner_def.params.end();
            });
        if (!mentions_param) {
          Parser p(ctx, base_tokens);
          p.scopes = owner_def.environment;
          p.ns = owner_def.scope;
          p.owner = owner_def.owner;
          try {
            auto type = p.type_id();
            if (p.done() && type && type->object() && type->record->complete &&
                !type->record->is_union && type->record->aggregate() &&
                !is_same_or_derived_from(arg, type)) {
              vector<AggregateElement> expanded;
              if (flatten_record_elements(*type->record, loc, expanded,
                                          depth + 1) &&
                  !expanded.empty()) {
                out.insert(out.end(), expanded.begin(), expanded.end());
                return true;
              }
            }
          } catch (const Error &) {
          }
        }
        return false;
      };
      Tokens elided{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
      size_t supplied_elided = 0;
      bool changed = false;
      auto emit_elided = [&](auto &&self,
                             const AggregateElement &elem) -> void {
        if (supplied_elided >= args.size())
          return;
        auto arg = args[supplied_elided];
        bool braced = arg && arg->kind == N::Init && !arg->type;
        if (elem.is_base && !braced) {
          vector<AggregateElement> expanded;
          if (flatten_base(flatten_base, def, elem.form, arg, expanded, 0) &&
              !expanded.empty()) {
            changed = true;
            for (auto &sub : expanded) {
              if (supplied_elided >= args.size())
                break;
              self(self, sub);
            }
            return;
          }
        }
        if (!elem.is_base && elem.fixed_array_count > 0 && !braced &&
            (!arg || !arg->type || !arg->type->array())) {
          changed = true;
          size_t count =
              std::min(elem.fixed_array_count, args.size() - supplied_elided);
          for (size_t k = 0; k < count; ++k)
            append_parameter(elided, supplied_elided, elem.elem_type, loc);
          return;
        }
        Tokens param =
            elem.is_base ? elem.form : rewrite_array_parameter(elem.form, loc);
        append_parameter(elided, supplied_elided, param, loc);
      };
      for (auto &elem : elements) {
        if (supplied_elided >= args.size())
          break;
        emit_elided(emit_elided, elem);
      }
      if (changed && supplied_elided == args.size()) {
        elided.push_back({Kind::Punct, ")", loc});
        bool same = std::ranges::equal(elided, guides.back().pattern.body, {},
                                       &Token::text, &Token::text);
        if (!same) {
          implicit(std::move(elided));
          guides.back().aggregate = true;
          guides.back().members = aliases;
        }
      }
    }
  }
  for (auto &guide : guides) {
    for (auto &alias : guide.members)
      expand_injected(alias.spelling, injected);
    if (&def != &target) {
      guide.projection = arguments;
      guide.inherited = inherited;
      guide.transform(use, target, loc);
    }
    out.push_back(std::move(guide));
  }
  path.pop_back();
}
} // namespace cf::front
