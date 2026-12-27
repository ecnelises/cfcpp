#pragma once
#include "front/match.hpp"

namespace cf::front {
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

  explicit LexicalUses(const Tokens &body, const Tokens &qualifiers = {})
      : tokens(body) {
    tokens.insert(tokens.end(), qualifiers.begin(), qualifiers.end());
    uses.resize(tokens.size(), Hidden);
    shadowed.resize(tokens.size());
    for (size_t i = 0; i < body.size(); ++i)
      uses[i] = Body;
    vector<size_t> stack;
    ends.resize(tokens.size(), tokens.size());
    for (size_t i = 0; i < tokens.size(); ++i) {
      auto &t = tokens[i];
      if (t.is("(") || t.is("[") || t.is("{"))
        stack.push_back(i);
      else if ((t.is(")") || t.is("]") || t.is("}")) && !stack.empty()) {
        ends[stack.back()] = i;
        stack.pop_back();
      }
    }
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

  void parameters(size_t open, size_t end, size_t last) {
    for (auto part : split_argument_views(inside(open, end))) {
      auto id = parameter_id(part);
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

  // Recognize simple declarations at block boundaries. In particular,
  // don't interpret an expression such as a * b as a pointer declaration.
  void block_locals() {
    vector<size_t> groups;
    for (size_t i = 0; i < tokens.size(); ++i) {
      while (!groups.empty() && ends[groups.back()] <= i)
        groups.pop_back();
      if (tokens[i].is("(") || tokens[i].is("{") || tokens[i].is("[")) {
        groups.push_back(i);
        continue;
      }
      if (groups.empty() || !at(groups.back(), "{") ||
          !(at(i - 1, "{") || at(i - 1, ";") || at(i - 1, "}")))
        continue;
      size_t id = i;
      bool type = false;
      while (id < tokens.size()) {
        auto &t = tokens[id];
        if ((!type && t.id() && !keyword(t.text) && id + 1 < tokens.size() &&
             tokens[id + 1].id()) ||
            t.is("auto") || t.is("bool") || t.is("char") || t.is("char8_t") ||
            t.is("char16_t") || t.is("char32_t") || t.is("wchar_t") ||
            t.is("short") || t.is("int") || t.is("long") || t.is("signed") ||
            t.is("unsigned") || t.is("float") || t.is("double") || t.is("void"))
          type = true;
        else if (!t.is("const") && !t.is("volatile") && !t.is("static") &&
                 !t.is("constexpr") && !t.is("thread_local") &&
                 !(type && (t.is("*") || t.is("&") || t.is("&&"))))
          break;
        ++id;
      }
      if (type && id < tokens.size() && tokens[id].id() &&
          !keyword(tokens[id].text))
        hide(id, id, ends[groups.back()]);
    }
  }
};
} // namespace cf::front
