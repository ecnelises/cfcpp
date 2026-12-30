#include "front/pp.hpp"
#include <algorithm>
#include <optional>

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

void Preprocessor::pack_pragma(const Tokens &args, const Loc &loc) {
  auto malformed = [&] { warning(loc, "invalid #pragma pack"); };
  if (args.size() < 2 || !args.front().is("(") || !args.back().is(")"))
    return malformed();
  if (args.size() == 2) {
    packing = 0;
    return;
  }
  if (args.size() == 3 && args[1].is("show")) {
    auto value = packing              ? to_string(packing)
                 : result.windows_x64 ? "16"
                                      : "default";
    warning(loc, "current packing alignment is " + value);
    return;
  }
  bool push = args[1].is("push"), pop = args[1].is("pop");
  string name;
  size_t pos = 1, end = args.size() - 1;
  if (push || pop) {
    ++pos;
    if (pos < end) {
      if (!args[pos++].is(",") || pos == end)
        return malformed();
      if (args[pos].id()) {
        name = args[pos++].text;
        if (pos < end && (!args[pos++].is(",") || pos == end))
          return malformed();
      }
    }
  }
  // Parse the complete directive before modifying the stack. A malformed
  // pop must leave the previous alignment and all saved entries intact.
  std::optional<uint8_t> value;
  if (pos != end) {
    if (pos + 1 != end || args[pos].kind != Kind::Number)
      return malformed();
    auto n = integer_literal(args[pos], opt.dialect, opt.ms_extensions).value;
    if ((!n && opt.target.abi == Target::MSVC) ||
        (n && (n > 16 || !valid_packing(int(n)))))
      return malformed();
    value = uint8_t(n);
  }
  if (push)
    pack_stack.push_back({std::move(name), packing});
  if (pop) {
    auto entry = pack_stack.rbegin();
    if (!name.empty())
      entry = std::find_if(entry, pack_stack.rend(),
                           [&](auto &s) { return s.name == name; });
    if (entry == pack_stack.rend())
      warning(loc, "no matching #pragma pack(push)");
    else {
      packing = entry->alignment;
      pack_stack.erase(entry.base() - 1, pack_stack.end());
    }
  }
  if (value)
    packing = *value;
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
  bool pack = line.front().is("pack");
  if (!push && !pack && !line.front().is("pop_macro"))
    return;
  Tokens args(line.begin() + 1, line.end());
  if (!expanded)
    args = expand(args, depth);
  if (pack)
    return pack_pragma(args, loc);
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
