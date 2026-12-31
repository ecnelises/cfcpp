#pragma once
#include "front/match.hpp"

namespace cf::front {
// Shared token navigation for capture analysis and template definition lookup.
// Both must end a control declaration's scope after its entire substatement.
struct StatementRange {
  std::span<const Token> tokens;
  std::span<const size_t> ends;

  static vector<size_t> matching(std::span<const Token> tokens) {
    vector<size_t> stack;
    vector<size_t> ends(tokens.size(), tokens.size());
    for (size_t i = 0; i < tokens.size(); ++i) {
      auto &t = tokens[i];
      if (t.is("(") || t.is("[") || t.is("{"))
        stack.push_back(i);
      else if ((t.is(")") || t.is("]") || t.is("}")) && !stack.empty()) {
        ends[stack.back()] = i;
        stack.pop_back();
      }
    }
    return ends;
  }

  bool at(size_t i, string_view word) const {
    return i < tokens.size() && tokens[i].is(word);
  }

  size_t after(size_t i) const {
    if (i >= tokens.size())
      return tokens.size();
    if (at(i, "(") || at(i, "[") || at(i, "{"))
      return ends[i] < tokens.size() ? ends[i] + 1 : tokens.size();
    return i + 1;
  }

  size_t attributes(size_t i) const {
    while (at(i, "[") && at(i + 1, "["))
      i = after(i);
    return i;
  }

  size_t delimiter(size_t start, size_t end, string_view mark) const {
    for (auto i = start; i < end; i = after(i))
      if (at(i, mark))
        return i;
    return end;
  }

  // Return the first token outside a substatement, including the else
  // belonging to an unbraced if. Keep the walk iterative for nested loops.
  size_t statement_end(size_t i) const {
    vector<bool> tails;
    while ((i = attributes(i)) < tokens.size()) {
      if (at(i, "template") && at(i + 1, "for"))
        ++i;
      if (at(i, "if")) {
        tails.push_back(true);
        ++i;
        if (at(i, "constexpr") || at(i, "!"))
          ++i;
        i = after(i);
        continue;
      }
      if (at(i, "for") || at(i, "switch") || at(i, "while")) {
        i = after(i + 1);
        continue;
      }
      if (at(i, "do")) {
        tails.push_back(false);
        ++i;
        continue;
      }
      if (at(i, "{"))
        i = after(i);
      else if (at(i, "try") && at(i + 1, "{")) {
        i = after(i + 1);
        while (at(i, "catch") && at(i + 1, "("))
          i = after(after(i + 1));
      } else {
        i = delimiter(i, tokens.size(), ";");
        if (i == tokens.size())
          return i;
        ++i;
      }
      bool more = false;
      while (!tails.empty()) {
        bool selection = tails.back();
        tails.pop_back();
        if (selection) {
          if (at(i, "else")) {
            ++i;
            more = true;
            break;
          }
        } else if (at(i, "while") && at(i + 1, "(")) {
          i = after(i + 1);
          if (at(i, ";"))
            ++i;
        }
      }
      if (!more)
        return i;
    }
    return tokens.size();
  }
};

// Keep the token order until we have bound names in nested scopes. Moving
// an assertion out of a lambda or block would lose its surrounding bindings.
// Scan ordinary uses first so that they can justify an earlier assertion.
struct LexicalUses {
  enum Use { Hidden, Body, Predicate };
  Tokens tokens;
  vector<Use> uses;
  vector<bool> shadowed;
  vector<size_t> ends, order;
  size_t predicate_start = 0;
  bool has_lambda = false;

  explicit LexicalUses(const Tokens &body, const Tokens &qualifiers = {})
      : tokens(body) {
    tokens.insert(tokens.end(), qualifiers.begin(), qualifiers.end());
    uses.resize(tokens.size(), Hidden);
    shadowed.resize(tokens.size());
    for (size_t i = 0; i < body.size(); ++i)
      uses[i] = Body;
    ends = StatementRange::matching(tokens);
    for (size_t i = body.size(); i < tokens.size(); ++i)
      if (tokens[i].is("pre") || tokens[i].is("post"))
        i = assertion(i);
      else if (tokens[i].is("("))
        i = ends[i];
    for (size_t i = 0; i < tokens.size(); ++i) {
      if (tokens[i].is("contract_assert"))
        assertion(i);
      if (tokens[i].is("[") && ends[i] < tokens.size())
        nested_lambda(i, ends[i]);
      if ((tokens[i].is("requires") || tokens[i].is("catch")) &&
          at(i + 1, "(")) {
        auto end = ends[i + 1];
        if (at(end + 1, "{"))
          parameters(i + 1, end, ends[end + 1]);
      }
    }
    block_locals();
  }

