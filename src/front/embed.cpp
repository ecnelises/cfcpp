#include "front/pp.hpp"
#include <algorithm>
#include <fstream>

namespace cf::front {
namespace {
[[noreturn]] void invalid(const Loc &loc, string message) {
  fail(loc, std::move(message), "E.cpp.embed");
}

Tokens argument(const Tokens &tokens, size_t &i, const Loc &loc) {
  auto first = ++i;
  vector<char> close{')'};
  for (; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (t.kind != Kind::Punct)
      continue;
    auto spelling = alternative(t.text);
    if (spelling == "(")
      close.push_back(')');
    else if (spelling == "[")
      close.push_back(']');
    else if (spelling == "{")
      close.push_back('}');
    else if (spelling == ")" || spelling == "]" || spelling == "}") {
      if (close.back() != spelling[0])
        invalid(t.loc, "mismatched delimiter in #embed parameter");
      close.pop_back();
      if (close.empty()) {
        auto last = i++;
        return Tokens(tokens.begin() + first, tokens.begin() + last);
      }
    }
  }
  invalid(loc, "unterminated #embed parameter");
}
} // namespace

// [cpp.cond] The query uses the directive's resource search, parameters
// and effective byte count. Only the directive emits tokens or adds a
// dependency on the resource contents.
int Preprocessor::resource(Tokens tokens, const Loc &loc, bool query,
                           int depth) {
  if (opt.dialect.year < 26)
    invalid(loc, "#embed requires C++26");
  if (tokens.empty())
    invalid(loc, "expected a resource name");
  auto direct = tokens[0].is("<") || tokens[0].kind == Kind::String;
  Header h;
  if (direct) {
    h = header(tokens, loc);
    tokens.erase(tokens.begin(), tokens.begin() + h.count);
  }
  // A literal header-name is a single preprocessing token. A resource
  // name formed by macro replacement shares one scan with its parameters.
  in_embed_query = query;
  tokens = expand(tokens, depth);
  in_embed_query = false;
  if (!direct) {
    h = header(tokens, loc);
    tokens.erase(tokens.begin(), tokens.begin() + h.count);
  }

  std::unordered_map<string, Tokens> params;
  bool supported = true;
  for (size_t i = 0; i < tokens.size();) {
    auto key = tokens[i++];
    if (!key.id())
      invalid(key.loc, "expected an #embed parameter name");
    if (i < tokens.size() && tokens[i].is("::")) {
      if (++i == tokens.size() || !tokens[i].id())
        invalid(key.loc, "expected a prefixed #embed parameter name");
      key.text += "::" + tokens[i++].text;
    }
    bool known = key.is("prefix") || key.is("suffix") || key.is("if_empty") ||
                 key.is("limit");
    if (!known) {
      if (!query)
        invalid(key.loc, "unsupported #embed parameter '" + key.text + "'");
      supported = false;
    }
    if (i == tokens.size() || !tokens[i].is("(")) {
      if (known)
        invalid(key.loc, "expected '(' after #embed parameter");
      continue;
    }
    auto arg = argument(tokens, i, key.loc);
    if (known && !params.emplace(key.text, std::move(arg)).second)
      invalid(key.loc, "duplicate #embed parameter '" + key.text + "'");
  }
  uint64_t limit = UINT64_MAX;
  if (auto it = params.find("limit"); it != params.end()) {
    for (auto &t : it->second)
      if (t.is("defined"))
        invalid(t.loc, "'defined' in #embed limit");
    limit = pp_expression(it->second, opt, loc, true);
  }
  auto path = find(h);
  if (path.empty()) {
    if (query)
      return 0;
    invalid(loc, "cannot find resource '" + h.name + "'");
  }
  std::error_code error;
  auto size = fs::file_size(path, error);
  std::ifstream input(path, std::ios::binary);
  if (error || !input)
    invalid(loc, "cannot open resource '" + h.name + "'");
  auto n = std::min<uint64_t>(size, limit);
  if (n > 1000000)
    invalid(loc, "#embed exceeds implementation limit of 1000000 bytes");
  if (query)
    return !supported ? 0 : n ? 1 : 2;
  result.includes.push_back(
      {files.back().string(), path.string(), loc, h.system, true});
  auto &out = result.tokens;
  auto append = [&](const string &key) {
    for (auto &t : params[key])
      out.push_back(std::move(t));
  };
  if (!n)
    append("if_empty");
  else {
    // Read only the requested prefix, including for sparse resources.
    string bytes(n, 0);
    if (!input.read(bytes.data(), n))
      invalid(loc, "embedded resource changed during translation");
    append("prefix");
    for (size_t i = 0; i < n; ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", loc});
      out.push_back({Kind::Number, to_string(uint8_t(bytes[i])), loc});
    }
    append("suffix");
  }
  out.push_back({Kind::Newline, "\n", loc});
  return n ? 1 : 2;
}
} // namespace cf::front
