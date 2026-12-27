#include "front/pp.hpp"
#include <algorithm>

namespace cf::front {
namespace {
[[noreturn]] void invalid(const Loc &loc, string what) {
  fail(loc, std::move(what), "E.cpp.pragma");
}

Tokens pragma_tokens(string_view text, const Loc &loc,
                     const CompileRequest &opt) {
  Tokens line;
  try {
    line = lex(text, loc.file, opt.dialect, nullptr, opt.cancel);
  } catch (Error &e) {
    // The synthetic text has no line in the original input.
    e.loc = loc;
    throw;
  }
  std::erase_if(line, [](auto &t) { return t.kind == Kind::Newline; });
  for (auto &t : line)
    t.loc = loc;
  return line;
}

// [cpp.pragma.op] Destringizing does not interpret numeric escapes or
// universal character names. Retokenization deals with those spellings.
string destringize(const Token &literal, Dialect dialect) {
  string_view text = literal.text;
  auto quote = text.find('"');
  if (quote == text.npos || !text.ends_with('"'))
    invalid(literal.loc, "expected a string literal in _Pragma");
  auto prefix = text.substr(0, quote);
  bool raw = prefix.ends_with('R');
  if (raw)
    prefix.remove_suffix(1);
  // CWG 3086 extends the rule to every encoding prefix in C++26.
  if (dialect.year < 26 && !prefix.empty() && prefix != "L")
    invalid(literal.loc, "UTF string in _Pragma requires C++26");
  if (raw)
    return decode(literal, dialect).bytes;
  text.remove_prefix(quote + 1);
  text.remove_suffix(1);
  string result;
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] == '\\' && i + 1 < text.size() &&
        (text[i + 1] == '\\' || text[i + 1] == '"'))
      ++i;
    result += text[i];
  }
  return result;
}
} // namespace

void Preprocessor::pragma_operator(const Token &op, Tokens argument,
                                   int depth) {
  if (op.is("__pragma")) {
    pragma(std::move(argument), op.loc, depth, true);
    return;
  }
  if (argument.size() != 1 || argument.front().kind != Kind::String)
    invalid(op.loc, "_Pragma requires one string literal");
  auto text = destringize(argument.front(), opt.dialect);
  pragma(pragma_tokens(text, op.loc, opt), op.loc, depth);
}

void Preprocessor::pragma(Tokens line, const Loc &loc, int depth,
                          bool expanded) {
  if (line.empty())
    return;
  if (line.front().is("once")) {
    once.insert(opt.project.identity(files.back()));
    return;
  }
  bool push = line.front().is("push_macro");
  if (!push && !line.front().is("pop_macro"))
    return;
  Tokens args(line.begin() + 1, line.end());
  if (!expanded)
    args = expand(args, depth);
  if (args.size() != 3 || !args[0].is("(") || !args[2].is(")") ||
      args[1].kind != Kind::String)
    invalid(loc, "expected a quoted macro name in #pragma " + line[0].text);
  auto quoted = decode(args[1], opt.dialect);
  auto id = pragma_tokens(quoted.bytes, loc, opt);
  if (!quoted.prefix.empty() || !quoted.suffix.empty() || id.size() != 1 ||
      !id.front().id() || id.front().text != quoted.bytes)
    invalid(loc, "invalid macro name in #pragma " + line[0].text);
  auto &name = quoted.bytes;
  if (push) {
    auto &saved = saved_macros[name].emplace_back();
    if (auto it = macros.find(name); it != macros.end())
      saved.definition = it->second;
    if (auto it = definitions.find(name); it != definitions.end())
      saved.active = it->second.active;
    saved.conflict = conflicts.contains(name);
    return;
  }
  auto it = saved_macros.find(name);
  if (it == saved_macros.end()) {
    warning(loc, "no matching push_macro for '" + name + "'");
    return;
  }
  auto saved = std::move(it->second.back());
  it->second.pop_back();
  if (it->second.empty())
    saved_macros.erase(it);

  // Preserve the identities of imported definitions. A later #undef
  // through another header unit must still remove the restored macro.
  undefine(name);
  if (saved.definition)
    macros[name] = std::move(saved.definition);
  if (saved.conflict)
    conflicts.insert(name);
  if (!saved.active.empty()) {
    auto &history = definitions[name];
    for (auto &definition : saved.active)
      history.removed.erase(definition);
    history.active = std::move(saved.active);
  }
}
} // namespace cf::front
