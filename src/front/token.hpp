#pragma once
#include "base/observe.hpp"

namespace cf::front {
enum class Kind { Id, Number, Character, String, Punct, Newline, End, Empty };
struct Token {
  Kind kind = Kind::End;
  string text;
  Loc loc;
  bool space = false;
  bool library_body : 1 = false;
  // A direct initializer can become token-empty after substitution.
  bool pack_initializer : 1 = false;
  // The opening delimiter retains a pack expansion even when the
  // replacement list is empty or contains only fixed-type expressions.
  bool expanded_pack : 1 = false;
  // Preserve parameter occurrences when nested templates and packs are
  // replayed.
  bool template_parameter = false;
  // Effective #pragma pack at expansion, also for delayed class bodies.
  uint8_t packing = 0;
  // Namespace function visibility when this template pattern was saved.
  unsigned lookup_epoch = 0;
  // A preprocessed '<' in a multi-unit source definition. Copies
  // preserve its occurrence even when a macro repeats a location.
  unsigned template_site = 0;
  // One-based position in the class pattern during pack expansion.
  // Delimiters survive even when an empty pack erases the entire list.
  unsigned class_position = 0;
  // Distinguish repeated expansions of one header in a translation unit.
  // Replay maps this local number to a matching expansion in the importer.
  unsigned inclusion = 0;
  bool is(string_view word) const { return text == word; }
  bool id() const { return kind == Kind::Id; }
  // Object qualifiers do not supply a type or a declarator name.
  // Windows x64 normalizes _unaligned after preprocessing.
  bool object_qualifier() const {
    return is("const") || is("volatile") || is("__unaligned");
  }
  // Substitution can leave the same spelling as an ordinary type-id.
  // Keep unresolved declarators conservative until they have a binding.
  bool dependent_component() const {
    return template_parameter || is("auto") || is("decltype") ||
           is("typename") || is("...");
  }
  Json json() const;
};
using Tokens = vector<Token>;
Tokens lex(string_view text, string path, Dialect dialect,
           SourceMap *sites = nullptr, const CancelCheck *cancel = nullptr);
string render(const Tokens &ts, bool keep_space = false,
              bool preserve_packing = false);
inline bool valid_packing(int n) {
  return n == 1 || n == 2 || n == 4 || n == 8 || n == 16;
}
string alternative(string_view word);
bool keyword(const string &word);
string string_literal(string_view bytes);
struct Quoted {
  string prefix, bytes, suffix;
  vector<uint32_t> units;
  bool numeric_escape = false;
  uint32_t largest_escape = 0;
};
Quoted decode(const Token &t, Dialect d);
struct Character {
  string prefix, suffix;
  uint64_t bits;
  bool unsign, multi;
};
Character character_literal(const Token &t, Dialect d, Target target);
struct Integer {
  uint64_t value;
  int base;
  bool unsign;
  int length; // 0, long, long long or size suffix
  int width = 0; // Explicit Microsoft i8/i16/i32/i64 suffix.
};
int ms_integer_width(string_view suffix);
Integer integer_literal(const Token &t, Dialect d, bool ms_extensions);
} // namespace cf::front
