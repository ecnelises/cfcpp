#include "front/guide.hpp"
#include "front/match.hpp"
#include <algorithm>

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
  vector<Tokens> bases;
  while (!scan.done() && !scan.is("{") && !scan.is(":"))
    scan.pop();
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
  Tokens fields{{Kind::Id, name, loc}, {Kind::Punct, "(", loc}};
  size_t supplied_fields = 0;
  bool has_ctor = false;
  if (def.class_pattern && def.body.empty()) {
    // A declaration-only class has no body to scan. Project just the
    // parameter forms needed by the fictional function.
    for (auto &field : def.class_pattern->fields) {
      if (supplied_fields == args.size())
        break;
      if (designated && field.name != args[supplied_fields]->text)
        continue;
      auto form = TemplateMatch::project(field.type, def, &field);
      if (!form)
        break;
      if (supplied_fields++)
        fields.push_back({Kind::Punct, ",", loc});
      fields.insert(fields.end(), form->begin(), form->end());
    }
  } else if (scan.take("{")) {
    while (!scan.done() && !scan.is("}")) {
      if (scan.take(";"))
        continue;
      if (scan.is(":", 1) &&
          (scan.is("public") || scan.is("private") || scan.is("protected"))) {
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
      if (field && end > start && supplied_fields < args.size()) {
        Tokens form(first, init_pos);
        strip_parameter_attributes(form);
        if (!form.empty() &&
            (!designated || form.back().is(args[supplied_fields]->text))) {
          ++supplied_fields;
          if (fields.size() > 2)
            fields.push_back({Kind::Punct, ",", loc});
          fields.insert(fields.end(), form.begin(), form.end());
        }
      }
      scan.take(";");
    }
  }
  if (!has_ctor && ((!user_guides && !inherits) || args.empty())) {
    fields.push_back({Kind::Punct, ")", loc});
    implicit(std::move(fields));
    guides.back().aggregate = true;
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
