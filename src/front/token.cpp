#include "front/token.hpp"
#include "base/utf8.hpp"
#include "front/diagnostic.hpp"
#include "front/unicode.hpp"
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
  auto scalar = read_utf8(s, p);
  if (!scalar)
    bad(loc, scalar.error());
  return *scalar;
}
uint32_t named_escape(string_view s, size_t &p, const Loc &loc, Dialect d) {
  if (d.year < 23)
    fail(loc, "named universal character requires C++23",
         "E.lex.unicode.version");
  if (p == s.size() || s[p] != '{')
    fail(loc, "expected '{' after named character introducer",
         "E.lex.unicode.name");
  auto end = s.find_first_of("}\n", ++p);
  if (end == s.npos || s[end] != '}')
    fail(loc, "unterminated named character", "E.lex.unicode.name");
  auto value = unicode::named_character(s.substr(p, end - p));
  if (!value)
    fail(loc, "unknown Unicode character name", "E.lex.unicode.name");
  p = end + 1;
  return *value;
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
  SourceName file;
  string raw, text;
  struct Point {
    int line, column;
    size_t offset;
  };
  vector<Point> pos;
  vector<size_t> original;
  Source(string_view source, string path, Dialect d, bool map,
         const CancelCheck *cancel)
      : file(std::move(path)) {
    size_t bom = source.starts_with("\xef\xbb\xbf") ? 3 : 0;
    if (source.starts_with("\xef\xbb\xbf"))
      source.remove_prefix(3);
    raw.reserve(source.size());
    for (size_t i = 0; i < source.size(); ++i) {
      if (!(i & 4095))
        poll(cancel, "preprocess");
      if (map)
        original.push_back(bom + i);
      if (source[i] == '\r') {
        raw += '\n';
        if (i + 1 < source.size() && source[i + 1] == '\n')
          ++i;
      } else
        raw += source[i];
    }
    if (map)
      original.push_back(bom + source.size());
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
  Json result{{"kind", names[int(kind)]},
              {"spelling", text},
              {"location", loc.json()},
              {"space", space}};
  if (packing)
    result["packing"] = int(packing);
  return result;
}
Tokens lex(string_view source, string path, Dialect d, SourceMap *sites,
           const CancelCheck *cancel) {
  unsigned file = sites ? sites->file(path, source) : 0;
  Source input(source, std::move(path), d, sites != nullptr, cancel);
  string_view s = input.text;
  Tokens result;
  size_t p = 0;
  auto at = [&](size_t i) { return i < s.size() ? s[i] : '\0'; };
  auto ucn = [&](size_t i) {
    return at(i) == '\\' &&
           (at(i + 1) == 'u' || at(i + 1) == 'U' || at(i + 1) == 'N');
  };
  bool space = false;
  auto id = [&](bool initial = true) {
    auto first = p;
    string text;
    bool non_ascii = false;
    while (p < s.size() && (word(s[p]) || ucn(p))) {
      if (uint8_t(s[p]) < 128 && s[p] != '\\') {
        text += s[p++];
        continue;
      }
      non_ascii = true;
      auto start = p;
      auto loc = input.loc(p);
      uint32_t cp;
      if (ucn(p)) {
        auto kind = s[p + 1];
        p += 2;
        cp = kind == 'N' ? named_escape(s, p, loc, d)
                         : numeric_escape(s, p, loc, d, kind);
        if (cp < 0xa0)
          fail(loc, "basic or control character named outside a literal",
               "E.lex.unicode.basic");
      } else
        cp = codepoint(s, p, loc);
      if (!unicode::identifier(cp, initial && start == first, d.year))
        fail(loc,
             initial && start == first
                 ? "invalid initial character of identifier"
                 : "invalid character in identifier",
             "E.lex.identifier");
      text += utf8(cp);
    }
    if (non_ascii && d.year >= 23) {
      vector<uint32_t> units;
      auto loc = input.loc(first);
      for (size_t pos = 0; pos < text.size();)
        units.push_back(codepoint(text, pos, loc));
      if (!unicode::normalized(units))
        fail(loc, "identifier is not in Unicode normalization form C",
             "E.lex.identifier.nfc");
    }
    return text;
  };
  while (p < s.size()) {
    size_t start = p;
    auto loc = input.loc(start);
    auto tail = s.substr(p);
    auto token = [&](Kind k, string value) {
      if (sites && k != Kind::Newline) {
        size_t end = p > start ? p : start + value.size();
        loc.site = sites->token(file, input.original[input.pos[start].offset],
                                input.original[input.pos[end - 1].offset + 1]);
      }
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
      string spelling;
      spelling += s[p++];
      while (p < s.size()) {
        if (word(s[p]) || ucn(p))
          spelling += id(false);
        else if (s[p] == '.' ||
                 (s[p] == '\'' && word(at(p + 1)) &&
                  (d.year == 20 || uint8_t(at(p + 1)) < 128)) ||
                 ((s[p] == '+' || s[p] == '-') &&
                  string_view("pPeE").contains(s[p - 1])))
          spelling += s[p++];
        else
          break;
      }
      token(Kind::Number, std::move(spelling));
      continue;
    }
    constexpr string_view multi[] = {
        "%:%:", "<=>", "<<=", ">>=", "->*", "...", "::", ".*", "->",
        "++",   "--",  "<<",  ">>",  "<=",  ">=",  "==", "!=", "&&",
        "||",   "*=",  "/=",  "%=",  "+=",  "-=",  "&=", "^=", "|=",
        "##",   "<:",  ":>",  "<%",  "%>",  "%:"};
    size_t n = 1;
    if (d.year >= 26 && (tail.starts_with("^^") || tail.starts_with(":]") ||
                         (tail.starts_with("[:") && at(p + 2) != '>' &&
                          (at(p + 2) != ':' || at(p + 3) == ':'))))
      n = 2;
    else if (!tail.starts_with("<::") || at(p + 3) == ':' || at(p + 3) == '>')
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
string render(const Tokens &ts, bool keep_space, bool preserve_packing) {
  string result;
  int packing = 0;
  for (auto &t : ts) {
    if (t.kind == Kind::End || t.kind == Kind::Empty)
      continue;
    if (t.kind == Kind::Newline) {
      result += '\n';
      continue;
    }
    if (preserve_packing && packing != t.packing) {
      // -E can be compiled again. Emit the resolved state even when the
      // transition came from a macro, an include or a named stack entry.
      if (!result.empty() && result.back() != '\n')
        result += '\n';
      packing = t.packing;
      result += "#pragma pack(";
      if (packing)
        result += to_string(packing);
      result += ")\n";
    }
    if ((!keep_space || t.space) && !result.empty() && result.back() != '\n')
      result += ' ';
    result += t.text;
  }
  return result;
}
// Keep arbitrary diagnostic code units representable in a C string and
// in JSON. Retain complete UTF-8 sequences and escape invalid bytes.
string diagnostic_text(string_view bytes) {
  string text;
  for (size_t i = 0; i < bytes.size();) {
    if (bytes[i] == '\0') {
      text += "\\0";
      ++i;
      continue;
    }
    auto next = i;
    if (read_utf8(bytes, next)) {
      text.append(bytes.substr(i, next - i));
      i = next;
    } else {
      text += "\\x" + hex_bytes(bytes.substr(i++, 1));
    }
  }
  return text;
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
      case 'N':
        cp = named_escape(s, p, t.loc, d);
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
      // A later string may supply the common encoding prefix.
      q.largest_escape = std::max(q.largest_escape, cp);
      q.bytes += char(cp);
    } else
      q.bytes += utf8(cp);
  }
  if (t.kind == Kind::Character && q.units.empty())
    bad(t.loc, "empty character literal");
  return q;
}
Character character_literal(const Token &t, Dialect d, Target target) {
  auto q = decode(t, d);
  bool wide = q.prefix == "L";
  unsigned width = wide              ? 8 * target.wchar_size()
                   : q.prefix == "u" ? 16
                   : q.prefix == "U" ? 32
                                     : 8;
  bool unsign = q.prefix.empty() ? target.unsigned_char()
                                 : !wide || target.unsigned_wchar();
  if (uint64_t(q.largest_escape) >= (uint64_t(1) << width))
    fail(t.loc, "numeric escape exceeds character width", "E.lex.escape");
  uint32_t value = q.units.front();
  // N4861 and N4950 conditionally support an ordinary character
  // occupying multiple code units, with type int. N5050 rejects it.
  bool packed = d.year < 26 && q.prefix.empty() && q.units.size() == 1 &&
                q.bytes.size() > 1;
  bool multi = q.units.size() > 1 || packed;
  if (multi && wide && d.year == 20) {
    value = q.units.back();
    multi = false;
  } else if (multi) {
    if (!q.prefix.empty() || q.units.size() > 4 ||
        (!packed && q.bytes.size() != q.units.size()))
      fail(t.loc, "invalid multicharacter literal", "E.lex.character");
    // Our ordinary multicharacter encoding packs the first byte at
    // the most significant occupied position, independently of endianness.
    value = 0;
    for (unsigned char unit : q.bytes)
      value = (value << 8) | unit;
    width = 32;
    unsign = false;
  }
  if (!q.numeric_escape && !multi &&
      ((width == 8 && value > 0x7f) || (width == 16 && value > 0xffff))) {
    if (d.year == 20 && wide)
      value = '?';
    else
      fail(t.loc, "character does not fit in one code unit", "E.lex.character");
  }
  uint64_t bits = value;
  if (!unsign && (value & (1u << (width - 1))))
    bits |= ~uint64_t(0) << width;
  return {std::move(q.prefix), std::move(q.suffix), bits, unsign, multi};
}
int ms_integer_width(string_view suffix) {
  if (suffix.starts_with('u') || suffix.starts_with('U'))
    suffix.remove_prefix(1);
  if (!suffix.starts_with('i') && !suffix.starts_with('I'))
    return 0;
  suffix.remove_prefix(1);
  return suffix == "8"    ? 8
         : suffix == "16" ? 16
         : suffix == "32" ? 32
         : suffix == "64" ? 64
                          : 0;
}
Integer integer_literal(const Token &t, Dialect d, bool ms_extensions) {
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
  if (int width = ms_extensions ? ms_integer_width(s) : 0) {
    bool unsign = s.front() == 'u' || s.front() == 'U';
    // MSVC first converts to the specified width, even for a decimal
    // constant. The preprocessor also observes this signed value.
    if (width < 64) {
      auto mask = (uint64_t(1) << width) - 1;
      value &= mask;
      if (!unsign && value > (mask >> 1))
        value |= ~mask;
    }
    return {value, base, unsign, 0, width};
  }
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
