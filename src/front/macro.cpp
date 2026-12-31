#include "front/bit_builtin.hpp"
#include "front/floating_builtin.hpp"
#include "front/pp.hpp"
#include "front/predefined.hpp"
#include "front/string_builtin.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>
#include <array>
#include <deque>
#include <memory>
#include <optional>

namespace cf::front {
namespace {
[[noreturn]] void bad(const Loc &loc, string what) {
  fail(loc, std::move(what), "E.cpp.macro");
}
bool special(string_view s) {
  constexpr string_view names[] = {"__FILE__",
                                   "__LINE__",
                                   "__DATE__",
                                   "__TIME__",
                                   "__COUNTER__",
                                   "__has_include",
                                   "__has_cpp_attribute",
                                   "__has_builtin",
                                   "__has_feature",
                                   "__has_extension"};
  return std::ranges::find(names, s) != std::end(names);
}
// Only advertise public spellings accepted by the frontend.
// Keep identifiers literal as for __has_feature.
bool builtin_expression(string_view name, Target target) {
  if (name == "__builtin_ia32_rdtsc" || name == "__builtin_ia32_rdtscp" ||
      name == "__builtin_readcyclecounter")
    return target.arch == Target::X64;
  constexpr string_view names[] = {"__builtin_addressof",
                                   "__builtin_is_constant_evaluated",
                                   "__builtin_bit_cast",
                                   "__is_pointer_interconvertible_with_class",
                                   "__is_corresponding_member",
                                   "__builtin_frame_address",
                                   "__builtin_launder",
                                   "__builtin_offsetof",
                                   "__builtin_trap",
                                   "__builtin_unreachable"};
  return bit_builtin(name) || string_builtin(name) || floating_builtin(name) ||
         sync_builtin(name) || builtin_type_template(name) ||
         type_intrinsic(name) != IntrinsicForm::None ||
         std::ranges::find(names, name) != std::end(names);
}
// Compatibility with feature probes used by portable C++ headers.
// These C++11/14 facilities are enabled in every supported dialect.
// A direct operand is an identifier, not a macro-expanded expression.
bool language_feature(string_view name) {
  if (name.size() > 4 && name.starts_with("__") && name.ends_with("__"))
    name = name.substr(2, name.size() - 4);
  constexpr string_view features[] = {"cxx_alias_templates",
                                      "cxx_alignas",
                                      "cxx_alignof",
                                      "cxx_attributes",
                                      "cxx_auto_type",
                                      "cxx_binary_literals",
                                      "cxx_constexpr",
                                      "cxx_decltype",
                                      "cxx_decltype_auto",
                                      "cxx_defaulted_functions",
                                      "cxx_delegating_constructors",
                                      "cxx_deleted_functions",
                                      "cxx_exceptions",
                                      "cxx_explicit_conversions",
                                      "cxx_generic_lambdas",
                                      "cxx_inheriting_constructors",
                                      "cxx_inline_namespaces",
                                      "cxx_lambdas",
                                      "cxx_noexcept",
                                      "cxx_nonstatic_member_init",
                                      "cxx_nullptr",
                                      "cxx_override_control",
                                      "cxx_range_for",
                                      "cxx_raw_string_literals",
                                      "cxx_reference_qualified_functions",
                                      "cxx_relaxed_constexpr",
                                      "cxx_return_type_deduction",
                                      "cxx_rtti",
                                      "cxx_rvalue_references",
                                      "cxx_static_assert",
                                      "cxx_strong_enums",
                                      "cxx_thread_local",
                                      "cxx_trailing_return",
                                      "cxx_unicode_literals",
                                      "cxx_user_literals",
                                      "cxx_variable_templates",
                                      "cxx_variadic_templates"};
  return std::ranges::find(features, name) != std::end(features);
}
Tokens fragment(string_view text, const Loc &loc, Dialect d) {
  auto tokens = lex(text, loc.file, d);
  std::erase_if(tokens, [](auto &t) { return t.kind == Kind::Newline; });
  for (auto &t : tokens)
    t.loc = loc;
  return tokens;
}
} // namespace
bool Preprocessor::defined(string_view name) const {
  return macros.contains(string(name)) || special(name) ||
         (name == "__has_embed" && opt.dialect.year >= 26);
}
void Preprocessor::define(const Tokens &line) {
  if (line.empty() || !line[0].id())
    bad(line.empty() ? Loc{} : line.front().loc, "expected a macro name");
  auto &origin = line.front();
  auto &name = origin.text;
  Macro def;
  size_t p = 1;
  auto has = [&](string_view s) { return p < line.size() && line[p].is(s); };
  def.function = has("(") && !line[p].space;
  // A target C implementation can provide reserved feature macros in
  // designated system headers. Never use a presumed #line location.
  if (!name.starts_with("__STDC_") || !system_header())
    check_macro_name(origin, opt.dialect.year, !def.function);
  if (special(name))
    bad(origin.loc, "invalid macro name '" + name + "'");
  if (def.function) {
    ++p;
    if (!has(")")) {
      for (;;) {
        if (has("...")) {
          def.variadic = true;
          ++p;
          break;
        }
        if (p >= line.size() || !line[p].id())
          bad(origin.loc, "expected a macro parameter");
        auto &param = line[p++].text;
        if (std::ranges::find(def.params, param) != def.params.end())
          bad(origin.loc, "duplicate macro parameter '" + param + "'");
        def.params.push_back(param);
        if (!has(","))
          break;
        ++p;
      }
    }
    if (!has(")"))
      bad(origin.loc, "unterminated macro parameter list");
    ++p;
  }
  def.body = Tokens(line.begin() + p, line.end());
  if (!def.body.empty() &&
      (def.body.front().is("##") || def.body.back().is("##")))
    bad(origin.loc, "'##' at edge of replacement list");
  for (size_t i = 0; i < def.body.size(); ++i) {
    auto &token = def.body[i];
    if (token.is("#") && def.function) {
      if (i + 1 == def.body.size() ||
          (!def.body[i + 1].is("__VA_ARGS__") &&
           !def.body[i + 1].is("__VA_OPT__") &&
           std::ranges::find(def.params, def.body[i + 1].text) ==
               def.params.end()))
        bad(token.loc, "'#' must precede a macro parameter");
    }
    if ((token.is("__VA_OPT__") || token.is("__VA_ARGS__")) && !def.variadic)
      bad(token.loc, "variadic syntax outside a variadic macro");
  }
  if (auto it = macros.find(name); it != macros.end()) {
    auto &other = *it->second;
    if (conflicts.contains(name) || !other.compatible(def))
      bad(origin.loc, "conflicting macro redefinition of '" + name + "'");
  }
  auto definition = std::make_shared<Macro>(std::move(def));
  if (!files.empty())
    definitions[name].active.insert(definition);
  macros[name] = std::move(definition);
}
// The disabled-name chain belongs to a token while it is being
// rescanned. A name actually suppressed by [cpp.rescan] stays unavailable
// when the expanded argument is substituted into another replacement.
struct Preprocessor::ScanToken : Token {
  struct Hide {
    string name;
    std::shared_ptr<const Hide> parent;
    int depth;
  };
  std::shared_ptr<const Hide> hide;
  bool unavailable = false;
  ScanToken(Token token) : Token(std::move(token)) {}
};

Preprocessor::Replacement
Preprocessor::substitute(const Token &origin, const Macro &macro,
                         const vector<Replacement> &args, int depth) {
  auto count = macro.params.size();
  if (args.size() < count || (!macro.variadic && args.size() > count))
    bad(origin.loc, "wrong argument count for macro '" + origin.text + "'");
  std::unordered_map<string, Replacement> raw, expanded;
  for (size_t i = 0; i < count; ++i)
    raw.emplace(macro.params[i], args[i]);
  if (macro.variadic) {
    auto &rest = raw["__VA_ARGS__"];
    for (size_t i = count; i < args.size(); ++i) {
      if (i != count)
        rest.push_back(Token{Kind::Punct, ",", origin.loc});
      rest.insert(rest.end(), args[i].begin(), args[i].end());
    }
  }
  auto prescan = [&](const string &name) -> const Replacement & {
    if (!expanded.contains(name)) {
      auto &arg = raw.at(name);
      expanded[name] = rescan({arg.begin(), arg.end()}, depth + 1);
    }
    return expanded.at(name);
  };
  auto &body = macro.body;
  Tokens sequence;
  for (size_t i = 0; i < body.size(); ++i) {
    if (!body[i].is("__VA_OPT__")) {
      sequence.push_back(body[i]);
      continue;
    }
    size_t start = ++i;
    if (i == body.size() || !body[i].is("("))
      bad(origin.loc, "expected '(' after __VA_OPT__");
    int nesting = 1;
    while (++i < body.size()) {
      if (body[i].is("__VA_OPT__"))
        bad(origin.loc, "nested __VA_OPT__");
      if (body[i].is("("))
        ++nesting;
      if (body[i].is(")") && !--nesting)
        break;
    }
    if (nesting)
      bad(origin.loc, "unterminated __VA_OPT__");
    if (prescan("__VA_ARGS__").empty())
      sequence.push_back({Kind::Empty, "", origin.loc});
    else
      sequence.insert(sequence.end(), body.begin() + start + 1,
                      body.begin() + i);
  }
  Replacement result;
  bool paste = false;
  for (size_t i = 0; i < sequence.size(); ++i) {
    Token t = sequence[i];
    t.loc = origin.loc;
    if (opt.sites)
      t.loc.site = opt.sites->expansion(t.loc.site, sequence[i].loc.site);
    if (t.is("##")) {
      paste = true;
      continue;
    }
    Replacement part;
    if (macro.function && t.is("#")) {
      if (++i == sequence.size() || !raw.contains(sequence[i].text))
        bad(origin.loc, "invalid stringification");
      t.kind = Kind::String;
      auto &arg = raw.at(sequence[i].text);
      t.text = string_literal(render(Tokens(arg.begin(), arg.end()), true));
      part.push_back(t);
    } else if (raw.contains(t.text)) {
      bool join =
          paste || (i + 1 < sequence.size() && sequence[i + 1].is("##"));
      part = join ? raw.at(t.text) : prescan(t.text);
      if (part.empty() && join)
        part.push_back(Token{Kind::Empty, "", t.loc});
      if (!part.empty())
        part[0].space = t.space;
    } else
      part.push_back(t);
    if (paste) {
      if (result.empty() || part.empty())
        bad(t.loc, "missing token paste operand");
      auto left = std::move(result.back());
      result.pop_back();
      auto &right = part.front();
      if (right.kind == Kind::Empty)
        right = left;
      else if (left.kind != Kind::Empty) {
        Tokens joined = fragment(left.text + right.text, t.loc, opt.dialect);
        if (joined.size() != 1)
          bad(t.loc, "token paste does not form one preprocessing token");
        right = joined.front();
        right.space = left.space;
      }
      paste = false;
    }
    result.insert(result.end(), part.begin(), part.end());
  }
  if (paste)
    bad(origin.loc, "missing token paste operand");
  std::erase_if(result, [](auto &t) { return t.kind == Kind::Empty; });
  if (!result.empty())
    result[0].space = origin.space;
  return result;
}
Tokens Preprocessor::expand(const Tokens &input, int depth) {
  Tokens out;
  rescan({input.begin(), input.end()}, depth, &out);
  return out;
}

Preprocessor::Replacement Preprocessor::rescan(std::deque<ScanToken> todo,
                                               int depth, Tokens *output) {
  if (depth > 128)
    bad(todo.empty() ? Loc{} : todo.front().loc,
        "macro argument recursion limit exceeded");
  Replacement out;
  bool space = false;
  // [cpp.rescan] Only process pragma operators in the fully replaced
  // sequence. Argument prescan may still be followed by stringizing,
  // repetition or replacement of the parentheses themselves.
  std::optional<Token> directive;
  Tokens operand;
  int nesting = 0;
  auto emit = [&](ScanToken &token) {
    if (!output) {
      out.push_back(std::move(token));
      return;
    }
    if (!directive) {
      if (token.is("_Pragma") || (result.windows_x64 && token.is("__pragma")))
        directive = std::move(token);
      else {
        token.packing = packing;
        output->push_back(std::move(token));
      }
      return;
    }
    if (token.kind == Kind::Newline)
      return;
    if (!nesting) {
      if (!token.is("("))
        bad(directive->loc, "expected '(' after '" + directive->text + "'");
      ++nesting;
      return;
    }
    if (token.is("("))
      ++nesting;
    if (token.is(")") && !--nesting) {
      pragma_operator(*directive, std::move(operand), depth + 1);
      operand.clear();
      space = directive->space;
      directive.reset();
      return;
    }
    operand.push_back(std::move(token));
  };
  while (!todo.empty()) {
    poll(opt.cancel, "preprocess");
    auto t = std::move(todo.front());
    auto hide = std::move(t.hide);
    todo.pop_front();
    t.space |= space;
    space = false;
    if (t.id() && !t.unavailable)
      for (auto h = hide; h; h = h->parent)
        if (h->name == t.text) {
          t.unavailable = true;
          break;
        }
    auto it = macros.find(t.text);
    if (in_embed_query && it != macros.end() &&
        (t.is("prefix") || t.is("suffix") || t.is("limit") || t.is("if_empty")))
      bad(t.loc, "macro '" + t.text + "' in __has_embed");
    bool builtin =
        special(t.text) || (t.is("__has_embed") && opt.dialect.year >= 26);
    if (!t.id() || t.unavailable || (it == macros.end() && !builtin)) {
      emit(t);
      continue;
    }
    if (++expansions > 2000000)
      bad(t.loc, "macro expansion limit exceeded");
    if (builtin && !t.text.starts_with("__has_")) {
      if (t.is("__FILE__")) {
        t.kind = Kind::String;
        t.text = string_literal(t.loc.file);
      } else if (t.is("__DATE__") || t.is("__TIME__")) {
        t.kind = Kind::String;
        auto &value = t.is("__DATE__") ? date : time;
        if (opt.scanning)
          result.queries.push_back(
              {{"kind", t.text}, {"value", value}, {"location", t.loc.json()}});
        t.text = string_literal(value);
      } else {
        t.kind = Kind::Number;
        t.text = to_string(t.is("__LINE__") ? t.loc.line : counter++);
      }
      emit(t);
      continue;
    }
    bool feature = t.is("__has_feature") || t.is("__has_extension") ||
                   t.is("__has_builtin");
    if (builtin && !feature && (!in_condition || in_embed_query))
      bad(t.loc, "'" + t.text + "' outside a conditional inclusion expression");
    vector<Replacement> args;
    if (builtin || it->second->function) {
      auto open = std::find_if(todo.begin(), todo.end(), [](auto &item) {
        return item.kind != Kind::Newline;
      });
      if (open == todo.end() || !open->is("(")) {
        if (builtin)
          bad(t.loc, "expected '(' after '" + t.text + "'");
        emit(t);
        continue;
      }
      auto prefix = std::distance(todo.begin(), open) + 1;
      while (prefix--)
        todo.pop_front();
      Replacement current;
      int n = 0;
      bool closed = false;
      bool newline = false;
      while (!todo.empty()) {
        auto a = std::move(todo.front());
        todo.pop_front();
        if (a.kind == Kind::Newline) {
          newline = true;
          continue;
        }
        a.space |= newline;
        newline = false;
        if (n == 0 && ((!builtin && a.is(",")) || a.is(")"))) {
          if (a.is(",") || !args.empty() || !current.empty() || builtin ||
              !it->second->params.empty())
            args.push_back(std::move(current));
          current.clear();
          if (a.is(")")) {
            // [cpp.rescan] An invocation may start in a replacement
            // list and end in the following source. Only expansions
            // enclosing both ends still disable their macro names.
            while (hide && hide != a.hide)
              hide = hide->parent;
            closed = true;
            break;
          }
          continue;
        }
        if (a.is("("))
          ++n;
        if (a.is(")"))
          --n;
        current.push_back(std::move(a));
      }
      if (!closed)
        bad(t.loc, "unterminated invocation of '" + t.text + "'");
    }
    if (builtin) {
      if (args.size() != 1)
        bad(t.loc, "expected one argument to '" + t.text + "'");
      auto argument = [&](bool expand) {
        auto &raw = args[0];
        if (!expand)
          return Tokens(raw.begin(), raw.end());
        Tokens result;
        rescan({raw.begin(), raw.end()}, depth + 1, &result);
        return result;
      };
      int value = 0;
      if (feature) {
        if (args[0].size() != 1 || !args[0].front().id())
          bad(t.loc, "expected an identifier in " + t.text);
        auto &name = args[0].front().text;
        value = t.is("__has_builtin") ? builtin_expression(name, opt.target)
                                      : language_feature(name);
      } else if (t.is("__has_embed"))
        value = resource(argument(false), t.loc, true, depth + 1);
      else if (t.is("__has_cpp_attribute")) {
        auto tokens = argument(true);
        if (tokens.size() == 1 && tokens[0].id())
          value = attribute_version(tokens[0].text, opt.dialect.year);
        else if (tokens.size() != 3 || !tokens[0].id() || !tokens[1].is("::") ||
                 !tokens[2].id())
          bad(t.loc, "expected an attribute token in __has_cpp_attribute");
        else if (tokens[0].is("cfcpp") && tokens[2].is("literal_max"))
          value = 1;
      } else {
        auto tokens = argument(false);
        if (!tokens.empty() && !tokens[0].is("<") &&
            tokens[0].kind != Kind::String)
          tokens = argument(true);
        auto h = header(tokens, t.loc);
        if (h.count != tokens.size())
          bad(t.loc, "trailing tokens in __has_include");
        value = !find(h).empty();
      }
      if (opt.scanning && (t.is("__has_include") || t.is("__has_embed")))
        result.queries.push_back(
            {{"kind", t.text}, {"value", value}, {"location", t.loc.json()}});
      t.kind = Kind::Number;
      bool date = t.is("__has_cpp_attribute") && value > 1;
      t.text = to_string(value) + (date ? "L" : "");
      emit(t);
      continue;
    }
    if (conflicts.contains(t.text))
      bad(t.loc, "inconsistent imported definitions of '" + t.text + "'");
    // A pragma in an argument can restore another definition of this
    // very macro. Keep the replacement list alive throughout prescan.
    auto definition = it->second;
    auto list = substitute(t, *definition, args, depth);
    if (list.empty()) {
      space = t.space;
      continue;
    }
    int count = hide ? hide->depth + 1 : 1;
    if (count > 512 ||
        list.size() + todo.size() + (output ? output->size() : out.size()) >
            4000000)
      bad(t.loc, "macro rescan limit exceeded");
    auto disabled = std::make_shared<ScanToken::Hide>(t.text, hide, count);
    for (auto i = list.rbegin(); i != list.rend(); ++i) {
      i->hide = disabled;
      todo.push_front(std::move(*i));
    }
  }
  if (directive)
    bad(directive->loc, "unterminated invocation of '" + directive->text + "'");
  return out;
}
bool Preprocessor::condition(Tokens line, const Loc &loc) {
  Tokens prepared;
  int embed = 0;
  for (size_t i = 0; i < line.size(); ++i) {
    if (line[i].is("(") && (embed || (i && line[i - 1].is("__has_embed"))))
      ++embed;
    else if (embed && line[i].is(")"))
      --embed;
    if (embed || !line[i].is("defined")) {
      prepared.push_back(line[i]);
      continue;
    }
    bool paren = ++i < line.size() && line[i].is("(");
    if (paren)
      ++i;
    if (i == line.size() || !line[i].id())
      bad(loc, "expected identifier after defined");
    auto &t = line[i];
    prepared.push_back({Kind::Number, defined(t.text) ? "1" : "0", t.loc});
    if (paren && (++i == line.size() || !line[i].is(")")))
      bad(loc, "expected ')' after defined");
  }
  in_condition = true;
  auto expanded = expand(prepared);
  in_condition = false;
  return pp_expression(expanded, opt, loc) != 0;
}
} // namespace cf::front
