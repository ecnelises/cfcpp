#include "front/pp.hpp"
#include "base/services.hpp"
#include "front/predefined.hpp"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <optional>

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
bool profile_macro(string_view name) {
  return name == "__CFCPP_FUTURE__" || name.starts_with("__CFCPP_PROPOSAL_") ||
         name.starts_with("__CFCPP_RESOLUTION_");
}
} // namespace
void check_macro_name(const Token &origin, int year, bool object_like) {
  // [cpp.replace.general] likely and unlikely admit function-like
  // macros. Neither can be replaced by an object-like macro.
  auto &name = origin.text;
  if (!object_like && (name == "likely" || name == "unlikely"))
    return;
  auto reserved = [&] {
    if (profile_macro(name))
      return true;
    if (keyword(name) || alternative(name) != name ||
        attribute_version(name, year))
      return true;
    constexpr string_view names[] = {"final",
                                     "import",
                                     "module",
                                     "override",
                                     "defined",
                                     "__has_include",
                                     "__has_cpp_attribute",
                                     "__has_builtin",
                                     "__has_feature",
                                     "__has_extension",
                                     "__cplusplus",
                                     "__DATE__",
                                     "__TIME__",
                                     "__FILE__",
                                     "__LINE__",
                                     "__STDC__",
                                     "__STDC_HOSTED__",
                                     "__STDC_ISO_10646__",
                                     "__STDC_MB_MIGHT_NEQ_WC__",
                                     "__STDC_VERSION__",
                                     "__STDCPP_DEFAULT_NEW_ALIGNMENT__",
                                     "__STDCPP_THREADS__"};
    if (std::ranges::find(names, name) != std::end(names))
      return true;
    if (year == 20 && name == "__STDCPP_STRICT_POINTER_SAFETY__")
      return true;
    if (year >= 23 &&
        (name == "__STDCPP_FLOAT16_T__" || name == "__STDCPP_FLOAT32_T__" ||
         name == "__STDCPP_FLOAT64_T__" || name == "__STDCPP_FLOAT128_T__" ||
         name == "__STDCPP_BFLOAT16_T__"))
      return true;
    if (year >= 26 &&
        (name == "pre" || name == "post" || name == "contract_assert" ||
         name == "__has_embed" || name == "__STDC_EMBED_NOT_FOUND__" ||
         name == "__STDC_EMBED_FOUND__" || name == "__STDC_EMBED_EMPTY__"))
      return true;
    if (name.starts_with("__cpp_") && !name.starts_with("__cpp_lib_"))
      for (auto &feature : language_features)
        if (name == feature.name && feature.value(year))
          return true;
    return false;
  };
  if (reserved())
    fail(origin.loc, "invalid macro name '" + name + "'", "E.cpp.macro");
}
vector<fs::path> header_search(const CompileRequest &opt) {
  auto search = opt.include;
  search.insert(search.end(), opt.system_include.begin(),
                opt.system_include.end());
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
  // Let an explicit SDK provide its own extensions first. Keep UCRT
  // headers out of the search path for other targets and -nostdinc.
  if (!opt.nostdinc && !opt.resources.empty() &&
      opt.target.os == Target::Windows)
    search.push_back(opt.resources / "runtime/windows/include");
  search.insert(search.end(), opt.after_include.begin(),
                opt.after_include.end());
  return search;
}

