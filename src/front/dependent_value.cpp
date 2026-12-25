#include "front/dependent.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <charconv>

namespace cf::front {
Json DependentValue::json() const {
  auto site = loc;
  site.site = 0;
  Json result{{"location", site.json()}};
  if (parameter) {
    result["kind"] = "value-parameter";
    result["index"] = int(*parameter);
  } else if (!left) {
    result["kind"] = "integer";
    result["value"] = literal;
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
  return unary ? op == "~"
               : op == "*" || op == "/" || op == "%" || op == "^" ||
                     op == "|" || op == "&" || op == "<<" || op == ">>";
}

// Stay within a domain where every operand has type int. In particular,
// never discard a user-defined conversion, overload or lookup obligation.
bool DependentValue::supported(const TemplateParam &param) {
  return !param.type && param.value_type && param.value_type->k == K::Int;
}

namespace {
struct ValueReader {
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
    } else if (token.id()) {
      auto p = std::ranges::find(def.params, token.text, &TemplateParam::name);
      if (p == def.params.end() || p->pack || !DependentValue::supported(*p))
        return {};
      node->parameter = p - def.params.begin();
    } else if (token.kind == Kind::Number) {
      // Other bases, widths, suffixes and separators use normal parsing.
      auto &s = token.text;
      if (s.size() > 1 && s.front() == '0')
        return {};
      auto end = s.data() + s.size();
      auto parsed = std::from_chars(s.data(), end, node->literal);
      if (parsed.ec != std::errc{} || parsed.ptr != end)
        return {};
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

ValuePattern DependentValue::parse(const Template &def,
                                   std::span<const Token> tokens) {
  ValueReader reader{def, tokens};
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
    if (!node.left)
      return p.literal(node.loc, node.literal);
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
