#include "front/dependent.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <cctype>
#include <climits>

namespace cf::front {
string_view DependentValue::integral_name(K kind) {
  switch (kind) {
  case K::Bool:
    return "bool";
  case K::Char:
    return "char";
  case K::SChar:
    return "signed char";
  case K::UChar:
    return "unsigned char";
  case K::Char8:
    return "char8_t";
  case K::Char16:
    return "char16_t";
  case K::Char32:
    return "char32_t";
  case K::WChar:
    return "wchar_t";
  case K::Short:
    return "short";
  case K::UShort:
    return "unsigned short";
  case K::Int:
    return "int";
  case K::UInt:
    return "unsigned int";
  case K::Long:
    return "long";
  case K::ULong:
    return "unsigned long";
  case K::LLong:
    return "long long";
  case K::ULLong:
    return "unsigned long long";
  default:
    return {};
  }
}

std::optional<K> DependentValue::integral_kind(string_view name) {
  for (int k = int(K::Bool); k <= int(K::ULLong); ++k)
    if (integral_name(K(k)) == name)
      return K(k);
  return std::nullopt;
}

bool DependentValue::signed_kind(K kind) {
  return kind == K::SChar || kind == K::Short || kind == K::Int ||
         kind == K::Long || kind == K::LLong;
}

Json DependentValue::json() const {
  auto site = loc;
  site.site = 0;
  Json result{{"location", site.json()}};
  if (parameter) {
    result["kind"] = "value-parameter";
    result["index"] = int(*parameter);
  } else if (!left) {
    if (literal_kind == K::Bool) {
      result["kind"] = "bool";
      result["value"] = literal != 0;
    } else if (literal_kind == K::Int && literal <= uint64_t(INT32_MAX)) {
      result["kind"] = "integer";
      result["value"] = int(literal);
    } else {
      result["kind"] = "integer";
      result["type"] = integral_name(literal_kind);
      result["value"] = signed_kind(literal_kind) ? to_string(int64_t(literal))
                                                  : to_string(literal);
    }
  } else {
    result["kind"] = right ? "binary" : "unary";
    result["operator"] = op;
    result["left"] = left->json();
    if (right)
      result["right"] = right->json();
  }
  return result;
}

bool DependentValue::operation(string_view op, bool unary) {
  if (op == "+" || op == "-")
    return true;
  if (unary)
    return op == "~" || op == "!";
  return op == "*" || op == "/" || op == "%" || op == "^" || op == "|" ||
         op == "&" || op == "<<" || op == ">>" || op == "<" || op == "<=" ||
         op == ">" || op == ">=" || op == "==" || op == "!=" || op == "&&" ||
         op == "||";
}

// Stay within the integral constant domain where built-in operators determine
// types and values without user-defined overloads or ADL obligations.
bool DependentValue::supported(const TemplateParam &param) {
  return !param.type && param.value_type && param.value_type->plain->integral();
}

namespace {
struct ValueReader {
  Context &ctx;
  const Template &def;
  std::span<const Token> input;
  size_t count = 0;

  const Token &next() {
    const auto &token = input.front();
    input = input.subspan(1);
    return token;
  }

  ValuePattern primary(unsigned depth) {
    // Bound both the expression stack and the serialized operator tree.
    if (input.empty() || depth >= 64 || ++count > 64)
      return {};
    auto &token = next();
    if (token.is("(")) {
      auto inner = expression(1, depth + 1);
      if (!inner || input.empty() || !next().is(")"))
        return {};
      return inner;
    }
    auto node = std::make_shared<DependentValue>();
    node->loc = token.loc;
    if (DependentValue::operation(token.text, true)) {
      node->op = token.text;
      node->left = primary(depth + 1);
      if (!node->left)
        return {};
    } else if (token.is("true") || token.is("false")) {
      node->literal_kind = K::Bool;
      node->literal = token.is("true") ? 1 : 0;
    } else if (token.id()) {
      auto p = std::ranges::find(def.params, token.text, &TemplateParam::name);
      if (p == def.params.end() || p->pack || !DependentValue::supported(*p))
        return {};
      node->parameter = p - def.params.begin();
    } else if (token.kind == Kind::Number) {
      bool hex = token.text.starts_with("0x") || token.text.starts_with("0X");
      if (token.text.find_first_of(hex ? ".pP" : ".eE") != string::npos)
        return {};
      // Reuse the compiler's own integer literal parser so bases, suffixes,
      // digit separators, and C++23 size suffixes agree with expressions.
      try {
        auto parsed = integer_literal(token, ctx.opt.dialect);
        auto type = ctx.types.integer(parsed, token.loc);
        node->literal_kind = type->k;
        node->literal = parsed.value;
      } catch (const Error &) {
        return {};
      }
    } else
      return {};
    return node;
  }

  ValuePattern expression(int min, unsigned depth) {
    auto left = primary(depth);
    while (left && !input.empty()) {
      const auto &op = input.front();
      int prec = precedence(op.text);
      if (prec < min || !DependentValue::operation(op.text, false))
        break;
      next();
      auto right = expression(prec + 1, depth + 1);
      if (!right)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = op.loc;
      node->op = op.text;
      node->left = std::move(left);
      node->right = std::move(right);
      left = std::move(node);
    }
    return left;
  }
};
} // namespace

ValuePattern DependentValue::parse(Context &ctx, const Template &def,
                                   std::span<const Token> tokens) {
  ValueReader reader{ctx, def, tokens};
  auto value = reader.expression(1, 0);
  return reader.input.empty() ? value : nullptr;
}

Result<Expr>
DependentValue::substitute(Context &ctx, const Template &def,
                           const Scope &scope,
                           const vector<TemplateArgument> *bindings) const {
  Parser p(ctx, {});
  auto form = [&](auto &&self, const DependentValue &node) -> Result<Expr> {
    if (node.parameter) {
      auto index = *node.parameter;
      Expr value = nullptr;
      if (bindings) {
        if (index < bindings->size())
          value = (*bindings)[index].value;
      } else {
        auto it = scope.vars.find(def.params[index].name);
        if (it != scope.vars.end())
          value = it->second->folded;
      }
      if (!value)
        return failure("unbound constant template parameter", "E.template",
                       node.loc);
      return value;
    }
    if (!node.left) {
      auto e =
          ctx.literal(node.loc, ctx.types[node.literal_kind], node.literal);
      e->integer_literal = node.literal_kind != K::Bool;
      return e;
    }
    auto left = self(self, *node.left);
    if (!left)
      return left;
    if (!node.right)
      return p.unary(node.op, *left, node.loc);
    auto right = self(self, *node.right);
    if (!right)
      return right;
    return p.binary(node.op, *left, *right, node.loc);
  };
  return form(form, *this);
}
} // namespace cf::front