  void order_captures() {
    // These operands do not cause an implicit capture. In particular,
    // typeid cannot be treated this way ([expr.prim.lambda.capture]).
    for (size_t i = 0; i < tokens.size(); ++i) {
      bool size = at(i, "sizeof");
      if (size || at(i, "decltype") || at(i, "noexcept") || at(i, "alignof")) {
        if (at(i + 1, "(") && ends[i + 1] < tokens.size()) {
          auto last = ends[i + 1];
          while (i < last)
            uses[++i] = Hidden;
        } else if (size && i + 1 < tokens.size() && tokens[i + 1].id())
          uses[++i] = Hidden;
      } else if (at(i, "requires")) {
        auto open = i + 1;
        if (at(open, "("))
          open = ends[open] + 1;
        if (at(open, "{") && ends[open] < tokens.size()) {
          auto last = ends[open];
          while (i < last)
            uses[++i] = Hidden;
        }
      }
    }
    for (size_t i = 1; i < tokens.size(); ++i)
      if (uses[i] == Body && !shadowed[i])
        order.push_back(i);
    predicate_start = order.size();
    for (size_t i = 1; i < tokens.size(); ++i)
      if (uses[i] == Predicate && !shadowed[i])
        order.push_back(i);
  }

  bool at(size_t i, string_view word) const {
    return i < tokens.size() && tokens[i].is(word);
  }

  size_t assertion(size_t start) {
    auto open = start + 1;
    while (at(open, "["))
      open = ends[open] + 1;
    if (!at(open, "(") || ends[open] == tokens.size())
      return start;
    auto last = ends[open];
    for (size_t j = start; j <= last; ++j)
      uses[j] = j > open ? Predicate : Hidden;
    auto result = open + 1;
    if (tokens[start].is("post") && result < last && tokens[result].id()) {
      auto colon = result + 1;
      while (at(colon, "["))
        colon = ends[colon] + 1;
      if (at(colon, ":"))
        hide(result, result, last);
    }
    return last;
  }

  void hide(size_t id, size_t first, size_t last) {
    shadowed[id] = true;
    for (size_t j = first; j < last; ++j)
      if (tokens[j].is(tokens[id].text))
        shadowed[j] = true;
  }

  std::span<const Token> inside(size_t open, size_t end) const {
    return std::span<const Token>(tokens).subspan(open + 1, end - open - 1);
  }

  // A local value can be shadowed by a parenthesized parameter name.
  // Limit this extra spelling to capture analysis. An unnamed function
  // parameter type T(U) must retain U for template signature matching.
  static size_t binding(std::span<const Token> part) {
    auto id = parameter_id(part);
    if (id != part.size() || id < 4)
      return id;
    for (size_t i = 2; i + 1 < part.size(); ++i) {
      if (part[i - 1].is("="))
        break;
      if (part[i - 1].is("(") && part[i + 1].is(")") &&
          (i + 2 == part.size() || part[i + 2].is("=")) &&
          !part[i - 2].is("decltype") && !part[i - 2].is("noexcept") &&
          !part[i - 2].is("sizeof") && part[i].id() && !keyword(part[i].text))
        return i;
    }
    return id;
  }

  void parameters(size_t open, size_t end, size_t last) {
    for (auto part : split_argument_views(inside(open, end))) {
      auto id = binding(part);
      if (at(open, "<") && part.size() >= 2 &&
          (part.front().is("class") || part.front().is("typename"))) {
        auto name = part[1].is("...") ? 2u : 1u;
        if (name < part.size() && part[name].id() &&
            (name + 1 == part.size() || part[name + 1].is("=")))
          id = name;
      }
      if (id == part.size())
        continue;
      auto first = size_t(part.data() - tokens.data()) + id;
      hide(first, first, last);
    }
  }

  void nested_lambda(size_t begin, size_t close) {
    auto pos = close + 1;
    if (at(pos, "<")) {
      int depth = 1;
      while (++pos < tokens.size()) {
        auto &t = tokens[pos];
        if (t.is("(") || t.is("[") || t.is("{"))
          pos = ends[pos];
        else if (t.is("<"))
          ++depth;
        else if (t.is(">") || t.is(">>")) {
          depth -= t.is(">>") ? 2 : 1;
          if (depth <= 0) {
            ++pos;
            break;
          }
        }
      }
    }
    auto open = pos;
    if (at(pos, "("))
      pos = ends[pos] + 1;
    while (pos < tokens.size() && !at(pos, "{")) {
      auto &t = tokens[pos];
      if (t.is("pre") || t.is("post")) {
        auto last = assertion(pos);
        if (last == pos)
          return;
        pos = last + 1;
      } else if (t.is("mutable") || t.is("constexpr") || t.is("consteval") ||
                 t.is("static") || t.is("noexcept")) {
        if (tokens[pos++].is("noexcept") && at(pos, "("))
          pos = ends[pos] + 1;
      } else if (t.is("->") || t.is("requires")) {
        ++pos;
        while (pos < tokens.size() && !at(pos, "{") && !at(pos, "pre") &&
               !at(pos, "post") && !at(pos, "requires")) {
          if (at(pos, ";") || at(pos, "}") || at(pos, ")") || at(pos, "]"))
            return;
          if (at(pos, "(") || at(pos, "["))
            pos = ends[pos];
          ++pos;
        }
      } else
        return;
    }
    if (!at(pos, "{") || ends[pos] == tokens.size())
      return;
    has_lambda = true;
    auto last = ends[pos];
    if (at(close + 1, "<") && open > close + 2)
      parameters(close + 1, open - 1, last);
    if (at(open, "("))
      parameters(open, ends[open], last);
    // [expr.prim.lambda.capture] The initializer still sees the enclosing
    // scope, including an outer variable with the very same spelling.
    for (auto part : split_argument_views(inside(begin, close))) {
      if (!part.empty() && part.front().is("&"))
        part = part.subspan(1);
      if (!part.empty() && part.front().is("..."))
        part = part.subspan(1);
      if (part.size() >= 2 && part[0].id() &&
          (part[1].is("=") || part[1].is("(") || part[1].is("{")))
        hide(size_t(part.data() - tokens.data()), close + 1, last);
    }
  }

