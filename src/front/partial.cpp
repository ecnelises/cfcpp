#include "front/partial.hpp"
#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
std::partial_ordering order_references(Ty first, Ty second,
                                       bool compare_category) {
  using Order = std::partial_ordering;
  if (!first->ref() || !second->ref())
    return Order::equivalent;
  auto x = first->k, y = second->k;
  if ((x == y || !compare_category) &&
      first->elem->plain == second->elem->plain) {
    auto cv = [](Ty t) { return int(t->is_const) + 2 * int(t->is_volatile); };
    auto p = cv(first->elem), q = cv(second->elem);
    if (p != q && (p & q) == q)
      return Order::less;
    if (p != q && (p & q) == p)
      return Order::greater;
  }
  // An rvalue reference to an object is preferred when both bindings
  // are viable. Binding a function lvalue reverses that preference.
  if (!compare_category || x == y)
    return Order::equivalent;
  if (first->elem->k == K::Fn && second->elem->k == K::Fn)
    std::swap(x, y);
  return x == K::RRef ? Order::greater : Order::less;
}
namespace {
// A type parameter in the transformed template stands for a fresh,
// distinct type. Keep it symbolic throughout [temp.deduct.partial] so
// the outcome is independent of the particular call used to instantiate
// the candidate. cv[0] qualifies the base, subsequent entries qualify
// successive pointer layers.
struct Pattern {
  string name;
  bool parameter = false;
  vector<unsigned> cv{0};
  vector<Pattern> arguments;
  K reference = K::Void;
  bool expansion = false;
  bool nondeduced = false;
  bool operator==(const Pattern &) const = default;
};

// [temp.deduct.type] A decltype operand or dependent qualifier does not
// bind its parameters, but as a transformed argument it has a type of its
// own. Retain the spelling and the parameters it uses for both directions
// of the comparison. Leave cv and declarator layers to read_type.
size_t dependent_type(const TemplateMatch &match, const Tokens &form,
                      size_t start, size_t index, Pattern &type) {
  auto at = [&](size_t i, string_view s) {
    return i < form.size() && form[i].is(s);
  };
  size_t i = start;
  if (at(i, "typename"))
    ++i;
  size_t prefix = start;
  if (at(i, "decltype") || at(i, "__builtin_cfcpp_type")) {
    if (!at(++i, "("))
      return start;
    int level = 1;
    while (++i < form.size() && level)
      level += int(at(i, "(")) - int(at(i, ")"));
    if (level)
      return start;
    prefix = i;
  } else {
    if (at(i, "::"))
      ++i;
    if (i >= form.size() || !form[i].id())
      return start;
    ++i;
  }
  for (;;) {
    if (at(i, "<")) {
      int level = 1;
      while (++i < form.size() && level > 0)
        level += int(at(i, "<")) - int(at(i, ">")) - 2 * int(at(i, ">>"));
      if (level)
        return start;
    }
    if (!at(i, "::"))
      break;
    prefix = i;
    if (at(++i, "template"))
      ++i;
    if (i >= form.size() || !form[i].id())
      return start;
    ++i;
  }
  if (prefix == start)
    return start;
  // The final template arguments in a qualified class template-id
  // participate in deduction when the qualifier is non-dependent.
  if (std::none_of(form.begin() + start, form.begin() + prefix,
                   [&](auto &token) { return match.parameter(token); }))
    return start;
  for (size_t j = start; j < i; ++j) {
    if (auto p = match.parameter(form[j])) {
      auto &part = type.arguments.emplace_back();
      part.parameter = true;
      part.name = p->name;
      if (p->pack)
        part.name += "#" + to_string(index);
      type.name += "$ ";
    } else
      type.name += form[j].text + " ";
  }
  type.nondeduced = true;
  return i;
}

std::optional<Pattern> read_type(const TemplateMatch &match, Tokens form,
                                 size_t index, bool outer, int depth = 0) {
  if (depth > 64 || form.empty())
    return {};
  auto primary = match.expand_alias(form);
  Pattern type;
  for (size_t i = 0; i < form.size(); ++i) {
    auto &token = form[i];
    if (type.name.empty() && !token.is("const") && !token.is("volatile")) {
      auto end = dependent_type(match, form, i, index, type);
      if (end != i) {
        i = end - 1;
        continue;
      }
    }
    if (token.is("const"))
      type.cv.back() |= 1;
    else if (token.is("volatile"))
      type.cv.back() |= 2;
    else if (token.is("*"))
      type.cv.push_back(0);
    else if (token.is("&") || token.is("&&"))
      type.reference = token.is("&") ? K::Ref : K::RRef;
    else if (token.is("...") && outer)
      type.expansion = true;
    else if (token.is("=") && outer)
      break;
    else if (token.is("(") && outer && i + 1 < form.size() &&
             (form[i + 1].is("&") || form[i + 1].is("&&"))) {
      // Treat the element and each bound as independent components.
      // Keep the reference and top-level cv outside the array pattern.
      if (type.name.empty())
        return {};
      K ref = form[++i].is("&") ? K::Ref : K::RRef;
      ++i;
      if (i < form.size() && form[i].id())
        ++i;
      if (i + 1 >= form.size() || !form[i].is(")") || !form[i + 1].is("["))
        return {};
      Pattern array;
      array.name = "[]";
      array.reference = ref;
      array.cv.back() = std::exchange(type.cv.back(), 0);
      array.arguments.push_back(std::move(type));
      while (i + 1 < form.size() && form[i + 1].is("[")) {
        if (i + 3 >= form.size() || !form[i + 3].is("]"))
          return {};
        auto bound = read_type(match, {form[i + 2]}, index, false, depth + 1);
        if (!bound)
          return {};
        array.arguments.push_back(std::move(*bound));
        i += 3;
      }
      type = std::move(array);
    } else if (!outer && form.size() == 1 && token.kind == Kind::Number)
      type.name = token.text;
    else if (token.is("<")) {
      if (type.name.empty() || type.parameter)
        return {};
      if (primary)
        type.name = primary->name;
      Tokens nested;
      int level = 1;
      while (++i < form.size()) {
        auto t = form[i];
        level += int(t.is("<")) - int(t.is(">")) - 2 * int(t.is(">>"));
        if (level < 0)
          return {};
        if (level == 0) {
          if (t.is(">>")) {
            t.text = ">";
            nested.push_back(std::move(t));
          }
          break;
        }
        nested.push_back(std::move(t));
      }
      if (level != 0)
        return {};
      for (auto &arg : split_arguments(nested)) {
        auto item = read_type(match, std::move(arg), index, false, depth + 1);
        if (!item)
          return {};
        type.arguments.push_back(std::move(*item));
      }
    } else if (token.is("::")) {
      if (type.parameter || !type.arguments.empty())
        return {};
      type.name += "::";
    } else if (auto param = match.parameter(token)) {
      if (!type.name.empty() || (!param->type && outer) ||
          param->template_params)
        return {};
      type.parameter = true;
      type.name = token.text;
      if (param->pack)
        type.name += "#" + to_string(index);
    } else if (token.id() && !token.is("decltype") && !token.is("auto")) {
      if (type.name.empty() || type.name.ends_with("::"))
        type.name += token.text;
      else if (keyword(token.text))
        type.name += " " + token.text;
      else if (!outer || (i + 1 < form.size() && !form[i + 1].is("=")))
        return {};
      // Otherwise this is the parameter's declarator-id.
    } else
      return {};
  }
  if (type.name.empty())
    return {};
  return type;
}

struct Signature {
  vector<Pattern> params;
  bool pack = false;
};

std::optional<vector<Tokens>> parameter_forms(const Template &def) {
  auto name = unqualified(def.name);
  auto begin = def.body.begin(), end = def.body.end();
  auto width = 1 + def.conversion_type.size();
  while (begin != end && !(begin->is(name) && size_t(end - begin) > width &&
                           (begin + width)->is("(")))
    ++begin;
  if (begin == end)
    return {};
  begin += width + 1;
  int depth = 1;
  auto last = begin;
  for (; last != end; ++last) {
    depth += int(last->is("(")) - int(last->is(")"));
    if (!depth)
      break;
  }
  if (last == end)
    return {};
  auto forms = split_arguments(Tokens(begin, last));
  for (auto &form : forms)
    strip_parameter_attributes(form);
  return forms;
}

std::optional<Signature> signature(Parser &parser, const Template &def,
                                   size_t count) {
  if (!def.conversion_type.empty()) {
    // [temp.deduct.partial] For conversion function templates it is the
    // conversion-type-id that determines which pattern is more specialized.
    TemplateMatch match{parser, def};
    auto type = read_type(match, def.conversion_type, 0, true);
    if (!type)
      return {};
    return Signature{{std::move(*type)}};
  }
  auto parsed = parameter_forms(def);
  if (!parsed)
    return {};
  auto &forms = *parsed;
  Signature result;
  if (!forms.empty())
    result.pack = std::ranges::any_of(
        forms.back(), [](auto &token) { return token.is("..."); });
  if (!result.pack && count > forms.size())
    return {};
  TemplateMatch match{parser, def};
  for (size_t i = 0; i < count; ++i) {
    auto type = read_type(match, forms[std::min(i, forms.size() - 1)], i, true);
    if (!type)
      return {};
    result.params.push_back(std::move(*type));
  }
  return result;
}

// Deduce parameter from argument. Repeated occurrences in one signature
// must agree. The invented types of a transformed argument are never bound.
bool deduce(const Pattern &parameter, Pattern argument,
            Map<Pattern> &bindings) {
  // Within a template-id a bare type parameter can bind a reference
  // type. An explicitly written reference is matched and stripped, so
  // both occurrences of T in Pair<T &, T> agree on the same binding.
  bool bare = parameter.parameter && parameter.reference == K::Void &&
              parameter.cv.size() == 1 && !parameter.cv.front();
  if (parameter.cv.size() > argument.cv.size() ||
      (!bare && parameter.reference != argument.reference))
    return false;
  if (parameter.reference != K::Void)
    argument.reference = K::Void;
  for (size_t i = parameter.cv.size() - 1; i; --i) {
    if (parameter.cv[i] != argument.cv.back())
      return false;
    argument.cv.pop_back();
  }
  if (parameter.parameter) {
    unsigned required = parameter.cv.front();
    if ((argument.cv.back() & required) != required)
      return false;
    argument.cv.back() &= ~required;
    auto [it, inserted] = bindings.try_emplace(parameter.name, argument);
    return inserted || it->second == argument;
  }
  if (parameter.nondeduced)
    return true;
  if (argument.parameter || parameter.name != argument.name ||
      argument.cv.size() != 1 || argument.cv.front() != parameter.cv.front() ||
      argument.arguments.size() != parameter.arguments.size())
    return false;
  for (size_t i = 0; i < parameter.arguments.size(); ++i)
    if (!deduce(parameter.arguments[i], argument.arguments[i], bindings))
      return false;
  return true;
}

bool accepts(const Signature &parameters, const Signature &arguments) {
  Map<Pattern> bindings;
  for (size_t i = 0; i < parameters.params.size(); ++i) {
    auto p = parameters.params[i], a = arguments.params[i];
    if (a.expansion && !p.expansion)
      return false;
    auto pr = p.reference, ar = a.reference;
    auto pc = p.cv.back(), ac = a.cv.back();
    p.cv.back() = a.cv.back() = 0;
    p.reference = a.reference = K::Void;
    p.expansion = a.expansion = false;
    if (!deduce(p, a, bindings))
      return false;
    if (pr == K::Void || ar == K::Void)
      continue;
    Map<Pattern> reverse;
    if (deduce(a, p, reverse)) {
      if (pr != ar) {
        if (pr == K::Ref)
          return false;
      } else if (pc != ac && (pc & ac) == ac)
        return false;
    }
  }
  // [temp.deduct.partial] Even a parameter used only in a non-deduced
  // context is used. It must have obtained a binding elsewhere.
  auto bound = [&](auto &&visit, const Pattern &p) -> bool {
    if (p.parameter)
      return bindings.contains(p.name);
    for (auto &arg : p.arguments)
      if (!visit(visit, arg))
        return false;
    return true;
  };
  for (auto &p : parameters.params)
    if (!bound(bound, p))
      return false;
  return true;
}

// Establish a one-to-one mapping from the types in the original
// declarations. Partial deduction itself strips references and top-level
// cv-qualifiers, which would conflate a reference with a value parameter.
struct Correspondence {
  const Template &first, &second;
  vector<size_t> position;
  vector<bool> used;
  bool reversed;

