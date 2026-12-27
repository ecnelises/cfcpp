#include "front/layout.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Keep the token order until we have bound names in nested scopes. Moving
// an assertion out of a lambda or block would lose its surrounding bindings.
// Scan ordinary uses first so that they can justify an earlier assertion.
struct CaptureScan {
  enum Use { Hidden, Body, Predicate };
  Tokens tokens;
  vector<Use> uses;
  vector<bool> shadowed;
  vector<size_t> ends, order;
  size_t predicate_start;

  CaptureScan(const Tokens &body, const Tokens &qualifiers) : tokens(body) {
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
    for (size_t i = 1; i < body.size(); ++i)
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
} // namespace

Record &Parser::begin_closure(const Loc &loc, string_view identity) {
  if (owner && owner->anonymous_union)
    diagnostic(loc, "closure type in an anonymous union", "E.union.anonymous");
  // [expr.prim.lambda.closure] The closure type participates in the
  // linkage names of template specializations, e.g. an erased call thunk.
  // Two units must not merge the first closure from unrelated functions.
  // Corresponding inline definitions use the same enclosing linkage name
  // and a declaration-order ordinal independent of the rest of the unit.
  string context = fn ? fn->symbol : hex_bytes(scope_name());
  if (!fn || fn->unit_local())
    context += "_" + hex_bytes(loc.file) + "_" + to_string(loc.line) + "_" +
               to_string(loc.column);
  if (!identity.empty())
    context += "_" + hex_bytes(identity);
  int occurrence = 0;
  auto &index = fn ? local_static_index : occurrence;
  string id;
  do {
    id = "__lambda_" + to_string(context.size()) + "_" + context + "_" +
         to_string(index++);
  } while (ctx.names.contains(qualify(id)));
  auto &closure = ctx.records.emplace_back(qualify(id), loc);
  closure.lambda = true;
  closure.contract_scope = in_contract || (owner && owner->contract_scope);
  closure.enclosing = owner;
  closure.enclosing_function = fn;
  closure.type = ty.add({K::Record, closure.name});
  closure.type->unit_local =
      ns.contains("__anonymous") || (fn && fn->unit_local()) ||
      (owner && owner->type->unit_local) ||
      (namespace_initializer && namespace_initializer->is_static) ||
      (!fn && !owner && !namespace_initializer && identity.empty());
  closure.type->record = &closure;
  // Qualified lookup canonicalizes aliases such as decltype(lambda) to
  // the internal closure name before looking up operator().
  ctx.names[closure.name] = closure.type;
  return closure;
}

void Parser::add_capture(Record &closure, Args &values, const Token &name, Ty t,
                         Expr e) {
  if (t->object() && (e->lvalue || e->xvalue))
    prepare_transfer(t, false, e->xvalue, e->type->is_const, name.loc, e);
  if (closure.field(name.text))
    diagnostic(name.loc, "duplicate lambda capture '" + name.text + "'",
               "E.lambda.capture");
  auto field = ctx.variable(name.text, t, name.loc, Storage::Field);
  field->owner = &closure;
  int align = t->ref() ? 8 : t->align();
  field->offset = int(align_up(closure.size, align));
  closure.size = field->offset + (t->ref() ? 8 : t->size());
  closure.align = std::max(closure.align, align);
  closure.fields.push_back(field);
  values.push_back(e);
}

// Nested closures keep referring to the original enclosing object.
// A copied host is stored directly, whereas a this capture stores a pointer.
Expr Parser::lambda_host(const Loc &loc, bool copy) {
  if (!self)
    diagnostic(loc, "invalid capture of 'this'", "E.lambda.capture");
  Expr host = id_expression(self, loc);
  if (owner && owner->lambda) {
    if (!owner->field("__cf_host"))
      diagnostic(loc, "'this' is not captured by outer lambda",
                 "E.lambda.capture");
    host = named("__cf_host", loc);
    if (!host->type->ptr())
      host = address(host, loc);
  }
  return copy ? deref(host, loc) : host;
}

void Parser::finish_closure(Record &closure) {
  closure.size = int(align_up(std::max(1, closure.size), closure.align));
  complete_special_members(closure);
  closure.complete = true;
  observe_layout(ctx, closure, "lambda");
}

Expr Parser::lambda() {
  Depth depth_guard(*this);
  auto start = need("[");
  auto &closure = begin_closure(start.loc);
  Args values;
  bool predicate_only = false;
  std::unordered_map<string, vector<string>> capture_packs;
  auto capture = [&](const Token &name, Ty t, Expr e) {
    if (predicate_only)
      diagnostic(name.loc,
                 "implicit capture required only by a contract assertion",
                 "E.contract.capture");
    add_capture(closure, values, name, t, e);
  };
  auto capture_this = [&](Token t, bool copy) {
    t.text = "__cf_host";
    auto host = lambda_host(t.loc, copy);
    capture(t, host->type->plain, host);
  };
  auto ordinary = [&](Token t, bool ref) {
    auto v = lookup(t.text);
    if (!v ||
        (v->storage != Storage::Local && v->storage != Storage::Parameter &&
         !(owner && owner->lambda && owner->field(t.text) &&
           v->storage == Storage::Field)))
      diagnostic(t.loc, "'" + t.text + "' is not a capturable variable",
                 "E.lambda.capture");
    auto e = named(t.text, t.loc);
    // A copy introduces a distinct member. A reference still denotes
    // the const view of the captured variable inside the predicate.
    auto type =
        in_contract ? (v->type->ref() ? v->type->elem : v->type) : e->type;
    capture(t, ref ? ty.ref(e->type) : type, e);
  };

  bool has_capture = !is("]");
  closure.captureless = !has_capture;
  char mode = 0;
  if (take("="))
    mode = '=';
  else if (is("&") && (is(",", 1) || is("]", 1))) {
    pop();
    mode = '&';
  }
  if (mode && !fn)
    diagnostic(start.loc, "nonlocal lambda cannot have a capture-default",
               "E.lambda.capture");
  if (!is("]")) {
    if (mode)
      need(",");
    do {
      if (is("this") || (is("*") && is("this", 1))) {
        bool copy = take("*");
        capture_this(pop(), copy);
        continue;
      }
      bool ref = take("&");
      bool pack_init = take("...");
      auto name = identifier();
      if (pack_init) {
        since(20, name.loc, "pack expansion in lambda init-capture");
        if (!is("=") && !is("{") && !is("("))
          diagnostic(name.loc, "expected initializer for pack capture",
                     "E.lambda.capture");
        if (closure.field(name.text) || capture_packs.contains(name.text))
          diagnostic(name.loc, "duplicate lambda capture '" + name.text + "'",
                     "E.lambda.capture");
        Tokens raw;
        bool is_braced = false;
        if (take("=")) {
          is_braced = is("{");
          int paren = 0, bracket = 0, brace = 0;
          while (!done()) {
            const auto &t = peek();
            if (!paren && !bracket && !brace && (t.is(",") || t.is("]")))
              break;
            if (t.is("("))
              ++paren;
            else if (t.is(")"))
              --paren;
            else if (t.is("["))
              ++bracket;
            else if (t.is("]"))
              --bracket;
            else if (t.is("{"))
              ++brace;
            else if (t.is("}"))
              --brace;
            raw.push_back(pop());
          }
        } else if (is("{")) {
          is_braced = true;
          raw = group("{", "}", true);
        } else {
          raw = group("(", ")", false);
        }
        int n = -1;
        for (const auto &t : raw) {
          if (!t.id())
            continue;
          auto *p = pack(t.text);
          if (!p)
            continue;
          if (n >= 0 && int(p->size()) != n)
            diagnostic(t.loc, "parameter packs have unequal lengths",
                       "E.template.pack");
          n = int(p->size());
        }
        if (n < 0)
          diagnostic(name.loc,
                     "pack capture initializer contains no parameter pack",
                     "E.template.pack");
        auto &expanded = capture_packs[name.text];
        size_t base_index = expanded.size();
        for (int k = 0; k < n; ++k) {
          Tokens inst;
          inst.reserve(raw.size());
          for (auto t : raw) {
            if (t.id())
              if (auto *p = pack(t.text))
                t.text = p->at(k);
            inst.push_back(std::move(t));
          }
          Parser sub(ctx, std::move(inst));
          sub.ns = ns;
          sub.owner = owner;
          sub.fn = fn;
          sub.self = self;
          sub.friend_class = friend_class;
          sub.template_depth = template_depth;
          sub.scopes = scopes;
          sub.in_contract = in_contract;
          sub.unevaluated = unevaluated;
          sub.specialization = specialization;
          sub.local_specialization = local_specialization;
          sub.member_access = member_access;
          Expr init = is_braced ? sub.braced() : sub.expression(2);
          if (!sub.done())
            diagnostic(sub.peek().loc,
                       "unexpected token in pack capture initializer",
                       "E.lambda.capture");
          if (init->kind == N::Init && !init->type) {
            if (init->children.size() != 1)
              diagnostic(name.loc, "expected one initializer for capture");
            init = init->arg();
          }
          auto type = ref ? ty.ref(init->type) : ty.decay(init->type);
          Token elem_tok = name;
          elem_tok.text =
              "__cf_cap_" + name.text + "_" + to_string(base_index + k);
          capture(elem_tok, type, initialize(type, init));
          expanded.push_back(elem_tok.text);
        }
        continue;
      }
      if (is("=") || is("{") || is("(")) {
        Expr init;
        if (take("="))
          init = is("{") ? braced() : expression(2);
        else if (is("{"))
          init = braced();
        else {
          need("(");
          init = expression(2);
          need(")");
        }
        if (init->kind == N::Init && !init->type) {
          if (init->children.size() != 1)
            diagnostic(name.loc, "expected one initializer for capture");
          init = init->arg();
        }
        auto type = ref ? ty.ref(init->type) : ty.decay(init->type);
        capture(name, type, initialize(type, init));
      } else {
        if (mode == (ref ? '&' : '='))
          diagnostic(name.loc, "redundant capture with this capture-default",
                     "E.lambda.capture");
        ordinary(name, ref);
      }
    } while (take(","));
  }
  need("]");

  Template def;
  def.name = closure.name + "::operator()";
  def.loc = start.loc;
  def.owner = &closure;
  def.scope = ns;
  if (is("<")) {
    template_parameters(def);
    if (is("requires"))
      add_constraint(def, requires_clause());
  }
  auto loc = start.loc;
  DeclarationAttributes prefix;
  attributes(&prefix);
  prefix.check(DeclTarget::Function);
  if (prefix.no_return)
    since(23, prefix.no_return, "noreturn on a lambda call operator");
  def.no_return = prefix.no_return;
  Tokens parameters;
  if (is("("))
    parameters = group("(", ")");
  else if (!is("{"))
    since(23, loc, "lambda specifiers without a parameter clause");
  bool is_mutable = false, is_static = false, immediate = false;
  bool explicit_constant = false;
  while (is("constexpr") || is("mutable") || is("consteval") || is("static")) {
    if (take("mutable"))
      is_mutable = true;
    else if (take("consteval"))
      immediate = true;
    else if (take("constexpr"))
      explicit_constant = true;
    else if (take("static")) {
      since(23, loc, "static lambda");
      is_static = true;
    } else
      pop();
  }
  bool explicit_object = !parameters.empty() && parameters.front().is("this");
  if (explicit_object) {
    since(23, loc, "explicit object parameter");
    if (is_static || is_mutable)
      diagnostic(loc, "an explicit object lambda cannot be mutable or static",
                 "E.object.lambda");
  }
  if (is_static && (is_mutable || has_capture))
    diagnostic(loc, "static lambda cannot be mutable or have captures",
               "E.lambda.capture");
  size_t begin = pos;
  while (!is("{")) {
    if (is("requires"))
      def.trailing = requires_clause();
    else if (is("("))
      group("(", ")");
    else
      pop();
  }
  Tokens qualifiers(tokens.begin() + begin, tokens.begin() + pos);
  auto body = group("{", "}", true);
  if (mode) {
    // An implicit use of an inherited member can require this before any
    // specialization of a member template has been formed. In nested
    // closures the captured host is still the original enclosing object.
    auto host = owner;
    if (host && host->lambda) {
      auto field = host->field("__cf_host");
      auto type = field ? field->type : nullptr;
      host = type ? (type->ptr() ? type->elem : type)->record : nullptr;
    }
    auto needs_object = [&](const Token &t, Record *record) {
      if (!self || !record || closure.field("__cf_host"))
        return false;
      auto source = member_owner(record, t.text, t.loc);
      if (!source)
        return false;
      if (auto field = source->field(t.text); field && !field->is_base)
        return true;
      auto key = source->name + "::" + t.text;
      if (auto it = ctx.overloads.find(key);
          it != ctx.overloads.end() &&
          std::ranges::any_of(it->second, [](auto f) { return f->method(); }))
        return true;
      auto it = ctx.generic.find(key);
      return it != ctx.generic.end() &&
             std::ranges::any_of(it->second, [](auto def) {
               return def->owner && !def->record && !def->alias &&
                      !def->variable && !def->is_concept && !def->friend_class;
             });
    };
    std::optional<CaptureScan> scan;
    if (ctx.opt.dialect.year >= 26 &&
        (std::ranges::any_of(
             qualifiers, [](auto &t) { return t.is("pre") || t.is("post"); }) ||
         std::ranges::find(body, "contract_assert", &Token::text) !=
             body.end()))
      scan.emplace(body, qualifiers);
    auto &refs = scan ? scan->tokens : body;
    auto count = scan ? scan->order.size() : body.size();
    for (size_t index = scan ? 0 : 1; index < count; ++index) {
      auto i = scan ? scan->order[index] : index;
      predicate_only = scan && index >= scan->predicate_start;
      auto &t = refs[i];
      if (!t.id() || closure.field(t.text) || capture_packs.contains(t.text) ||
          refs[i - 1].is(".") || refs[i - 1].is("->"))
        continue;
      if (refs[i - 1].is("::")) {
        if (host && !closure.field("__cf_host") && i >= 2 && refs[i - 2].id() &&
            (i < 3 || !refs[i - 3].is("&"))) {
          auto base = lookup_type(refs[i - 2].text);
          if (base && base->object() &&
              host->offset_to(base->record, false) >= 0 &&
              needs_object(t, base->record))
            capture_this(t, false);
        }
        continue;
      }
      if (std::ranges::any_of(parameters,
                              [&](const Token &p) { return p.text == t.text; }))
        continue;
      auto v = lookup(t.text);
      if (v &&
          (v->storage == Storage::Local || v->storage == Storage::Parameter ||
           (owner && owner->lambda && owner->field(t.text) &&
            v->storage == Storage::Field)))
        ordinary(t, mode == '&');
      else if (!closure.field("__cf_host") &&
               (t.is("this") || (v && v->storage == Storage::Field) ||
                (!v &&
                 !std::ranges::any_of(
                     scopes,
                     [&](auto &scope) {
                       return scope.using_functions.contains(t.text) ||
                              scope.block_functions.contains(t.text);
                     }) &&
                 needs_object(t, host))))
        capture_this(t, false);
    }
  }
  finish_closure(closure);

  // Keep the defining scope's type aliases and template bindings. Ordinary
  // automatic variables are only reachable through the closure's fields.
  def.environment = scopes;
  for (auto &scope : def.environment) {
    std::erase_if(scope.vars, [&](auto &item) {
      auto v = item.second;
      return closure.field(item.first) || v->storage == Storage::Parameter ||
             v->storage == Storage::Local || v->storage == Storage::Field;
    });
  }
  for (auto &[pname, names] : capture_packs)
    def.environment.back().packs[pname] = {names, false};
  auto &dst = def.body;
  auto word = [&](string s) { dst.push_back({Kind::Id, std::move(s), loc}); };
  auto punct = [&](string s) {
    dst.push_back({Kind::Punct, std::move(s), loc});
  };
  if (def.no_return) {
    punct("[");
    punct("[");
    word("noreturn");
    punct("]");
    punct("]");
  }
  if (is_static)
    word("static");
  bool coroutine_syntax = std::ranges::any_of(body, [](const Token &t) {
    return t.is("co_await") || t.is("co_yield") || t.is("co_return");
  });
  if (immediate || explicit_constant || !coroutine_syntax)
    word(immediate ? "consteval" : "constexpr");
  word("auto");
  word("operator()");
  punct("(");
  dst.insert(dst.end(), parameters.begin(), parameters.end());
  punct(")");
  if (!is_static && !is_mutable && !explicit_object)
    word("const");
  dst.insert(dst.end(), qualifiers.begin(), qualifiers.end());
  dst.insert(dst.end(), body.begin(), body.end());
  invent_parameters(def);
  if (!def.params.empty()) {
    def.capture_lookup(ctx.declarations.epoch);
    auto &saved = ctx.templates.emplace_back(std::move(def));
    ctx.generic[saved.name].push_back(&saved);
  } else {
    Parser p(ctx, std::move(def.body));
    p.ns = ns;
    p.owner = &closure;
    p.template_depth = template_depth;
    p.scopes = std::move(def.environment);
    if (!capture_packs.empty())
      p.expand_packs();
    p.translation_unit();
  }
  auto e = ctx.make(N::Init, loc, closure.type, std::move(values), "lambda");
  e->bits = has_capture;
  return e;
}
Expr Parser::lambda_pointer(Expr e, Ty dest) {
  auto rec = e->type->record;
  auto name = rec->name + "::operator()";
  auto signature = dest->elem;
  Overloads choices;
  if (ctx.generic.contains(name)) {
    Args pattern;
    for (auto t : signature->params) {
      auto arg = ctx.make(N::Literal, e->loc, t->ref() ? t->elem : t);
      arg->lvalue = t->k == K::Ref;
      arg->xvalue = t->k == K::RRef;
      pattern.push_back(arg);
    }
    choices = specialize(name, {}, pattern, e->loc);
  } else
    choices = rec->methods;
  std::erase_if(choices, [](Function *f) { return f->explicit_object(); });
  Function *fn = nullptr;
  for (auto f : choices)
    if (f->result->placeholder())
      require_body(f, e->loc);
  for (auto f : choices)
    if (f->type(ty) == signature ||
        (f->no_throw && ty.signature(f->type(ty), false, false, K::Void,
                                     false) == signature)) {
      if (fn)
        diagnostic(e->loc, "ambiguous lambda-to-function conversion");
      fn = f;
    }
  if (!fn || !rec->captureless)
    diagnostic(e->loc, "cannot convert lambda to '" + dest->name + "'",
               "E.lambda.convert");
  require_body(fn, e->loc);
  if (!fn->conversion && fn->method()) {
    // The closure's non-static call operator has an implicit object
    // parameter. A conversion thunk provides an empty object for it.
    auto &stub = ctx.functions.emplace_back();
    stub.name = stub.symbol = ".Lcf.invoke." + to_string(ctx.unique++);
    stub.loc = e->loc;
    stub.local = stub.defined = true;
    stub.constant = fn->constant;
    stub.immediate = fn->immediate;
    stub.no_throw = fn->no_throw;
    stub.result = fn->result;
    Args args;
    for (auto t : signature->params) {
      auto param = ctx.variable("", t, e->loc, Storage::Parameter);
      stub.params.push_back(param);
      auto arg = ctx.use(param, e->loc);
      if (t->k == K::RRef)
        arg = convert(arg, t, Conversion::Explicit);
      args.push_back(arg);
    }
    auto object = ctx.make(N::Init, e->loc, rec->type, {}, "lambda");
    auto result = invoke(fn, std::move(args), object, e->loc);
    stub.body = ctx.make(N::Return, e->loc, nullptr, {result});
    fn->conversion = &stub;
  }
  auto target = fn->method() ? fn->conversion : fn;
  auto func = ctx.make(N::Function, e->loc, signature, {}, target->name);
  func->fn = target;
  auto pointer = address(func, e->loc);
  // Preserve evaluation of the source expression, even if the object is empty.
  if (e->kind == N::Init || e->kind == N::Name)
    return pointer;
  return ctx.make(N::Binary, e->loc, dest, {e, pointer}, ",");
}
} // namespace cf::front