  StatementRange statements() const { return {tokens, ends}; }

  // Recognize a declaration only when its type is unambiguous. In
  // particular a * b may be multiplication. A range declaration takes
  // effect after the initializer, which can refer to the outer name.
  void declaration(size_t first, size_t end, size_t last, size_t range = 0) {
    auto id = statements().attributes(first);
    bool type = false, deduced = false;
    while (id < end) {
      auto &t = tokens[id];
      if (t.is("auto")) {
        type = true;
        deduced = true;
      } else if (t.is("bool") || t.is("char") || t.is("char8_t") ||
                 t.is("char16_t") || t.is("char32_t") || t.is("wchar_t") ||
                 t.is("short") || t.is("int") || t.is("long") ||
                 t.is("signed") || t.is("unsigned") || t.is("float") ||
                 t.is("double") || t.is("void"))
        type = true;
      else if (!type && t.id() && !keyword(t.text)) {
        while (id + 2 < end && at(id + 1, "::") && tokens[id + 2].id())
          id += 2;
        if (id + 1 >= end || !tokens[id + 1].id())
          return;
        type = true;
      } else if (!t.is("const") && !t.is("volatile") && !t.is("static") &&
                 !t.is("constexpr") && !t.is("thread_local") &&
                 !(type && (t.is("*") || t.is("&") || t.is("&&"))))
        break;
      ++id;
    }
    if (!type || id >= end)
      return;
    if (deduced && at(id, "[") && ends[id] < end) {
      auto close = ends[id];
      for (auto part : split_argument_views(inside(id, close))) {
        if (!part.empty() && part.front().is("..."))
          part = part.subspan(1);
        if (!part.empty() && part.front().id() && !keyword(part.front().text))
          hide(size_t(part.data() - tokens.data()), range ? range : close + 1,
               last);
      }
      return;
    }
    if (!tokens[id].id() || keyword(tokens[id].text))
      return;
    auto parts = std::span<const Token>(tokens).subspan(id, end - id);
    for (auto part : split_argument_views(parts)) {
      auto name = size_t(part.data() - tokens.data());
      auto stop = name + part.size();
      while (name < stop && (at(name, "*") || at(name, "&") || at(name, "&&") ||
                             at(name, "const") || at(name, "volatile")))
        ++name;
      if (name < stop && tokens[name].id() && !keyword(tokens[name].text))
        hide(name, range ? range : name, last);
    }
  }

  // Selection and iteration statements introduce a scope spanning their
  // init-statement, condition and controlled substatements.
  void control(size_t start) {
    bool loop = at(start, "for");
    auto open = start + 1;
    if (at(start, "if") && at(open, "constexpr"))
      ++open;
    if (!at(open, "(") || ends[open] == tokens.size())
      return;
    auto close = ends[open];
    auto last = statements().statement_end(start);
    auto first = open + 1;
    auto semi = statements().delimiter(first, close, ";");
    if (semi != close) {
      declaration(first, semi, last);
      first = semi + 1;
      semi = statements().delimiter(first, close, ";");
    }
    auto colon = loop && semi == close
                     ? statements().delimiter(first, close, ":")
                     : semi;
    declaration(first, colon, last, colon == semi ? 0 : close + 1);
  }

  void block_locals() {
    vector<size_t> groups;
    for (size_t i = 0; i < tokens.size(); ++i) {
      while (!groups.empty() && ends[groups.back()] <= i)
        groups.pop_back();
      if (at(i, "if") || at(i, "switch") || at(i, "for") || at(i, "while"))
        control(i);
      if (!groups.empty() && at(groups.back(), "{") &&
          (at(i - 1, "{") || at(i - 1, ";") || at(i - 1, "}")) &&
          (tokens[i].id() || (at(i, "[") && at(i + 1, "[")))) {
        auto last = ends[groups.back()];
        declaration(i, statements().delimiter(i, last, ";"), last);
      }
      if (at(i, "(") || at(i, "{") || at(i, "["))
        groups.push_back(i);
    }
  }
};
} // namespace cf::front