  bool same(const Pattern &a, const Pattern &b, bool outer = false) {
    if (a.reference != b.reference || a.cv.size() != b.cv.size() ||
        a.expansion != b.expansion || a.parameter != b.parameter ||
        a.arguments.size() != b.arguments.size())
      return false;
    for (size_t i = 0; i < a.cv.size(); ++i)
      if (!(outer && a.reference == K::Void && i + 1 == a.cv.size()) &&
          a.cv[i] != b.cv[i])
        return false;
    if (a.parameter) {
      auto index = [](const Template &def, const string &name) -> size_t {
        auto id = name.substr(0, name.find('#'));
        return std::ranges::find(def.params, id, &TemplateParam::name) -
               def.params.begin();
      };
      size_t x = index(first, a.name), y = index(second, b.name);
      if (x >= position.size() || y >= used.size() || (!reversed && x != y))
        return false;
      if (position[x] != position.size())
        return position[x] == y;
      if (used[y])
        return false;
      position[x] = y;
      used[y] = true;
      return true;
    }
    if (a.name != b.name)
      return false;
    for (size_t i = 0; i < a.arguments.size(); ++i)
      if (!same(a.arguments[i], b.arguments[i]))
        return false;
    return true;
  }
};
} // namespace

bool constraint_parameters(Parser &parser, const Template &first,
                           const Template &second, vector<size_t> *reorder) {
  size_t n = first.params.size();
  if (n != second.params.size())
    return false;
  auto a = parameter_forms(first), b = parameter_forms(second);
  if (!a || !b || a->size() != b->size())
    return false;
  if (reorder)
    std::ranges::reverse(*b);
  Correspondence mapping{first, second, vector<size_t>(n, n), vector<bool>(n),
                         reorder != nullptr};
  TemplateMatch left{parser, first}, right{parser, second};
  for (size_t i = 0; i < a->size(); ++i) {
    auto x = read_type(left, (*a)[i], 0, true);
    auto y = read_type(right, (*b)[i], 0, true);
    if (x && y) {
      if (!mapping.same(*x, *y, true))
        return false;
    } else {
      // Some declarators cannot yet be represented structurally. For
      // ordinary candidates compare their dependent tokens by position.
      if (reorder)
        return false;
      auto spelling = [](Tokens tokens, const Template &t) {
        tokens.erase(parameter_default(tokens), tokens.end());
        auto id = parameter_id(tokens);
        if (id < tokens.size())
          tokens.erase(tokens.begin() + id);
        for (auto &token : tokens)
          for (size_t j = 0; j < t.params.size(); ++j)
            if (token.text == t.params[j].name)
              token.text = "$" + to_string(j);
        return render(tokens, true);
      };
      if (spelling((*a)[i], first) != spelling((*b)[i], second))
        return false;
    }
  }
  if (!first.conversion_type.empty() || !second.conversion_type.empty()) {
    auto x = read_type(left, first.conversion_type, 0, true);
    auto y = read_type(right, second.conversion_type, 0, true);
    if (!x || !y || !mapping.same(*x, *y))
      return false;
  }
  if (!reorder)
    return equivalent_parameters(first.params, second.params);
  // Every parameter must occur in a deducible position. Consequently
  // these occurrences determine the permutation without searching.
  vector<TemplateParam> permuted;
  for (auto index : mapping.position) {
    if (index == n)
      return false;
    permuted.push_back(second.params[index]);
  }
  if (!equivalent_parameters(first.params, permuted))
    return false;
  *reorder = std::move(mapping.position);
  return true;
}

