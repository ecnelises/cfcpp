#include "front/pp.hpp"
#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <ctime>
#include <iostream>

namespace cf::front {
namespace {
[[noreturn]] void bad(const Loc &loc, string what) {
  fail(loc, std::move(what), "E.cpp");
}
Tokens line_tokens(string_view text, Dialect d) {
  auto tokens = lex(text, "<command line>", d);
  std::erase_if(tokens, [](const Token &t) { return t.kind == Kind::Newline; });
  return tokens;
}
} // namespace
Preprocessor::Preprocessor(const Options &opts, HeaderCache *cache)
    : opt(opts), headers(cache ? *cache : local_cache), search(opt.include) {
  if (!opt.nostdinc && !opt.resources.empty()) {
    search.push_back(opt.resources / "c++/include");
    search.push_back(opt.resources / "runtime/include");
  }
  if (!opt.sysroot.empty() && !opt.nostdinc) {
    if (opt.target.os == Target::Linux) {
      auto triple = opt.target.name() + "-gnu";
      search.push_back(opt.sysroot / "usr/include" / triple);
      search.push_back(opt.sysroot / "usr" / triple / "include");
    }
    search.push_back(opt.sysroot / "usr/include");
    search.push_back(opt.sysroot / "include");
  }
  auto stamp = std::time(nullptr);
  if (auto env = std::getenv("SOURCE_DATE_EPOCH")) {
    string_view text = env;
    auto r = std::from_chars(text.data(), text.data() + text.size(), stamp);
    if (r.ec != std::errc{} || r.ptr != text.data() + text.size())
      fail("invalid SOURCE_DATE_EPOCH");
  }
  std::tm tm{};
  if (!gmtime_r(&stamp, &tm))
    fail("time outside supported range");
  char buf[64];
  std::strftime(buf, sizeof(buf), "%b %e %Y", &tm);
  date = buf;
  std::strftime(buf, sizeof(buf), "%T", &tm);
  time = buf;
  auto add = [&](string id, string value = "1") {
    macros[std::move(id)] = {false, false, {}, line_tokens(value, opt.dialect)};
  };
  auto t = opt.target;
  add("__CFCPP__");
  add("__cpp_modules", "201907L");
  add("__cpp_inheriting_constructors", "201511L");
  add("__cpp_deduction_guides", opt.dialect.year >= 26 ? "202207L" : "201907L");
  add("__cpp_consteval", opt.dialect.year >= 23 ? "202211L" : "201811L");
  add("__cpp_char8_t", opt.dialect.year >= 23 ? "202207L" : "201811L");
  add("__cpp_static_assert", opt.dialect.year >= 26 ? "202306L" : "201411L");
  add("__cpp_raw_strings", "200710L");
  add("__cpp_unicode_characters", "200704L");
  add("__cpp_unicode_literals", "200710L");
  if (opt.dialect.year >= 26) {
    add("__cpp_deleted_function", "202403L");
    add("__cpp_contracts", "202502L");
    add("__cpp_expansion_statements", "202506L");
    add("__cpp_impl_reflection", "202603L");
  }
  if (opt.dialect.year >= 23) {
    add("__STDCPP_FLOAT32_T__");
    add("__STDCPP_FLOAT64_T__");
    add("__cpp_auto_cast", "202110L");
    add("__cpp_if_consteval", "202106L");
    add("__cpp_named_character_escapes", "202207L");
    add("__cpp_explicit_this_parameter", "202110L");
    add("__cpp_static_call_operator", "202207L");
    add("__cpp_multidimensional_subscript", "202211L");
  }
  add("__cpp_impl_coroutine", "201902L");
  add("__cpp_impl_destroying_delete", "201806L");
  add("__cpp_sized_deallocation", "201309L");
  add("__cpp_aligned_new", "201606L");
  add("__cplusplus", to_string(opt.dialect.macro()) + "L");
  if (opt.dialect.future) {
    add("__CFCPP_FUTURE__");
    for (const auto &paper : opt.dialect.proposals)
      add("__CFCPP_PROPOSAL_" + paper + "__");
  }
  add("__STDC_HOSTED__", opt.freestanding ? "0" : "1");
  add("__STDCPP_DEFAULT_NEW_ALIGNMENT__", "16UL");
  add("__SIZEOF_LONG__", to_string(t.long_size()));
  add("__SIZEOF_POINTER__", "8");
  add("__CHAR_BIT__", "8");
  add("__SIZEOF_WCHAR_T__", to_string(t.wchar_size()));
  add("__WCHAR_TYPE__", t.wchar_size() == 2  ? "unsigned short"
                        : t.unsigned_wchar() ? "unsigned int"
                                             : "int");
  add("__WINT_TYPE__", t.os == Target::Windows  ? "unsigned short"
                       : t.os == Target::Darwin ? "int"
                                                : "unsigned int");
  if (t.unsigned_char())
    add("__CHAR_UNSIGNED__");
  if (t.unsigned_wchar())
    add("__WCHAR_UNSIGNED__");
  if (t.long_size() == 8)
    add("__LP64__");
  if (t.os == Target::Windows) {
    add("_WIN32");
    add("_WIN64");
    add("__MINGW64__");
  }
  if (t.os == Target::Linux) {
    add("__linux__");
    add("__unix__");
  }
  if (t.os == Target::Darwin) {
    add("__APPLE__");
    add("__MACH__");
  }
  if (t.arch == Target::X64)
    add("__x86_64__");
  if (t.arch == Target::ARM64)
    add("__aarch64__");
  if (t.arch == Target::RV64) {
    add("__riscv");
    add("__riscv_xlen", "64");
  }
  if (t.arch == Target::VM)
    add("__CFCPP_VM__");
  if (opt.dialect.year >= 26) {
    add("__STDC_EMBED_NOT_FOUND__", "0");
    add("__STDC_EMBED_FOUND__", "1");
    add("__STDC_EMBED_EMPTY__", "2");
  }
  for (auto &[op, arg] : opt.defines) {
    if (op == 'U') {
      macros.erase(arg);
      continue;
    }
    auto eq = arg.find('=');
    define(line_tokens(arg.substr(0, eq) + " " +
                           (eq == string::npos ? "1" : arg.substr(eq + 1)),
                       opt.dialect));
  }
}
void Preprocessor::warning(const Loc &loc, string message) {
  Json j{{"severity", "warning"},
         {"location", loc.json()},
         {"code", "W.cpp"},
         {"message", message}};
  result.warnings.push_back(j);
  if (opt.json)
    std::cerr << j.dump() << '\n';
  else
    std::cerr << loc.str() << ": warning: " << message << '\n';
}
Preprocessor::Header Preprocessor::header(const Tokens &line, const Loc &loc) {
  if (!line.empty() && line[0].kind == Kind::String) {
    auto &s = line[0].text;
    if (s.size() < 3 || s.front() != '"' || s.back() != '"')
      bad(loc, "invalid quoted header name");
    return {s.substr(1, s.size() - 2), false, 1};
  }
  if (!line.empty() && line[0].is("<")) {
    string name;
    for (size_t i = 1; i < line.size(); ++i) {
      if (line[i].is(">")) {
        if (name.empty())
          bad(loc, "empty header name");
        return {name, true, i + 1};
      }
      if (line[i].space)
        name += ' ';
      name += line[i].text;
    }
  }
  bad(loc, "expected a header name");
}
fs::path Preprocessor::find(const Header &h) {
  if (h.name.contains('\0'))
    return {};
  std::error_code ec;
  if (!h.system && !files.empty()) {
    auto path = files.back().parent_path() / h.name;
    if (fs::is_regular_file(path, ec))
      return path.lexically_normal();
  }
  for (auto &dir : search) {
    auto path = dir / h.name;
    if (fs::is_regular_file(path, ec))
      return path.lexically_normal();
  }
  return {};
}
void Preprocessor::include(Tokens tokens, const Loc &loc, bool embed) {
  if (embed && opt.dialect.year < 26)
    bad(loc, "#embed requires C++26");
  if (tokens.empty() ||
      (!tokens.front().is("<") && tokens.front().kind != Kind::String) || embed)
    tokens = expand(tokens);
  auto h = header(tokens, loc);
  auto path = find(h);
  if (path.empty())
    bad(loc, "cannot find '" + h.name + "'");
  result.includes.push_back(
      {files.back().string(), path.string(), loc, h.system, embed});
  if (!embed) {
    if (h.count != tokens.size())
      bad(loc, "trailing tokens in #include");
    if (!once.contains(fs::weakly_canonical(path).string()))
      file(path, require_input(read_file(path)));
    return;
  }
  std::unordered_map<string, Tokens> params;
  size_t index = h.count;
  while (index < tokens.size()) {
    string key = tokens[index++].text;
    if (key != "prefix" && key != "suffix" && key != "if_empty" &&
        key != "limit")
      bad(loc, "unknown #embed parameter '" + key + "'");
    if (params.contains(key) || index == tokens.size() ||
        !tokens[index++].is("("))
      bad(loc, "malformed #embed parameter");
    int level = 1;
    auto &arg = params[key];
    for (; index < tokens.size(); ++index) {
      if (tokens[index].is("("))
        ++level;
      if (tokens[index].is(")") && !--level) {
        ++index;
        break;
      }
      arg.push_back(tokens[index]);
    }
    if (level)
      bad(loc, "unterminated #embed parameter");
  }
  size_t n = fs::file_size(path);
  if (params.contains("limit")) {
    auto limit = pp_expression(params.at("limit"), opt, loc);
    if (limit < 0)
      bad(loc, "negative #embed limit");
    n = std::min(n, size_t(limit));
  }
  if (n > 1000000)
    bad(loc, "#embed exceeds implementation limit of 1000000 bytes");
  auto &out = result.tokens;
  auto append = [&](const string &k) {
    for (auto &t : params[k])
      out.push_back(t);
  };
  if (!n)
    append("if_empty");
  else {
    auto bytes = require_input(read_file(path));
    if (bytes.size() < n)
      bad(loc, "embedded resource changed during translation");
    append("prefix");
    for (size_t i = 0; i < n; ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", loc});
      out.push_back({Kind::Number, to_string(uint8_t(bytes[i])), loc});
    }
    append("suffix");
  }
  out.push_back({Kind::Newline, "\n", loc});
}
void Preprocessor::file(const fs::path &path, string_view source) {
  if (files.size() >= 200)
    bad({path.string(), 1, 1}, "include nesting limit exceeded");
  files.push_back(path);
  auto ts = lex(source, path.string(), opt.dialect);
  // The physical include, not the presumed #line name or the header
  // containing a macro definition, controls deferred library parsing.
  bool library_body =
      files.size() > 1 && !opt.eager_library && opt.action != Action::Headers &&
      opt.action != Action::EmitAST && !opt.resources.empty() &&
      path.lexically_normal().string().starts_with(
          (opt.resources / "c++/include").lexically_normal().string() + "/");
  struct Group {
    bool parent, taken, active, otherwise;
    Loc loc;
  };
  vector<Group> groups;
  Tokens pending;
  auto flush = [&] {
    if (pending.empty())
      return;
    auto out = expand(pending);
    if (library_body)
      for (auto &token : out)
        token.library_body = true;
    result.tokens.insert(result.tokens.end(),
                         std::make_move_iterator(out.begin()),
                         std::make_move_iterator(out.end()));
    pending.clear();
  };
  string presumed = path.string();
  int64_t adjust = 0;
  for (size_t begin = 0; begin < ts.size();) {
    size_t end = begin;
    while (end < ts.size() && ts[end].kind != Kind::Newline)
      ++end;
    int next = end < ts.size() ? ts[end].loc.line + 1 : ts[begin].loc.line + 1;
    for (size_t i = begin; i < std::min(ts.size(), end + 1); ++i) {
      ts[i].loc.file = presumed;
      if (ts[i].loc.line + adjust > 2147483647)
        bad(ts[i].loc, "line number overflow");
      ts[i].loc.line += adjust;
    }
    bool active = groups.empty() || groups.back().active;
    size_t stop = std::min(ts.size(), end + 1);
    if (begin == end || (!ts[begin].is("#") && !ts[begin].is("%:"))) {
      auto keyword = begin + (ts[begin].is("export") ? 1 : 0);
      if (active && keyword < end && ts[keyword].is("module") &&
          keyword + 1 < end && ts[keyword + 1].id()) {
        for (auto j = keyword + 1; j < end && ts[j].id(); j += 2) {
          auto found = macros.find(ts[j].text);
          if ((found != macros.end() && !found->second.function) ||
              (j + 1 < end && ts[j + 1].is("(")))
            fail(ts[j].loc, "macro in module name", "E.module.macro");
          if (j + 1 == end || (!ts[j + 1].is(".") && !ts[j + 1].is(":")))
            break;
        }
      }
      if (active && keyword < end && ts[keyword].is("import") &&
          ts[end - 1].is(";")) {
        flush();
        if (import_header(ts, begin, end)) {
          if (stop > end)
            result.tokens.push_back(ts[end]);
          begin = stop;
          continue;
        }
      }
      if (active)
        pending.insert(pending.end(), ts.begin() + begin, ts.begin() + stop);
      begin = stop;
      continue;
    }
    flush();
    size_t i = begin + 1;
    begin = stop;
    if (i == end)
      continue;
    auto loc = ts[i].loc;
    auto op = ts[i++].text;
    Tokens line(ts.begin() + i, ts.begin() + end);
    auto single = [&]() -> string {
      if (line.size() != 1 || !line[0].id())
        bad(loc, "expected one identifier after #" + op);
      return line[0].text;
    };
    auto evaluate = [&] {
      if (op == "if" || op == "elif")
        return condition(line, loc);
      return defined(single()) != (op == "ifndef" || op == "elifndef");
    };
    if (op == "if" || op == "ifdef" || op == "ifndef") {
      bool yes = active && evaluate();
      groups.push_back({active, yes, yes, false, loc});
    } else if (op == "elif" || op == "elifdef" || op == "elifndef" ||
               op == "else") {
      if (groups.empty() || groups.back().otherwise)
        bad(loc, "misplaced #" + op);
      if ((op == "elifdef" || op == "elifndef") && opt.dialect.year < 23)
        bad(loc, "#" + op + " requires C++23");
      auto &g = groups.back();
      g.otherwise = op == "else";
      if (g.otherwise && !line.empty())
        bad(loc, "trailing tokens in #else");
      g.active = g.parent && !g.taken && (g.otherwise || evaluate());
      g.taken |= g.active;
    } else if (op == "endif") {
      if (groups.empty() || !line.empty())
        bad(loc, "misplaced or malformed #endif");
      groups.pop_back();
    } else if (active) {
      if (op == "define") {
        for (auto &t : line)
          if (t.is("%:") || t.is("%:%:"))
            t.text = alternative(t.text);
        define(line);
      } else if (op == "undef")
        undefine(single());
      else if (op == "include" || op == "embed")
        include(std::move(line), loc, op == "embed");
      else if (op == "error")
        bad(loc, "#error " + render(line, true));
      else if (op == "warning") {
        if (opt.dialect.year < 23)
          bad(loc, "#warning requires C++23");
        warning(loc, render(line, true));
      } else if (op == "pragma") {
        if (!line.empty() && line[0].is("once"))
          once.insert(fs::weakly_canonical(path).string());
      } else if (op == "line") {
        line = expand(line);
        if (line.empty() || line.size() > 2 || line[0].kind != Kind::Number)
          bad(loc, "invalid #line");
        auto &text = line[0].text;
        int number;
        auto r =
            std::from_chars(text.data(), text.data() + text.size(), number);
        if (r.ec != std::errc{} || r.ptr != text.data() + text.size() ||
            number <= 0)
          bad(loc, "invalid #line number");
        adjust = int64_t(number) - next;
        if (line.size() == 2) {
          if (line[1].kind != Kind::String)
            bad(loc, "invalid #line file name");
          presumed = decode(line[1], opt.dialect).bytes;
        }
      } else
        bad(loc, "unknown directive #" + op);
    }
  }
  flush();
  if (!groups.empty())
    bad(groups.back().loc, "unterminated conditional group");
  files.pop_back();
}
Preprocessed Preprocessor::run(const fs::path &path, string_view source) {
  file(path, source);
  return std::move(result);
}
Preprocessed Preprocessor::run(const fs::path &path) {
  return run(path, require_input(read_file(path)));
}
Tokens Preprocessed::parser_tokens() const {
  Tokens out;
  for (auto t : tokens)
    if (t.kind != Kind::Newline) {
      if (t.kind == Kind::Id || t.kind == Kind::Punct) {
        auto alt = alternative(t.text);
        if (alt != t.text) {
          t.text = std::move(alt);
          t.kind = Kind::Punct;
        }
      }
      out.push_back(std::move(t));
    }
  return out;
}
Result<int> preprocess_command(const Options &opt) {
  if (opt.inputs.size() != 1)
    return failure("expected one source file");
  auto unit = Preprocessor(opt).run(opt.inputs.front());
  if (opt.action == Action::Tokens) {
    Json::Array list;
    for (auto &t : unit.parser_tokens())
      list.push_back(t.json());
    return opt.send_json({{"format", "cfcpp.tokens/1"}, {"tokens", list}});
  } else
    return opt.send(unit.text());
}
} // namespace cf::front