bool Preprocessor::system_header() const {
  // A primary source stays a user input even if the command line places
  // its parent on a system path. An imported header has its own file stack.
  if (files.empty() || (files.size() == 1 && headers.active.empty()))
    return false;
  auto path = files.back().lexically_normal();
  auto under = [&](const fs::path &dir) {
    auto relative = path.lexically_relative(dir.lexically_normal());
    return !relative.empty() && *relative.begin() != "..";
  };
  if (std::ranges::any_of(opt.system_include, under) ||
      std::ranges::any_of(opt.after_include, under))
    return true;
  if (opt.sysroot.empty())
    return false;
  return under(opt.sysroot / "usr/include") || under(opt.sysroot / "include") ||
         (opt.target.os == Target::Linux &&
          under(opt.sysroot / "usr" / (opt.target.name() + "-gnu") /
                "include"));
}
Preprocessor::Preprocessor(const CompileRequest &opts, HeaderCache *cache)
    : opt(opts), headers(cache ? *cache : local_cache),
      search(header_search(opt)) {
  result.windows_x64 = opt.target.windows_x64();
  if (!opt.epoch)
    fail("invalid SOURCE_DATE_EPOCH");
  GuestServices::Calendar date_time;
  if (!GuestServices::fixed().local_time(*opt.epoch, date_time))
    fail("time outside supported range");
  const auto &tm = date_time.fields;
  char buf[64];
  constexpr string_view months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  std::snprintf(buf, sizeof(buf), " %2d %04lld", tm.tm_mday,
                1900LL + tm.tm_year);
  date = string(months[tm.tm_mon]) + buf;
  std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", tm.tm_hour, tm.tm_min,
                tm.tm_sec);
  time = buf;
  auto add = [&](string id, string value = "1") {
    macros[std::move(id)] = std::make_shared<Macro>(
        Macro{false, false, {}, line_tokens(value, opt.dialect)});
  };
  auto t = opt.target;
  add("__CFCPP__");
  for (auto &feature : language_features)
    if (auto version = feature.value(opt.dialect.year))
      add(feature.name, to_string(version) + "L");
  if (opt.dialect.year >= 23) {
    add("__STDCPP_FLOAT32_T__");
    add("__STDCPP_FLOAT64_T__");
  }
  add("__cplusplus", to_string(opt.dialect.macro()) + "L");
  if (opt.dialect.future) {
    add("__CFCPP_FUTURE__");
    for (const auto &paper : opt.dialect.proposals)
      add("__CFCPP_PROPOSAL_" + paper + "__");
    for (auto issue : opt.dialect.resolutions) {
      std::replace(issue.begin(), issue.end(), '-', '_');
      add("__CFCPP_RESOLUTION_" + issue + "__");
    }
  }
  add("__STDC_HOSTED__", opt.freestanding ? "0" : "1");
  if (!opt.freestanding)
    add("__STDCPP_THREADS__");
  add("__STDCPP_DEFAULT_NEW_ALIGNMENT__",
      t.long_size() == 8 ? "16UL" : "16ULL");
  add("__SIZEOF_LONG__", to_string(t.long_size()));
  add("__SIZEOF_POINTER__", "8");
  add("__CHAR_BIT__", "8");
  // All targets currently supported by the backend are little-endian.
  add("__ORDER_LITTLE_ENDIAN__", "1234");
  add("__ORDER_BIG_ENDIAN__", "4321");
  add("__ORDER_PDP_ENDIAN__", "3412");
  add("__BYTE_ORDER__", "__ORDER_LITTLE_ENDIAN__");
  add("__SIZEOF_WCHAR_T__", to_string(t.wchar_size()));
  add("__SIZEOF_FLOAT__", "4");
  add("__SIZEOF_DOUBLE__", "8");
  add("__SIZEOF_LONG_DOUBLE__", to_string(t.long_double_size()));
  // The target value formats agree with <cfloat>. Extra storage for
  // long double on some ABIs does not imply wider arithmetic.
  add("__FLT_RADIX__", "2");
  add("__FLT_MANT_DIG__", "24");
  add("__DBL_MANT_DIG__", "53");
  add("__LDBL_MANT_DIG__", "53");
  add("__FLT_MIN_EXP__", "(-125)");
  add("__DBL_MIN_EXP__", "(-1021)");
  add("__LDBL_MIN_EXP__", "(-1021)");
  add("__FLT_MAX_EXP__", "128");
  add("__DBL_MAX_EXP__", "1024");
  add("__LDBL_MAX_EXP__", "1024");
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
    if (opt.ms_extensions) {
      add("_MSC_EXTENSIONS");
      // The SDK gates its default on _MSC_VER. Advertise the supported
      // attribute independently without claiming an MSVC version.
      add("DECLSPEC_SELECTANY", "__declspec(selectany)");
    }
    if (t.abi == Target::MSVC) {
      add("__CFCPP_MSVC_ABI__");
      // wchar_t is always a native keyword, including with -nostdinc.
      add("_WCHAR_T_DEFINED");
      add("_NATIVE_WCHAR_T_DEFINED");
      add("_M_X64", "100");
      add("_M_AMD64", "100");
      add("_MSVC_LANG", to_string(opt.dialect.macro()) + "L");
    } else {
      add("__MINGW32__");
      add("__MINGW64__");
      add("__MINGW_PRINTF_FORMAT", "ms_printf");
      add("__MINGW_SCANF_FORMAT", "ms_scanf");
    }
  }
  if (t.os == Target::Linux) {
    add("__linux__");
    add("__unix__");
  }
  if (t.os == Target::Darwin) {
    add("__APPLE__");
    add("__MACH__");
    add("__arm64");
    add("__arm64__");
    add("_LP64");
    add("__LITTLE_ENDIAN__");
  }
  if (t.arch == Target::Wasm64) {
    add("__wasm__");
    add("__wasm64__");
    add("__wasm_memory64__");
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
      if (profile_macro(arg))
        fail({}, "cannot undefine language profile macro '" + arg + "'",
             "E.cpp.macro");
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
  if (opt.warning)
    opt.warning(j);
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
fs::path Preprocessor::find(Header &h, bool opening) {
  if (h.name.contains('\0'))
    return {};
  auto found = [&](const fs::path &path, bool system) -> fs::path {
    fs::path result = path.lexically_normal().generic_string();
    if (opt.dependencies) {
      // <...> and "..." select lookup order, not -MMD classification.
      // Retain transitive system provenance even for a user -I directory.
      h.system_path = system || system_dependency;
      bool opened = opening && !once.contains(opt.project.identity(result));
      opt.dependencies->push_back(
          {result, h.system_path,
           opened ? files.size() + headers.active.size() : 0});
    }
    return result;
  };
  if (!h.system && !files.empty()) {
    auto path = h.working_directory ? fs::path(h.name)
                                    : files.back().parent_path() / h.name;
    if (opt.project.contains(path))
      return found(path, false);
  }
  for (size_t i = 0; i < search.size(); ++i) {
    auto path = search[i] / h.name;
    if (opt.project.contains(path))
      return found(path, i >= opt.include.size());
  }
  return {};
}
void Preprocessor::include(Tokens tokens, const Loc &loc, bool embed) {
  if (embed) {
    resource(std::move(tokens), loc, false, 0);
    return;
  }
  if (tokens.empty() ||
      (!tokens.front().is("<") && tokens.front().kind != Kind::String))
    tokens = expand(tokens);
  auto h = header(tokens, loc);
  if (h.count != tokens.size())
    bad(loc, "trailing tokens in #include");
  include_file(std::move(h), loc);
}
void Preprocessor::include_file(Header h, const Loc &loc) {
  auto path = find(h, true);
  if (path.empty())
    bad(loc, "cannot find '" + h.name + "'");
  result.includes.push_back(
      {files.back().string(), path.string(), loc, h.system, false});
  if (!once.contains(opt.project.identity(path))) {
    bool saved = system_dependency;
    system_dependency = h.system_path;
    file(path, require_input(opt.project.read(path)));
    system_dependency = saved;
  }
}
void Preprocessor::file(const fs::path &path, string_view source) {
  if (files.size() >= 200)
    bad({path.string(), 1, 1}, "include nesting limit exceeded");
  files.push_back(path);
  // Capture this before nested includes append to the dependency list.
  const auto inclusion =
      files.size() > 1 ? unsigned(result.includes.size()) : 0;
  auto ts = lex(source, path.string(), opt.dialect, opt.sites, opt.cancel);
  // The physical include, not the presumed #line name or the header
  // containing a macro definition, controls deferred library parsing.
  bool library_body =
      files.size() > 1 && !opt.eager_library && !opt.resources.empty() &&
      path.lexically_normal().generic_string().starts_with(
          (opt.resources / "c++/include").lexically_normal().generic_string() +
          "/");
  struct Group {
    bool parent, taken, active, otherwise;
    Loc loc;
  };
  vector<Group> groups;
  Tokens pending;
  const bool windows_system = result.windows_x64 && system_header();
  auto flush = [&] {
    if (pending.empty())
      return;
    auto out = expand(pending);
    if (library_body || inclusion)
      for (auto &token : out) {
        if (library_body)
          token.library_body = true;
        token.inclusion = inclusion;
      }
    if (windows_system)
      for (size_t i = 0; i < out.size(); ++i)
        if (out[i].is("throw"))
          result.system_throws.push_back(result.tokens.size() + i);
    result.tokens.insert(result.tokens.end(),
                         std::make_move_iterator(out.begin()),
                         std::make_move_iterator(out.end()));
    pending.clear();
  };
  // The lexer already shares the physical name. Override it only after an
  // explicit #line filename, which may itself be empty.
  std::optional<SourceName> presumed;
  int64_t adjust = 0;
  for (size_t begin = 0; begin < ts.size();) {
    poll(opt.cancel, "preprocess");
    size_t end = begin;
    while (end < ts.size() && ts[end].kind != Kind::Newline)
      ++end;
    int64_t next = int64_t(ts[end < ts.size() ? end : begin].loc.line) + 1;
    for (size_t i = begin; i < std::min(ts.size(), end + 1); ++i) {
      if (presumed)
        ts[i].loc.file = *presumed;
      auto line = ts[i].loc.line + adjust;
      if (!std::in_range<int>(line))
        bad(ts[i].loc, "line number overflow");
      ts[i].loc.line = int(line);
    }
    bool active = groups.empty() || groups.back().active;
    size_t stop = std::min(ts.size(), end + 1);
    if (begin == end || (!ts[begin].is("#") && !ts[begin].is("%:"))) {
      auto keyword = begin + (ts[begin].is("export") ? 1 : 0);
      if (active && keyword < end && ts[keyword].is("module") &&
          keyword + 1 < end && ts[keyword + 1].id()) {
        for (auto j = keyword + 1; j < end && ts[j].id(); j += 2) {
          auto found = macros.find(ts[j].text);
          if ((found != macros.end() && !found->second->function) ||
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
      } else if (op == "undef") {
        auto name = single();
        // Windows SDK headers push possible macros around attribute
        // names containing a keyword. Permit the protected no-op only.
        if (!(opt.target.os == Target::Windows && keyword(name) &&
              saved_macros.contains(name) && !defined(name) && system_header()))
          check_macro_name(line.front(), opt.dialect.year, false);
        undefine(name);
      } else if (op == "include" || op == "embed")
        include(std::move(line), loc, op == "embed");
      else if (op == "error")
        bad(loc, "#error " + render(line, true));
      else if (op == "warning") {
        if (opt.dialect.year < 23)
          bad(loc, "#warning requires C++23");
        warning(loc, render(line, true));
      } else if (op == "pragma")
        pragma(std::move(line), loc);
      else if (op == "line") {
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
          presumed.emplace(decode(line[1], opt.dialect).bytes);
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
Preprocessed Preprocessor::primary(const fs::path &path,
                                   std::optional<string_view> source) {
  // Perform these includes once per translation unit, after command-line
  // macros and before lexing the input. Header units have their own
  // preprocessing context and must not replay this prefix.
  if (!opt.forced_includes.empty()) {
    files.push_back(path);
    for (const auto &header : opt.forced_includes)
      include_file({header.name, false, 0, false, !header.source_relative},
                   {"<command-line>", 1, 1});
    files.pop_back();
  }
  return source ? run(path, *source) : run(path);
}
Preprocessed Preprocessor::run(const fs::path &path, string_view source) {
  file(path, source);
  return std::move(result);
}
Preprocessed Preprocessor::run(const fs::path &path) {
  return run(path, require_input(opt.project.read(path)));
}
namespace {
// Translations consume their preprocessed input. Compact in place while
// using the original indices for system-header exception specifications.
Tokens normalize_tokens(Tokens tokens, bool windows_x64,
                        const vector<size_t> &system_throws) {
  size_t written = 0;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (t.kind != Kind::Newline) {
      // [diff.cpp17.except] The Microsoft SDK still emits an empty dynamic
      // exception specification for some toolchains. Only the expanded
      // tokens of a physical system header may use the old spelling.
      if (t.is("throw") && written &&
          std::binary_search(system_throws.begin(), system_throws.end(), i)) {
        auto next = [&](size_t pos) {
          while (pos < tokens.size() && tokens[pos].kind == Kind::Newline)
            ++pos;
          return pos;
        };
        auto &prev = tokens[written - 1];
        auto open = next(i + 1);
        if (open < tokens.size() && tokens[open].is("(") &&
            (prev.is(")") || prev.is("const") || prev.is("volatile") ||
             prev.is("&") || prev.is("&&") || prev.is("]") ||
             prev.is("mutable"))) {
          auto close = next(open + 1);
          if (close < tokens.size() && tokens[close].is(")")) {
            t.text = "noexcept";
            i = close;
          }
        }
      }
      // On Windows x64 these calling conventions denote the same
      // function type, including in a pointer or a template argument.
      // Normalize after macro expansion so -E, # and ## see the spelling.
      if (windows_x64 && t.id() && t.text.starts_with('_')) {
        if (t.is("__cdecl") || t.is("__stdcall") || t.is("__fastcall") ||
            t.is("__thiscall") || t.is("_cdecl") || t.is("_stdcall") ||
            t.is("_fastcall") || t.is("_thiscall"))
          continue;
        if (t.is("_vectorcall"))
          t.text = "__vectorcall";
        if (t.is("__forceinline") || t.is("__inline") || t.is("_inline"))
          t.text = "inline";
        if (t.is("_unaligned"))
          t.text = "__unaligned";
        if (t.is("__alignof") || t.is("_alignof"))
          t.text = "alignof";
        if (t.is("_declspec"))
          t.text = "__declspec";
        if (t.is("__nullptr"))
          t.text = "nullptr";
      }
      if (t.kind == Kind::Id || t.kind == Kind::Punct) {
        auto alt = alternative(t.text);
        if (alt != t.text) {
          t.text = std::move(alt);
          t.kind = Kind::Punct;
        }
      }
      if (&tokens[written] != &t)
        tokens[written] = std::move(t);
      ++written;
    }
  }
  tokens.resize(written);
  return tokens;
}
} // namespace

Tokens Preprocessed::parser_tokens() const & {
  return normalize_tokens(tokens, windows_x64, system_throws);
}
Tokens Preprocessed::parser_tokens() && {
  return normalize_tokens(std::move(tokens), windows_x64, system_throws);
}
} // namespace cf::front