namespace {
// [temp.spec.partial.order] Compare the template-ids inside the two
// invented parameter types. These arguments retain cv and reference
// qualifiers that would be discarded for a by-value function parameter.
struct Arguments {
  const Template &def;
  bool pack = !def.pattern.empty() && !def.pattern.back().empty() &&
              def.pattern.back().back().is("...");
  size_t fixed = def.pattern.size() - size_t(pack);

  std::optional<Pattern> at(Parser &parser, size_t i) const {
    auto tokens = def.pattern[std::min(i, fixed)];
    if (i >= fixed)
      tokens.pop_back();
    auto type =
        read_type(TemplateMatch{parser, def}, std::move(tokens), i, false);
    if (!type)
      return {};
    auto dependent = [](auto &&visit, const Pattern &p) -> bool {
      if (p.nondeduced)
        return true;
      for (auto &arg : p.arguments)
        if (visit(visit, arg))
          return true;
      return false;
    };
    if (dependent(dependent, *type))
      return {};
    return type;
  }
};

std::optional<bool> accepts(Parser &parser, Arguments p, Arguments a) {
  // [temp.deduct.type] An expansion in A cannot fill a fixed slot in P.
  // An extra expansion in A without a corresponding parameter is ignored.
  if (p.fixed > a.fixed || (!p.pack && p.fixed < a.fixed))
    return false;
  Map<Pattern> bindings;
  auto count = a.fixed + size_t(p.pack && a.pack);
  for (size_t i = 0; i < count; ++i) {
    auto param = p.at(parser, i);
    auto argument = a.at(parser, i);
    if (!param || !argument)
      return {};
    if (!deduce(*param, std::move(*argument), bindings))
      return false;
  }
  return true;
}
} // namespace

