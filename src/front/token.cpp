#include "front/token.hpp"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <unordered_map>
#include <unordered_set>

namespace cf::front {
bool keyword(const string &word) {
  static const std::unordered_set<string> keywords = {"alignas",
                                                      "alignof",
                                                      "asm",
                                                      "auto",
                                                      "bool",
                                                      "break",
                                                      "case",
                                                      "catch",
                                                      "char",
                                                      "char8_t",
                                                      "char16_t",
                                                      "char32_t",
                                                      "class",
                                                      "concept",
                                                      "const",
                                                      "consteval",
                                                      "constexpr",
                                                      "constinit",
                                                      "const_cast",
                                                      "continue",
                                                      "co_await",
                                                      "co_return",
                                                      "co_yield",
                                                      "decltype",
                                                      "default",
                                                      "delete",
                                                      "do",
                                                      "double",
                                                      "dynamic_cast",
                                                      "else",
                                                      "enum",
                                                      "explicit",
                                                      "export",
                                                      "extern",
                                                      "false",
                                                      "float",
                                                      "for",
                                                      "friend",
                                                      "goto",
                                                      "if",
                                                      "inline",
                                                      "int",
                                                      "long",
                                                      "mutable",
                                                      "namespace",
                                                      "new",
                                                      "noexcept",
                                                      "nullptr",
                                                      "operator",
                                                      "private",
                                                      "protected",
                                                      "public",
                                                      "register",
                                                      "reinterpret_cast",
                                                      "requires",
                                                      "return",
                                                      "short",
                                                      "signed",
                                                      "sizeof",
                                                      "static",
                                                      "static_assert",
                                                      "static_cast",
                                                      "struct",
                                                      "switch",
                                                      "template",
                                                      "this",
                                                      "thread_local",
                                                      "throw",
                                                      "true",
                                                      "try",
                                                      "typedef",
                                                      "typeid",
                                                      "typename",
                                                      "union",
                                                      "unsigned",
                                                      "using",
                                                      "virtual",
                                                      "void",
                                                      "volatile",
                                                      "wchar_t",
                                                      "while"};
  return keywords.contains(word);
}
namespace {
[[noreturn]] void bad(const Loc &loc, string msg) {
  fail(loc, std::move(msg), "E.lex");
}
bool alpha(unsigned char c) {
  return c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
         c >= 128;
}
bool digit(unsigned char c) { return c >= '0' && c <= '9'; }
bool word(unsigned char c) { return alpha(c) || digit(c); }
bool hex(char c) { return std::isxdigit(uint8_t(c)); }
uint32_t codepoint(string_view s, size_t &p, const Loc &loc) {
  auto c = uint8_t(s[p++]);
  if (c < 128)
    return c;
  int count = c >= 0xc2 && c <= 0xdf   ? 1
              : c >= 0xe0 && c <= 0xef ? 2
              : c >= 0xf0 && c <= 0xf4 ? 3
                                       : 0;
  if (!count || s.size() - p < size_t(count))
    bad(loc, "invalid UTF-8 sequence");
  uint32_t cp = c & (0x3f >> count);
  for (int i = 0; i < count; ++i) {
    auto b = uint8_t(s[p++]);
    if ((b & 192) != 128)
      bad(loc, "invalid UTF-8 continuation");
    cp = cp * 64 + (b & 63);
  }
  if ((count == 2 && cp < 2048) || (count == 3 && cp < 65536) ||
      cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff))
    bad(loc, "invalid unicode scalar");
  return cp;
}
uint32_t numeric_escape(string_view s, size_t &p, const Loc &loc, Dialect d,
                        char kind) {
  int base = kind == 'o' ? 8 : 16;
  bool braces = p < s.size() && s[p] == '{';
  if (braces) {
    if (d.year < 23 || kind == 'U')
      bad(loc, "delimited escape requires C++23 and a lowercase escape letter");
    ++p;
  } else if (kind == 'o' || kind == 'O') {
    if (kind == 'o')
      bad(loc, "expected '{' after \\o");
    base = 8;
  }
  size_t count = kind == 'u' ? 4 : kind == 'U' ? 8 : kind == 'O' ? 3 : 0;
  auto first = p;
  while (p < s.size() && (base == 8 ? s[p] >= '0' && s[p] <= '7' : hex(s[p])) &&
         (braces || !count || p - first < count))
    ++p;
  uint32_t value;
  auto r = std::from_chars(s.data() + first, s.data() + p, value, base);
  if (r.ec != std::errc{} ||
      (!braces && count && kind != 'O' && p - first != count))
    bad(loc, "invalid numeric escape");
  if (braces && (p == s.size() || s[p++] != '}'))
    bad(loc, "expected '}' in escape");
  if ((kind == 'u' || kind == 'U') &&
      (value > 0x10ffff || (value >= 0xd800 && value <= 0xdfff)))
    bad(loc, "invalid universal character");
  return value;
}
struct Source {
  string file, raw, text;
  struct Point {
    int line, column;
    size_t offset;
  };
  vector<Point> pos;
  Source(string_view source, string path, Dialect d) : file(std::move(path)) {
    if (source.starts_with("\xef\xbb\xbf"))
      source.remove_prefix(3);
    raw.reserve(source.size());
    for (size_t i = 0; i < source.size(); ++i) {
      if (source[i] == '\r') {
        raw += '\n';
        if (i + 1 < source.size() && source[i + 1] == '\n')
          ++i;
      } else
        raw += source[i];
    }
    if (!raw.empty() && raw.back() != '\n')
      raw += '\n';
    text.reserve(raw.size());
    int line = 1, col = 1;
    for (size_t i = 0; i < raw.size();) {
      if (raw[i] == '\\') {
        size_t j = i + 1;
        if (d.year >= 23)
          while (j < raw.size() && string_view(" \t\f\v").contains(raw[j]))
            ++j;
        if (j < raw.size() && raw[j] == '\n') {
          i = j + 1;
          ++line;
          col = 1;
          continue;
        }
      }
      size_t start = i;
      auto cp = codepoint(raw, i, {file, line, col});
      for (size_t j = start; j < i; ++j) {
        text += raw[j];
        pos.push_back({line, col, j});
      }
      if (cp == '\n') {
        ++line;
        col = 1;
      } else
        ++col;
    }
    pos.push_back({line, col, raw.size()});
  }
  Loc loc(size_t i) const { return {file, pos[i].line, pos[i].column}; }
};
} // namespace
Json Token::json() const {
  constexpr string_view names[] = {"identifier", "number",     "character",
                                   "string",     "punctuator", "newline",
                                   "eof",        "placemarker"};
  return {{"kind", names[int(kind)]},
          {"spelling", text},
          {"location", loc.json()},
          {"space", space}};
}
Tokens lex(string_view source, string path, Dialect d) {
  Source input(source, std::move(path), d);
  string_view s = input.text;
  Tokens result;
  size_t p = 0;
  auto at = [&](size_t i) { return i < s.size() ? s[i] : '\0'; };
  auto ucn = [&](size_t i) {
    return at(i) == '\\' && (at(i + 1) == 'u' || at(i + 1) == 'U');
  };
  bool space = false;
  auto id = [&]() {
    string text;
    while (p < s.size() && (word(s[p]) || ucn(p))) {
      if (ucn(p)) {
        auto start = p;
        p += 2;
        auto cp = numeric_escape(s, p, input.loc(start), d, s[start + 1]);
        if (cp < 0xa0)
          bad(input.loc(start), "invalid universal character in identifier");
        text += utf8(cp);
      } else
        text += s[p++];
    }
    return text;
  };
  while (p < s.size()) {
    size_t start = p;
    auto loc = input.loc(start);
    auto tail = s.substr(p);
    auto token = [&](Kind k, string value) {
      result.push_back({k, std::move(value), loc, space});
      space = false;
    };
    if (at(p) == '\n') {
      token(Kind::Newline, "\n");
      ++p;
      continue;
    }
    if (std::isspace(uint8_t(at(p)))) {
      space = true;
      ++p;
      continue;
    }
    if (tail.starts_with("//")) {
      space = true;
      while (p < s.size() && at(p) != '\n')
        ++p;
      continue;
    }
    if (tail.starts_with("/*")) {
      auto end = s.find("*/", p + 2);
      if (end == s.npos)
        bad(loc, "unterminated block comment");
      p = end + 2;
      space = true;
      continue;
    }
    // Encoding prefixes precede both ordinary and raw string delimiters.
    size_t q = p;
    if (tail.starts_with("u8"))
      q += 2;
    else if (at(q) == 'u' || at(q) == 'U' || at(q) == 'L')
      ++q;
    bool raw = at(q) == 'R' && at(q + 1) == '"';
    if (raw)
      ++q;
    if (at(q) == '\'' || at(q) == '"') {
      char delimiter = s[q];
      string literal;
      if (raw) {
        // Restore physical line splices inside the quotes of raw strings.
        auto begin = input.pos[q].offset + 1;
        auto open = input.raw.find('(', begin);
        if (open == string::npos || open - begin > 16)
          bad(loc, "invalid raw string delimiter");
        string tag = input.raw.substr(begin, open - begin);
        if (tag.find_first_of("\\) \t\n\f\v") != string::npos)
          bad(loc, "invalid raw string delimiter");
        auto end = input.raw.find(")" + tag + "\"", open + 1);
        if (end == string::npos)
          bad(loc, "unterminated raw string");
        end += tag.size() + 2;
        literal = string(s.substr(start, q - start + 1)) +
                  input.raw.substr(begin, end - begin);
        p = q + 1;
        while (p < s.size() && input.pos[p].offset < end)
          ++p;
      } else {
        p = q + 1;
        while (p < s.size() && at(p) != delimiter && at(p) != '\n') {
          if (at(p) == '\\' && p + 1 < s.size())
            ++p;
          ++p;
        }
        if (at(p) != delimiter)
          bad(loc, "unterminated literal");
        ++p;
        literal = s.substr(start, p - start);
      }
      if (alpha(at(p)) || ucn(p))
        literal += id();
      token(delimiter == '"' ? Kind::String : Kind::Character,
            std::move(literal));
      continue;
    }
    if (alpha(at(p)) || ucn(p)) {
      token(Kind::Id, id());
      continue;
    }
    if (digit(at(p)) || (at(p) == '.' && digit(at(p + 1)))) {
      ++p;
      while (p < s.size()) {
        if (word(s[p]) || s[p] == '.')
          ++p;
        else if (s[p] == '\'' && word(at(p + 1)))
          p += 2;
        else if ((s[p] == '+' || s[p] == '-') &&
                 string_view("pPeE").contains(s[p - 1]))
          ++p;
        else
          break;
      }
      token(Kind::Number, string(s.substr(start, p - start)));
      continue;
    }
    constexpr string_view multi[] = {
        "%:%:", "<=>", "<<=", ">>=", "->*", "...", "::", ".*", "->",
        "++",   "--",  "<<",  ">>",  "<=",  ">=",  "==", "!=", "&&",
        "||",   "*=",  "/=",  "%=",  "+=",  "-=",  "&=", "^=", "|=",
        "##",   "<:",  ":>",  "<%",  "%>",  "%:"};
    int n = 1;
    if (!tail.starts_with("<::") || at(p + 3) == ':' || at(p + 3) == '>')
      for (auto m : multi)
        if (tail.starts_with(m)) {
          n = m.size();
          break;
        }
    token(Kind::Punct, string(s.substr(p, n)));
    p += n;
  }
  return result;
}
string alternative(string_view word) {
  constexpr std::pair<string_view, string_view> pairs[] = {
      {"and", "&&"},   {"and_eq", "&="}, {"bitand", "&"},  {"bitor", "|"},
      {"compl", "~"},  {"not", "!"},     {"not_eq", "!="}, {"or", "||"},
      {"or_eq", "|="}, {"xor", "^"},     {"xor_eq", "^="}, {"<:", "["},
      {":>", "]"},     {"<%", "{"},      {"%>", "}"},      {"%:", "#"},
      {"%:%:", "##"}};
  for (auto [key, value] : pairs)
    if (word == key)
      return string(value);
  return string(word);
}
string render(const Tokens &ts, bool keep_space) {
  string result;
  for (auto &t : ts) {
    if (t.kind == Kind::End || t.kind == Kind::Empty)
      continue;
    if (t.kind == Kind::Newline) {
      result += '\n';
      continue;
    }
    if ((!keep_space || t.space) && !result.empty() && result.back() != '\n')
      result += ' ';
    result += t.text;
  }
  return result;
}
string string_literal(string_view bytes) {
  string s = "\"";
  for (unsigned char c : bytes) {
    if (c == '"' || c == '\\') {
      s += '\\';
      s += char(c);
    } else if (c < 32 || c == 127) {
      s += '\\';
      s += char('0' + (c >> 6));
      s += char('0' + ((c >> 3) & 7));
      s += char('0' + (c & 7));
    } else
      s += char(c);
  }
  return s + '"';
}
Quoted decode(const Token &t, Dialect d) {
  string_view text = t.text;
  auto first = text.find_first_of("\"'");
  if (first == text.npos)
    bad(t.loc, "expected quoted literal");
  auto end = text.find_last_of(text[first]);
  if (end == first)
    bad(t.loc, "unclosed literal");
  Quoted q;
  q.prefix = text.substr(0, first);
  q.suffix = text.substr(end + 1);
  bool raw = q.prefix.ends_with('R');
  if (raw) {
    q.prefix.pop_back();
    auto open = text.find('(', first + 1);
    end -= open - first;
    first = open;
  }
  auto s = text.substr(first + 1, end - first - 1);
  size_t p = 0;
  while (p < s.size()) {
    uint32_t cp;
    bool numeric = false;
    if (raw || s[p] != '\\')
      cp = codepoint(s, p, t.loc);
    else {
      if (++p >= s.size())
        bad(t.loc, "missing escape");
      char c = s[p++];
      switch (c) {
      case 'a':
        cp = 7;
        break;
      case 'b':
        cp = 8;
        break;
      case 'f':
        cp = 12;
        break;
      case 'n':
        cp = 10;
        break;
      case 'r':
        cp = 13;
        break;
      case 't':
        cp = 9;
        break;
      case 'v':
        cp = 11;
        break;
      case '?':
      case '\\':
      case '"':
      case '\'':
        cp = c;
        break;
      case 'x':
      case 'o':
      case 'u':
      case 'U':
        numeric = c == 'x' || c == 'o';
        cp = numeric_escape(s, p, t.loc, d, c);
        break;
      default:
        if (c < '0' || c > '7')
          bad(t.loc, "unsupported escape sequence");
        --p;
        numeric = true;
        cp = numeric_escape(s, p, t.loc, d, 'O');
      }
    }
    q.units.push_back(cp);
    if (numeric) {
      q.numeric_escape = true;
      if (cp > 255 && (q.prefix.empty() || q.prefix == "u8"))
        bad(t.loc, "numeric escape exceeds character width");
      q.bytes += char(cp);
    } else
      q.bytes += utf8(cp);
  }
  if (t.kind == Kind::Character && q.units.empty())
    bad(t.loc, "empty character literal");
  return q;
}
Integer integer_literal(const Token &t, Dialect d) {
  string_view s = t.text;
  int base = 10;
  if (s.starts_with("0x") || s.starts_with("0X")) {
    base = 16;
    s.remove_prefix(2);
  } else if (s.starts_with("0b") || s.starts_with("0B")) {
    base = 2;
    s.remove_prefix(2);
  } else if (s.starts_with('0'))
    base = 8;
  string digits;
  auto valid = [&](char c) {
    return base == 16 ? hex(c) : c >= '0' && c < '0' + base;
  };
  while (!s.empty()) {
    if (valid(s[0]))
      digits += s[0];
    else if (s[0] == '\'' && !digits.empty() && s.size() > 1 && valid(s[1])) {
    } else
      break;
    s.remove_prefix(1);
  }
  uint64_t value;
  auto r = std::from_chars(digits.data(), digits.data() + digits.size(), value,
                           base);
  if (r.ec != std::errc{})
    bad(t.loc, "invalid or out-of-range integer literal '" + t.text + "'");
  bool u = false;
  int length = 0;
  while (!s.empty()) {
    char c = s.front();
    s.remove_prefix(1);
    if ((c == 'u' || c == 'U') && !u)
      u = true;
    else if ((c == 'l' || c == 'L') && !length) {
      length = 1;
      if (s.starts_with(c)) {
        s.remove_prefix(1);
        ++length;
      }
    } else if ((c == 'z' || c == 'Z') && !length) {
      if (d.year < 23)
        bad(t.loc, "size suffix requires C++23");
      length = 3;
    } else
      bad(t.loc, "invalid integer literal '" + t.text + "'");
  }
  if (base == 10 && !u && value > INT64_MAX)
    bad(t.loc, "signed decimal literal is too large");
  return {value, base, u, length};
}
} // namespace cf::front