std::optional<std::partial_ordering>
order_specializations(Parser &parser, const Template &first,
                      const Template &second) {
  Arguments a{first}, b{second};
  // Missing default arguments would have to be substituted in the
  // primary's environment before the transformed ids are comparable.
  if (!a.pack && !b.pack && a.fixed != b.fixed)
    return {};
  auto left = accepts(parser, b, a), right = accepts(parser, a, b);
  if (!left || !right)
    return {};
  if (*left != *right)
    return *left ? std::partial_ordering::greater : std::partial_ordering::less;
  if (!*left)
    return std::partial_ordering::unordered;
  if (a.pack != b.pack)
    return a.pack ? std::partial_ordering::less
                  : std::partial_ordering::greater;
  return std::partial_ordering::equivalent;
}

std::optional<std::partial_ordering>
order_call_templates(Parser &parser, const Template &first,
                     const Template &second, size_t arguments, bool reverse) {
  auto a = signature(parser, first, arguments);
  auto b = signature(parser, second, arguments);
  if (!a || !b)
    return {};
  if (reverse)
    std::ranges::reverse(b->params);
  bool left = accepts(*b, *a), right = accepts(*a, *b);
  if (!left && !right)
    return std::partial_ordering::unordered;
  if (left != right)
    return left ? std::partial_ordering::greater : std::partial_ordering::less;
  if (a->pack != b->pack)
    return a->pack ? std::partial_ordering::less
                   : std::partial_ordering::greater;
  return std::partial_ordering::equivalent;
}
} // namespace cf::front
