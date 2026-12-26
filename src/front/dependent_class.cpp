#include "front/dependent.hpp"
#include "front/layout.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
namespace {
bool parse_paren_value(Context &ctx, const Template &def,
                       std::span<const Token> toks, size_t &pos,
                       ValuePattern &out) {
  if (pos >= toks.size() || !toks[pos].is("("))
    return false;
  int pdepth = 0;
  size_t close = pos;
  while (close < toks.size()) {
    if (toks[close].is("("))
      ++pdepth;
    else if (toks[close].is(")")) {
      if (--pdepth == 0)
        break;
    }
    ++close;
  }
  if (close >= toks.size() || pdepth != 0 || close <= pos + 1)
    return false;
  auto expr =
      DependentValue::parse(ctx, def, toks.subspan(pos + 1, close - pos - 1));
  if (!expr)
    return false;
  out = std::move(expr);
  pos = close + 1;
  return true;
}

bool parse_trailing_ret(std::span<const Token> toks, size_t &pos,
                        size_t &ret_start, size_t &ret_end) {
  if (pos >= toks.size() || !toks[pos].is("->"))
    return false;
  ++pos;
  ret_start = pos;
  int pd = 0, bd = 0, brd = 0;
  while (pos < toks.size() &&
         (pd || bd || brd ||
          (!toks[pos].is("{") && !toks[pos].is("requires") &&
           !toks[pos].is(";")))) {
    if (toks[pos].is("("))
      ++pd;
    else if (toks[pos].is(")") && pd > 0)
      --pd;
    else if (toks[pos].is("["))
      ++bd;
    else if (toks[pos].is("]") && bd > 0)
      --bd;
    else if (toks[pos].is("{"))
      ++brd;
    else if (toks[pos].is("}") && brd > 0)
      --brd;
    ++pos;
  }
  if (pd || bd || brd || pos <= ret_start)
    return false;
  ret_end = pos;
  return true;
}

bool parse_requires_expr(Context &ctx, const Template &def,
                         std::span<const Token> toks, size_t &pos,
                         ValuePattern &out, bool stop_on_colon) {
  if (pos >= toks.size() || !toks[pos].is("requires"))
    return false;
  ++pos;
  size_t start = pos;
  int pd = 0, bd = 0, brd = 0;
  while (pos < toks.size() &&
         (pd || bd || brd ||
          (!toks[pos].is("{") && !toks[pos].is(";") && !toks[pos].is("=") &&
           !(stop_on_colon && toks[pos].is(":"))))) {
    if (toks[pos].is("("))
      ++pd;
    else if (toks[pos].is(")") && pd > 0)
      --pd;
    else if (toks[pos].is("["))
      ++bd;
    else if (toks[pos].is("]") && bd > 0)
      --bd;
    else if (toks[pos].is("{"))
      ++brd;
    else if (toks[pos].is("}") && brd > 0)
      --brd;
    ++pos;
  }
  if (pd || bd || brd || pos <= start)
    return false;
  out = DependentValue::parse(ctx, def, toks.subspan(start, pos - start));
  return bool(out);
}

std::span<const Token> split_param_declarator(const Template &def,
                                              std::span<const Token> decl_part,
                                              string &pname, Loc &ploc,
                                              Tokens &ptype_buf) {
  pname.clear();
  ploc = decl_part.front().loc;
  for (size_t lp = 0; lp < decl_part.size(); ++lp) {
    if (!decl_part[lp].is("("))
      continue;
    size_t rp = lp + 1;
    int pd = 1;
    while (rp < decl_part.size() && pd) {
      if (decl_part[rp].is("("))
        ++pd;
      else if (decl_part[rp].is(")"))
        --pd;
      if (pd)
        ++rp;
    }
    if (pd || rp + 1 >= decl_part.size() || !decl_part[rp + 1].is("[") ||
        rp <= lp + 1)
      continue;
    bool ok = true;
    for (size_t k = lp + 1; k + 1 < rp; ++k) {
      const auto &t = decl_part[k];
      if (!t.is("*") && !t.is("&") && !t.is("&&") && !t.is("const") &&
          !t.is("volatile")) {
        ok = false;
        break;
      }
    }
    const auto &cand = decl_part[rp - 1];
    if (ok && cand.id() && !keyword(cand.text) &&
        std::ranges::find(def.params, cand.text, &TemplateParam::name) ==
            def.params.end()) {
      pname = cand.text;
      ploc = cand.loc;
      ptype_buf.clear();
      ptype_buf.reserve(decl_part.size() - 1);
      for (size_t k = 0; k < decl_part.size(); ++k)
        if (k != rp - 1)
          ptype_buf.push_back(decl_part[k]);
      return ptype_buf;
    }
  }
  if (decl_part.size() >= 2 && decl_part.back().id() &&
      !keyword(decl_part.back().text) &&
      std::ranges::find(def.params, decl_part.back().text,
                        &TemplateParam::name) == def.params.end()) {
    pname = decl_part.back().text;
    ploc = decl_part.back().loc;
    return decl_part.first(decl_part.size() - 1);
  }
  return decl_part;
}
} // namespace

std::shared_ptr<const DependentClass>
DependentClass::parse(Context &ctx, const Template &def,
                      std::span<const Token> override_body,
                      unsigned nest_depth) {
  auto body = override_body.empty() ? std::span(def.body) : override_body;
  bool is_nested = !override_body.empty();
  if ((is_nested ? false : (def.forward || def.owner)) || def.params.empty() ||
      body.size() < 5 || !body.back().is(";") ||
      !body[body.size() - 2].is("}") ||
      !(body[0].is("struct") || body[0].is("class") || body[0].is("union")) ||
      (is_nested ? (!body[1].id() || keyword(body[1].text))
                 : !body[1].is(unqualified(def.name))))
    return {};
  for (size_t pi = 0; pi < def.params.size(); ++pi) {
    const auto &param = def.params[pi];
    bool pack_ok =
        param.pack && pi + 1 == def.params.size() && !param.has_default();
    bool ttp_ok =
        param.template_params && !param.pack &&
        !param.template_params->empty() && param.template_constraint.empty() &&
        std::ranges::all_of(*param.template_params,
                            [](const TemplateParam &tp) {
                              return !tp.pack && !tp.template_params &&
                                     (tp.type || DependentValue::supported(tp));
                            });
    if ((param.pack && !pack_ok) || (param.template_params && !ttp_ok) ||
        (!param.type && !DependentValue::supported(param)))
      return {};
  }
  auto result = std::make_shared<DependentClass>();
  result->loc = body.front().loc;
  result->is_class = body[0].is("class");
  result->is_union = body[0].is("union");
  result->is_final = body[2].is("final");
  auto open = result->is_final ? 3u : 2u;
  if (!result->is_union && open < body.size() && body[open].is(":")) {
    ++open;
    for (;;) {
      if (open >= body.size())
        return {};
      auto base_loc = body[open].loc;
      if (open + 1 < body.size() && body[open].is("[") &&
          body[open + 1].is("["))
        return {};
      Access access = result->is_class ? Access::Private : Access::Public;
      bool is_virtual = false, explicit_access = false;
      while (open < body.size() &&
             (body[open].is("virtual") || body[open].is("public") ||
              body[open].is("protected") || body[open].is("private"))) {
        if (body[open].is("virtual")) {
          if (is_virtual)
            return {};
          is_virtual = true;
        } else {
          if (explicit_access)
            return {};
          explicit_access = true;
          access = body[open].is("public")      ? Access::Public
                   : body[open].is("protected") ? Access::Protected
                                                : Access::Private;
        }
        ++open;
      }
      auto start = open;
      int angle = 0, paren = 0, bracket = 0;
      while (open < body.size()) {
        auto &tok = body[open];
        if (!angle && !paren && !bracket && (tok.is(",") || tok.is("{")))
          break;
        if (tok.is("("))
          ++paren;
        else if (tok.is(")") && paren > 0)
          --paren;
        else if (tok.is("["))
          ++bracket;
        else if (tok.is("]") && bracket > 0)
          --bracket;
        else if (!paren && !bracket && tok.is("<"))
          ++angle;
        else if (!paren && !bracket && tok.is(">") && angle > 0)
          --angle;
        else if (!paren && !bracket && tok.is(">>") && angle > 0)
          angle = angle >= 2 ? angle - 2 : 0;
        ++open;
      }
      if (open == start || open >= body.size() || angle || paren || bracket)
        return {};
      auto base_tokens = body.subspan(start, open - start);
      if (base_tokens.back().is("...") ||
          std::ranges::any_of(base_tokens,
                              [&](auto &w) { return w.is(body[1].text); }))
        return {};
      auto btype = DependentType::parse(ctx, def, base_tokens);
      if (!btype || !btype->layers.empty() || btype->cv.constant ||
          btype->cv.vol ||
          (btype->fixed &&
           (!btype->fixed->object() || btype->fixed->record->is_union)))
        return {};
      result->bases.push_back(
          {std::move(*btype), base_loc, access, is_virtual});
      if (body[open].is(",")) {
        ++open;
        continue;
      }
      break;
    }
  }
  if (open >= body.size() || !body[open].is("{"))
    return {};
  auto members = body.subspan(open + 1, body.size() - open - 3);
  Access current_access = result->is_class ? Access::Private : Access::Public;
  size_t initialized_fields = 0;
  FileSet local{body[1].text};
  vector<string> earlier_fields;
  struct PendingCtorInit {
    string target;
    std::optional<size_t> base_index;
    Loc loc;
    vector<Tokens> arg_tokens;
    bool value_init = false;
    bool delegating = false;
  };
  struct PendingCtor {
    Ctor ctor;
    vector<string> param_names;
    vector<PendingCtorInit> inits;
    Tokens body_tokens;
  };
  vector<PendingCtor> pending_ctors;
  struct PendingDtor {
    SpecialDtor dtor;
    Tokens body_tokens;
  };
  vector<PendingDtor> pending_dtors;
  struct PendingMethod {
    Method method;
    vector<string> param_names;
    Tokens ret_tokens;
  };
  vector<PendingMethod> pending_methods;
  struct PendingMemberTemplate {
    MemberTemplate mt;
    Template combined_def;
    vector<string> param_names;
    std::optional<size_t> method_pack;
    Tokens ret_tokens;
  };
  vector<PendingMemberTemplate> pending_member_templates;
  auto parse_delete_tail = [&](size_t start, string &reason,
                               size_t &next_pos) -> bool {
    if (start + 2 >= members.size() || !members[start].is("=") ||
        !members[start + 1].is("delete"))
      return false;
    size_t k = start + 2;
    reason.clear();
    if (k < members.size() && members[k].is("(")) {
      if (ctx.opt.dialect.year < 26)
        return false;
      ++k;
      if (k >= members.size() || members[k].kind != Kind::String)
        return false;
      while (k < members.size() && members[k].kind == Kind::String) {
        try {
          auto text = decode(members[k], ctx.opt.dialect);
          if (!text.suffix.empty() || !text.prefix.empty() ||
              text.numeric_escape)
            return false;
          reason += text.bytes;
        } catch (const Error &) {
          return false;
        }
        ++k;
      }
      if (k >= members.size() || !members[k].is(")"))
        return false;
      ++k;
    }
    if (k >= members.size() || !members[k].is(";"))
      return false;
    next_pos = k + 1;
    return true;
  };
  auto parse_method_params =
      [&](std::span<const Token> plist, vector<MethodParam> &out_params,
          vector<string> &out_names, bool allow_object_param = false) -> bool {
    FileSet pseen;
    bool saw_default = false;
    while (!plist.empty()) {
      int angle = 0, paren = 0, bracket = 0, brace = 0;
      size_t comma = 0;
      size_t eq = size_t(-1);
      while (comma < plist.size()) {
        auto &tok = plist[comma];
        if (!angle && !paren && !bracket && !brace) {
          if (tok.is(","))
            break;
          if (tok.is("=") && eq == size_t(-1))
            eq = comma;
        }
        if (tok.is("("))
          ++paren;
        else if (tok.is(")") && paren > 0)
          --paren;
        else if (tok.is("["))
          ++bracket;
        else if (tok.is("]") && bracket > 0)
          --bracket;
        else if (tok.is("{"))
          ++brace;
        else if (tok.is("}") && brace > 0)
          --brace;
        else if (!paren && !bracket && !brace && tok.is("<"))
          ++angle;
        else if (!paren && !bracket && !brace && tok.is(">") && angle > 0)
          --angle;
        else if (!paren && !bracket && !brace && tok.is(">>") && angle > 0)
          angle = angle >= 2 ? angle - 2 : 0;
        ++comma;
      }
      auto part = plist.first(comma);
      if (part.empty() || [&]() {
            for (size_t i = 0; i < part.size(); ++i)
              if (part[i].is("...") &&
                  (i + 1 >= part.size() || !part[i + 1].is("[")))
                return true;
            return false;
          }())
        return false;
      bool is_object_param = false;
      if (out_params.empty() && part.front().is("this")) {
        if (!allow_object_param || eq != size_t(-1) || part.size() < 2)
          return false;
        is_object_param = true;
        part = part.subspan(1);
      }
      ValuePattern dval;
      auto decl_part = part;
      if (eq != size_t(-1)) {
        if (eq == 0 || eq + 1 >= part.size())
          return false;
        saw_default = true;
        dval = DependentValue::parse(ctx, def, part.subspan(eq + 1), {}, true);
        if (!dval)
          return false;
        decl_part = part.first(eq);
      } else if (saw_default) {
        return false;
      }
      string pname;
      Loc ploc;
      Tokens ptype_buf;
      auto ptype_span =
          split_param_declarator(def, decl_part, pname, ploc, ptype_buf);
      if (!pname.empty() && !pseen.insert(pname).second)
        return false;
      auto ptype = DependentType::parse(ctx, def, ptype_span, 0, body[1].text);
      if (!ptype)
        return false;
      out_params.push_back(
          {pname, ploc, std::move(*ptype), std::move(dval), is_object_param});
      out_names.push_back(std::move(pname));
      if (comma == plist.size())
        break;
      plist = plist.subspan(comma + 1);
    }
    return true;
  };
  while (!members.empty()) {
    if (members.front().is(";")) {
      members = members.subspan(1);
      continue;
    }
    if (members.size() >= 2 && members[1].is(":") &&
        (members[0].is("public") || members[0].is("protected") ||
         members[0].is("private"))) {
      current_access = members[0].is("public")      ? Access::Public
                       : members[0].is("protected") ? Access::Protected
                                                    : Access::Private;
      members = members.subspan(2);
      continue;
    }
    if (nest_depth < 8 && members.size() >= 5 &&
        (members[0].is("struct") || members[0].is("class") ||
         members[0].is("union")) &&
        members[1].id() && !keyword(members[1].text) &&
        (members[2].is("final") || members[2].is(":") || members[2].is("{"))) {
      auto &nname = members[1].text;
      if (std::ranges::find(def.params, nname, &TemplateParam::name) !=
              def.params.end() ||
          local.contains(nname))
        return {};
      size_t k = members[2].is("final") ? 3u : 2u;
      while (k < members.size() && !members[k].is("{") && !members[k].is(";"))
        ++k;
      if (k < members.size() && members[k].is("{")) {
        int bdepth = 0;
        size_t close_b = k;
        while (close_b < members.size()) {
          if (members[close_b].is("{"))
            ++bdepth;
          else if (members[close_b].is("}")) {
            if (--bdepth == 0)
              break;
          }
          ++close_b;
        }
        if (close_b + 1 >= members.size() || bdepth != 0 ||
            !members[close_b + 1].is(";"))
          return {};
        auto sub = DependentClass::parse(
            ctx, def, members.subspan(0, close_b + 2), nest_depth + 1);
        if (!sub)
          return {};
        local.insert(nname);
        result->nested_classes.push_back(
            {nname, members[1].loc, current_access, std::move(sub)});
        members = members.subspan(close_b + 2);
        continue;
      }
    }
    if (members.size() >= 4 && members[0].is("enum")) {
      size_t k = 1;
      bool scoped = false;
      if (k < members.size() &&
          (members[k].is("class") || members[k].is("struct"))) {
        scoped = true;
        ++k;
      }
      string ename;
      Loc eloc = members[0].loc;
      bool anonymous = false;
      if (k < members.size() && members[k].id() && !keyword(members[k].text)) {
        ename = members[k].text;
        eloc = members[k].loc;
        if (std::ranges::find(def.params, ename, &TemplateParam::name) !=
                def.params.end() ||
            local.contains(ename))
          return {};
        ++k;
      } else if (!scoped) {
        anonymous = true;
        ename = ".enum." + to_string(result->nested_enums.size());
      } else {
        return {};
      }
      bool fixed_base = false;
      K underlying = K::Int;
      if (k < members.size() && members[k].is(":")) {
        ++k;
        size_t bstart = k;
        while (k < members.size() && !members[k].is("{") && !members[k].is(";"))
          ++k;
        if (k == bstart || k >= members.size() || !members[k].is("{"))
          return {};
        auto bk = DependentValue::parse_scalar_type(
            members.subspan(bstart, k - bstart));
        if (!bk || !ctx.types[*bk]->integral())
          return {};
        underlying = *bk;
        fixed_base = true;
      }
      if (k >= members.size() || !members[k].is("{"))
        return {};
      int bdepth = 0;
      size_t close_b = k;
      while (close_b < members.size()) {
        if (members[close_b].is("{"))
          ++bdepth;
        else if (members[close_b].is("}")) {
          if (--bdepth == 0)
            break;
        }
        ++close_b;
      }
      if (close_b + 1 >= members.size() || bdepth != 0 ||
          !members[close_b + 1].is(";"))
        return {};
      NestedEnum ne;
      ne.name = std::move(ename);
      ne.loc = eloc;
      ne.scoped = scoped;
      ne.fixed_base = fixed_base;
      ne.underlying = underlying;
      ne.access = current_access;
      auto elist = members.subspan(k + 1, close_b - (k + 1));
      FileSet eseen;
      while (!elist.empty()) {
        int ang = 0, par = 0, brk = 0, brc = 0;
        size_t comma = 0;
        while (comma < elist.size()) {
          auto &tok = elist[comma];
          if (!ang && !par && !brk && !brc && tok.is(","))
            break;
          if (tok.is("("))
            ++par;
          else if (tok.is(")") && par > 0)
            --par;
          else if (tok.is("["))
            ++brk;
          else if (tok.is("]") && brk > 0)
            --brk;
          else if (tok.is("{"))
            ++brc;
          else if (tok.is("}") && brc > 0)
            --brc;
          else if (!par && !brk && !brc && tok.is("<"))
            ++ang;
          else if (!par && !brk && !brc && tok.is(">") && ang > 0)
            --ang;
          else if (!par && !brk && !brc && tok.is(">>") && ang > 0)
            ang = ang >= 2 ? ang - 2 : 0;
          ++comma;
        }
        auto part = elist.first(comma);
        if (part.empty()) {
          if (comma == elist.size())
            break;
          return {};
        }
        if (!part[0].id() || keyword(part[0].text) ||
            !eseen.insert(part[0].text).second)
          return {};
        ValuePattern eval;
        if (part.size() > 1) {
          if (!part[1].is("=") || part.size() == 2)
            return {};
          eval = DependentValue::parse(ctx, def, part.subspan(2));
          if (!eval)
            return {};
        }
        ne.enumerators.push_back({part[0].text, part[0].loc, std::move(eval)});
        if (!scoped)
          local.insert(part[0].text);
        if (comma == elist.size())
          break;
        elist = elist.subspan(comma + 1);
      }
      if (!anonymous)
        local.insert(ne.name);
      result->nested_enums.push_back(std::move(ne));
      members = members.subspan(close_b + 2);
      continue;
    }
    if (members.size() >= 5 && members[0].is("using") && members[1].id() &&
        members[2].is("=")) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto &aname = members[1].text;
      if (keyword(aname) ||
          std::ranges::find(def.params, aname, &TemplateParam::name) !=
              def.params.end() ||
          local.contains(aname))
        return {};
      auto rhs = std::span(&*(members.begin() + 3),
                           size_t(end - (members.begin() + 3)));
      if (rhs.empty())
        return {};
      for (size_t i = 0; i < rhs.size(); ++i) {
        if (i + 1 < rhs.size() && rhs[i].is("[") && rhs[i + 1].is("["))
          return {};
        if (rhs[i].id() && local.contains(rhs[i].text) &&
            !(i > 0 && rhs[i - 1].is("::")))
          return {};
      }
      auto pattern = DependentType::parse(ctx, def, rhs, 0, body[1].text);
      if (!pattern)
        return {};
      result->aliases.push_back(
          {aname, members[0].loc, std::move(*pattern), current_access});
      local.insert(aname);
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 && members[0].is("static_assert") &&
        members[1].is("(")) {
      int pdepth = 0;
      size_t close_p = 1;
      while (close_p < members.size()) {
        if (members[close_p].is("("))
          ++pdepth;
        else if (members[close_p].is(")")) {
          if (--pdepth == 0)
            break;
        }
        ++close_p;
      }
      if (close_p + 1 >= members.size() || pdepth != 0 ||
          !members[close_p + 1].is(";"))
        return {};
      auto inner = members.subspan(2, close_p - 2);
      if (inner.empty())
        return {};
      int ang = 0, par = 0, brk = 0, brc = 0;
      size_t comma = inner.size();
      for (size_t k = 0; k < inner.size(); ++k) {
        auto &tok = inner[k];
        if (!ang && !par && !brk && !brc && tok.is(",")) {
          comma = k;
          break;
        }
        if (tok.is("("))
          ++par;
        else if (tok.is(")") && par > 0)
          --par;
        else if (tok.is("["))
          ++brk;
        else if (tok.is("]") && brk > 0)
          --brk;
        else if (tok.is("{"))
          ++brc;
        else if (tok.is("}") && brc > 0)
          --brc;
        else if (!par && !brk && !brc && tok.is("<"))
          ++ang;
        else if (!par && !brk && !brc && tok.is(">") && ang > 0)
          --ang;
        else if (!par && !brk && !brc && tok.is(">>") && ang > 0)
          ang = ang >= 2 ? ang - 2 : 0;
      }
      auto cond_toks = inner.first(comma);
      if (cond_toks.empty())
        return {};
      auto cond = DependentValue::parse(ctx, def, cond_toks);
      if (!cond)
        return {};
      string msg;
      if (comma < inner.size()) {
        auto msg_toks = inner.subspan(comma + 1);
        if (msg_toks.empty())
          return {};
        for (auto &mt : msg_toks) {
          if (mt.kind != Kind::String)
            return {};
          try {
            auto text = decode(mt, ctx.opt.dialect);
            if (!text.suffix.empty() || !text.prefix.empty() ||
                text.numeric_escape)
              return {};
            msg += text.bytes;
          } catch (const Error &) {
            return {};
          }
        }
      }
      result->static_asserts.push_back(
          {members[0].loc, std::move(cond), std::move(msg)});
      members = members.subspan(close_p + 2);
      continue;
    }
    if (members.size() >= 4 && members[0].is("using") &&
        members[1].is("enum")) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto span = std::span(&*(members.begin() + 2),
                            size_t(end - (members.begin() + 2)));
      if (span.empty())
        return {};
      Ty t = TemplateMatch::fixed_class(ctx, def, span);
      if (!t || t->k != K::Enum || !span.empty() ||
          !ctx.enumerators.contains(t->plain))
        return {};
      if (std::ranges::none_of(result->using_enums,
                               [&](auto &e) { return e.type == t->plain; }))
        result->using_enums.push_back(
            {t->plain, members[0].loc, current_access});
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 && members[0].is("using") && !result->is_union) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto span = std::span(&*(members.begin() + 1),
                            size_t(end - (members.begin() + 1)));
      if (!span.empty() && span.front().is("typename"))
        span = span.subspan(1);
      int ang = 0, par = 0, brk = 0;
      size_t last_sep = span.size();
      for (size_t k = 0; k < span.size(); ++k) {
        auto &tok = span[k];
        if (!ang && !par && !brk && tok.is("::"))
          last_sep = k;
        else if (tok.is("("))
          ++par;
        else if (tok.is(")") && par > 0)
          --par;
        else if (tok.is("["))
          ++brk;
        else if (tok.is("]") && brk > 0)
          --brk;
        else if (!par && !brk && tok.is("<"))
          ++ang;
        else if (!par && !brk && tok.is(">") && ang > 0)
          --ang;
        else if (!par && !brk && tok.is(">>") && ang > 0)
          ang = ang >= 2 ? ang - 2 : 0;
      }
      if (last_sep == 0 || last_sep + 2 != span.size() ||
          !span[last_sep + 1].id() || keyword(span[last_sep + 1].text))
        return {};
      auto base_tokens = span.first(last_sep);
      auto btype = DependentType::parse(ctx, def, base_tokens);
      if (!btype || !btype->layers.empty() || btype->cv.constant ||
          btype->cv.vol ||
          (btype->fixed &&
           (!btype->fixed->object() || btype->fixed->record->is_union)))
        return {};
      result->member_usings.push_back({std::move(*btype),
                                       span[last_sep + 1].text, members[0].loc,
                                       current_access});
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 &&
        (members[0].is("static") || members[0].is("constexpr") ||
         members[0].is("inline"))) {
      bool saw_static = false, saw_constexpr = false, saw_inline = false;
      size_t s = 0;
      bool dup = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                                                  : saw_inline;
        if (flag) {
          dup = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (saw_static && saw_constexpr) {
        if (dup)
          return {};
        auto spec_end = members.begin() + s;
        auto end = std::ranges::find(members, ";", &Token::text);
        if (end == members.end())
          return {};
        auto eq = spec_end;
        while (eq != end && !eq->is("=") && !eq->is("(") && !eq->is("{")) {
          if (eq->is("decltype") && eq + 1 != end && (eq + 1)->is("(")) {
            int pd = 1;
            eq += 2;
            while (eq != end && pd > 0) {
              if (eq->is("("))
                ++pd;
              else if (eq->is(")"))
                --pd;
              ++eq;
            }
            continue;
          }
          ++eq;
        }
        if (eq != end && eq->is("=")) {
          if (eq - spec_end < 2 || eq + 1 == end)
            return {};
          if (std::any_of(spec_end, eq, [](auto &w) { return w.is("["); }))
            return {};
          auto &name_tok = *(eq - 1);
          if (!name_tok.id() || keyword(name_tok.text) ||
              std::ranges::find(def.params, name_tok.text,
                                &TemplateParam::name) != def.params.end() ||
              local.contains(name_tok.text))
            return {};
          auto type_toks = std::span(&*spec_end, size_t((eq - 1) - spec_end));
          for (size_t ti = 0; ti < type_toks.size(); ++ti) {
            if (type_toks[ti].id() && local.contains(type_toks[ti].text) &&
                !(ti > 0 && type_toks[ti - 1].is("::")))
              return {};
          }
          bool deduced_auto =
              (type_toks.size() == 1 && type_toks[0].is("auto")) ||
              (type_toks.size() == 2 && type_toks[0].is("const") &&
               type_toks[1].is("auto"));
          DependentType parsed_type;
          if (!deduced_auto) {
            auto pattern =
                DependentType::parse(ctx, def, type_toks, 0, body[1].text);
            if (!pattern || !pattern->layers.empty())
              return {};
            parsed_type = std::move(*pattern);
          }
          auto init_toks = std::span(&*(eq + 1), size_t(end - (eq + 1)));
          auto val = DependentValue::parse(ctx, def, init_toks);
          if (!val)
            return {};
          result->statics.push_back({name_tok.text, name_tok.loc,
                                     std::move(parsed_type), std::move(val),
                                     current_access, deduced_auto});
          local.insert(name_tok.text);
          members = members.subspan(size_t(end - members.begin()) + 1);
          continue;
        }
      }
    }
    if (members.size() >= 6 && !result->is_union &&
        (members[0].is("friend") || members[0].is("constexpr") ||
         members[0].is("bool") || members[0].is("auto") ||
         members[0].is("std") || members[0].is("::"))) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end != members.end()) {
        size_t limit = size_t(end - members.begin());
        size_t s = 0;
        bool is_friend = false, saw_constexpr = false, dup_spec = false;
        while (s < limit &&
               (members[s].is("friend") || members[s].is("constexpr"))) {
          bool &flag = members[s].is("friend") ? is_friend : saw_constexpr;
          if (flag) {
            dup_spec = true;
            break;
          }
          flag = true;
          ++s;
        }
        bool is_spaceship = false;
        string ordering;
        size_t op_open = 0;
        bool looks_eq = false;
        if (s + 3 < limit && members[s].is("bool") &&
            members[s + 1].is("operator") && members[s + 2].is("==") &&
            members[s + 3].is("(")) {
          looks_eq = true;
          op_open = s + 3;
        } else if (s + 3 < limit && members[s].is("auto") &&
                   members[s + 1].is("operator") && members[s + 2].is("<=>") &&
                   members[s + 3].is("(")) {
          looks_eq = true;
          is_spaceship = true;
          op_open = s + 3;
        } else {
          size_t r = s;
          if (r < limit && members[r].is("::"))
            ++r;
          if (r + 5 < limit && members[r].is("std") &&
              members[r + 1].is("::") &&
              (members[r + 2].is("strong_ordering") ||
               members[r + 2].is("weak_ordering") ||
               members[r + 2].is("partial_ordering")) &&
              members[r + 3].is("operator") && members[r + 4].is("<=>") &&
              members[r + 5].is("(")) {
            looks_eq = true;
            is_spaceship = true;
            ordering = members[r + 2].text;
            op_open = r + 5;
          }
        }
        if (looks_eq) {
          if (dup_spec)
            return {};
          const auto &cname = body[1].text;
          size_t p = op_open + 1;
          size_t close = p;
          while (close < limit && !members[close].is(")"))
            ++close;
          if (close >= limit)
            return {};
          auto parse_eq_param = [&](std::span<const Token> pt,
                                    bool &by_val) -> bool {
            if (pt.size() >= 3 && pt[0].is("const") && pt[1].is(cname) &&
                pt[2].is("&")) {
              by_val = false;
              return pt.size() == 3 ||
                     (pt.size() == 4 && pt[3].id() && !keyword(pt[3].text));
            }
            if (pt.size() >= 1 && pt[0].is(cname)) {
              by_val = true;
              return pt.size() == 1 ||
                     (pt.size() == 2 && pt[1].id() && !keyword(pt[1].text));
            }
            return false;
          };
          auto plist = members.subspan(p, close - p);
          bool by_value = false;
          if (!is_friend) {
            if (!parse_eq_param(plist, by_value) || by_value)
              return {};
          } else {
            auto comma = std::ranges::find(plist, ",", &Token::text);
            if (comma == plist.end())
              return {};
            bool bv1 = false, bv2 = false;
            auto p1 = plist.first(size_t(comma - plist.begin()));
            auto p2 = plist.subspan(size_t(comma - plist.begin()) + 1);
            if (!parse_eq_param(p1, bv1) || !parse_eq_param(p2, bv2) ||
                bv1 != bv2)
              return {};
            by_value = bv1;
          }
          size_t tail = close + 1;
          if (!is_friend) {
            if (tail >= limit || !members[tail].is("const"))
              return {};
            ++tail;
          }
          bool is_noexcept = false;
          ValuePattern noexcept_expr;
          if (tail < limit && members[tail].is("noexcept")) {
            ++tail;
            if (tail < limit && members[tail].is("(")) {
              if (!parse_paren_value(ctx, def, members, tail, noexcept_expr))
                return {};
            } else {
              is_noexcept = true;
            }
          }
          ValuePattern constraint_expr;
          if (tail < limit && members[tail].is("requires")) {
            if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                     false))
              return {};
          }
          if (tail + 2 != limit || !members[tail].is("=") ||
              !members[tail + 1].is("default"))
            return {};
          result->defaulted_eqs.push_back(
              {members[0].loc, current_access, is_friend, by_value, is_noexcept,
               is_spaceship, std::move(ordering), std::move(noexcept_expr),
               std::move(constraint_expr)});
          members = members.subspan(limit + 1);
          continue;
        }
        if (is_friend)
          return {};
      }
    }
    if (!result->is_union && members.size() >= 8 && members[0].is("template") &&
        members[1].is("<")) {
      Template inner_def;
      size_t s = 0;
      if (!Parser::parse_template_head(ctx, def, members, inner_def, s))
        return {};
      for (size_t pi = 0; pi < inner_def.params.size(); ++pi) {
        const auto &param = inner_def.params[pi];
        bool pack_ok = param.pack && pi + 1 == inner_def.params.size() &&
                       !param.has_default();
        bool ttp_ok = param.template_params && !param.pack &&
                      !param.template_params->empty() &&
                      param.template_constraint.empty() &&
                      std::ranges::all_of(
                          *param.template_params, [](const TemplateParam &tp) {
                            return !tp.pack && !tp.template_params &&
                                   (tp.type || DependentValue::supported(tp));
                          });
        if ((param.pack && !pack_ok) || (param.template_params && !ttp_ok) ||
            (!param.type && !DependentValue::supported(param)))
          return {};
      }
      if (s >= members.size())
        return {};
      Template combined_def = def;
      combined_def.params.insert(combined_def.params.end(),
                                 inner_def.params.begin(),
                                 inner_def.params.end());
      for (size_t pi = 0; pi < inner_def.params.size(); ++pi) {
        auto &param = inner_def.params[pi];
        if (!param.has_default())
          continue;
        if (param.type) {
          auto dt = DependentType::parse(ctx, combined_def, param.fallback, 0,
                                         body[1].text);
          if (!dt)
            return {};
          param.default_type = std::make_shared<DependentType>(std::move(*dt));
        } else {
          auto dv = DependentValue::parse(ctx, combined_def, param.fallback);
          if (!dv)
            return {};
          param.default_value = std::move(dv);
        }
      }
      bool saw_static = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag)
          return {};
        flag = true;
        ++s;
      }
      if (saw_constexpr && saw_consteval)
        return {};
      auto scan = s;
      while (scan < members.size() && !members[scan].is(";") &&
             !members[scan].is("=") && !members[scan].is("{") &&
             !members[scan].is("(")) {
        if (members[scan].is("decltype") && scan + 1 < members.size() &&
            members[scan + 1].is("(")) {
          int pd = 1;
          scan += 2;
          while (scan < members.size() && pd > 0) {
            if (members[scan].is("("))
              ++pd;
            else if (members[scan].is(")"))
              --pd;
            ++scan;
          }
          continue;
        }
        ++scan;
      }
      if (scan >= members.size() || !members[scan].is("(") || scan < s + 2)
        return {};
      auto &mname_tok = members[scan - 1];
      if (!mname_tok.id() || keyword(mname_tok.text) ||
          mname_tok.text == body[1].text || mname_tok.text == "operator" ||
          std::ranges::find(combined_def.params, mname_tok.text,
                            &TemplateParam::name) != combined_def.params.end())
        return {};
      size_t open_p = scan;
      int pdepth = 0;
      size_t close_p = open_p;
      while (close_p < members.size()) {
        if (members[close_p].is("("))
          ++pdepth;
        else if (members[close_p].is(")")) {
          if (--pdepth == 0)
            break;
        }
        ++close_p;
      }
      if (close_p >= members.size() || pdepth != 0)
        return {};
      size_t tail = close_p + 1;
      bool is_const = false, is_noexcept = false;
      ValuePattern noexcept_expr;
      K ref_qualifier = K::Void;
      if (!saw_static && tail < members.size() && members[tail].is("const")) {
        is_const = true;
        ++tail;
      }
      if (!saw_static && tail < members.size() &&
          (members[tail].is("&") || members[tail].is("&&"))) {
        ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
        ++tail;
      }
      if (tail < members.size() && members[tail].is("noexcept")) {
        ++tail;
        if (tail < members.size() && members[tail].is("(")) {
          if (!parse_paren_value(ctx, combined_def, members, tail,
                                 noexcept_expr))
            return {};
        } else {
          is_noexcept = true;
        }
      }
      bool has_trailing_ret = false;
      size_t tr_start = 0, tr_end = 0;
      if (tail < members.size() && members[tail].is("->")) {
        if ((scan - 1) - s != 1 || !members[s].is("auto"))
          return {};
        if (!parse_trailing_ret(members, tail, tr_start, tr_end))
          return {};
        has_trailing_ret = true;
      }
      ValuePattern constraint_expr;
      if (!inner_def.constraint.empty()) {
        constraint_expr =
            DependentValue::parse(ctx, combined_def, inner_def.constraint);
        if (!constraint_expr)
          return {};
      }
      if (tail < members.size() && members[tail].is("requires")) {
        ValuePattern extra;
        if (!parse_requires_expr(ctx, combined_def, members, tail, extra,
                                 false))
          return {};
        if (constraint_expr) {
          auto both = std::make_shared<DependentValue>();
          both->loc = constraint_expr->loc;
          both->op = "&&";
          both->left = std::move(constraint_expr);
          both->right = std::move(extra);
          constraint_expr = std::move(both);
        } else {
          constraint_expr = std::move(extra);
        }
      }
      if (tail + 1 >= members.size() || !members[tail].is("{"))
        return {};
      int bdepth = 0;
      size_t close_b = tail;
      while (close_b < members.size()) {
        if (members[close_b].is("{"))
          ++bdepth;
        else if (members[close_b].is("}")) {
          if (--bdepth == 0)
            break;
        }
        ++close_b;
      }
      if (close_b >= members.size() || bdepth != 0)
        return {};
      auto ret_type_toks = has_trailing_ret
                               ? members.subspan(tr_start, tr_end - tr_start)
                               : members.subspan(s, (scan - 1) - s);
      DeducedReturn deduced_result = DeducedReturn::None;
      DependentType parsed_res;
      if (!has_trailing_ret && ret_type_toks.size() == 1 &&
          ret_type_toks[0].is("auto")) {
        deduced_result = DeducedReturn::Auto;
      } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
                 ret_type_toks[0].is("decltype") && ret_type_toks[1].is("(") &&
                 ret_type_toks[2].is("auto") && ret_type_toks[3].is(")")) {
        deduced_result = DeducedReturn::DecltypeAuto;
      } else {
        auto res_type = DependentType::parse(ctx, combined_def, ret_type_toks,
                                             0, body[1].text);
        if (!res_type)
          return {};
        parsed_res = std::move(*res_type);
      }
      PendingMemberTemplate pmt;
      pmt.mt.name = mname_tok.text;
      pmt.mt.loc = mname_tok.loc;
      pmt.mt.template_params = std::move(inner_def.params);
      pmt.mt.result = std::move(parsed_res);
      pmt.mt.deduced_result = deduced_result;
      pmt.mt.constraint_expr = std::move(constraint_expr);
      pmt.mt.access = current_access;
      pmt.mt.is_static = saw_static;
      pmt.mt.is_const = is_const;
      pmt.mt.is_constexpr = saw_constexpr;
      pmt.mt.is_consteval = saw_consteval;
      pmt.mt.is_noexcept = is_noexcept;
      pmt.mt.ref_qualifier = ref_qualifier;
      pmt.mt.noexcept_expr = std::move(noexcept_expr);
      pmt.combined_def = std::move(combined_def);
      auto plist = members.subspan(open_p + 1, close_p - (open_p + 1));
      FileSet pseen;
      bool saw_default = false;
      while (!plist.empty()) {
        int angle = 0, paren = 0, bracket = 0, brace = 0;
        size_t comma = 0;
        size_t eq = size_t(-1);
        while (comma < plist.size()) {
          auto &tok = plist[comma];
          if (!angle && !paren && !bracket && !brace) {
            if (tok.is(","))
              break;
            if (tok.is("=") && eq == size_t(-1))
              eq = comma;
          }
          if (tok.is("("))
            ++paren;
          else if (tok.is(")") && paren > 0)
            --paren;
          else if (tok.is("["))
            ++bracket;
          else if (tok.is("]") && bracket > 0)
            --bracket;
          else if (tok.is("{"))
            ++brace;
          else if (tok.is("}") && brace > 0)
            --brace;
          else if (!paren && !bracket && !brace && tok.is("<"))
            ++angle;
          else if (!paren && !bracket && !brace && tok.is(">") && angle > 0)
            --angle;
          else if (!paren && !bracket && !brace && tok.is(">>") && angle > 0)
            angle = angle >= 2 ? angle - 2 : 0;
          ++comma;
        }
        auto part = plist.first(comma);
        if (part.empty())
          return {};
        size_t dots_count = 0;
        size_t dots_pos = size_t(-1);
        for (size_t i = 0; i < part.size(); ++i) {
          if (part[i].is("...") &&
              (i + 1 >= part.size() || !part[i + 1].is("["))) {
            ++dots_count;
            dots_pos = i;
          }
        }
        bool is_pack = false;
        Tokens pack_decl_buf;
        std::span<const Token> decl_part = part;
        if (dots_count > 0) {
          if (dots_count > 1 || comma != plist.size() || eq != size_t(-1))
            return {};
          if (dots_pos + 1 != part.size() &&
              !(dots_pos + 2 == part.size() && part.back().id() &&
                !keyword(part.back().text)))
            return {};
          pack_decl_buf.assign(part.begin(), part.end());
          pack_decl_buf.erase(pack_decl_buf.begin() + dots_pos);
          decl_part = pack_decl_buf;
          is_pack = true;
        }
        ValuePattern dval;
        if (eq != size_t(-1)) {
          if (eq == 0 || eq + 1 >= part.size())
            return {};
          saw_default = true;
          dval = DependentValue::parse(ctx, pmt.combined_def,
                                       part.subspan(eq + 1), {}, true);
          if (!dval)
            return {};
          decl_part = part.first(eq);
        } else if (saw_default) {
          return {};
        }
        string pname;
        Loc ploc;
        Tokens ptype_buf;
        auto ptype_span = split_param_declarator(pmt.combined_def, decl_part,
                                                 pname, ploc, ptype_buf);
        if (!pname.empty() && !pseen.insert(pname).second)
          return {};
        auto ptype = DependentType::parse(ctx, pmt.combined_def, ptype_span, 0,
                                          body[1].text, is_pack);
        if (!ptype)
          return {};
        if (is_pack && (!ptype->parameter ||
                        !pmt.combined_def.params[*ptype->parameter].pack ||
                        ptype->pack_index))
          return {};
        if (is_pack)
          pmt.method_pack = pmt.mt.params.size();
        MethodParam mp{pname, ploc, std::move(*ptype), std::move(dval)};
        mp.is_pack = is_pack;
        pmt.mt.params.push_back(std::move(mp));
        pmt.param_names.push_back(std::move(pname));
        if (comma == plist.size())
          break;
        plist = plist.subspan(comma + 1);
      }
      pmt.ret_tokens.assign(members.begin() + tail + 1,
                            members.begin() + close_b);
      pending_member_templates.push_back(std::move(pmt));
      size_t next_pos = close_b + 1;
      if (next_pos < members.size() && members[next_pos].is(";"))
        ++next_pos;
      members = members.subspan(next_pos);
      continue;
    }
    if (!result->is_union && !members.empty() && !members[0].is("[") &&
        !members[0].is("alignas") && !members[0].is("mutable") &&
        !members[0].is("using") && !members[0].is("friend") &&
        !members[0].is("virtual") && !members[0].is("static")) {
      size_t s = 0;
      bool saw_explicit = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      ValuePattern explicit_expr;
      while (s < members.size() &&
             (members[s].is("explicit") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        if (members[s].is("explicit")) {
          if (saw_explicit || explicit_expr) {
            dup_spec = true;
            break;
          }
          if (s + 1 < members.size() && members[s + 1].is("(")) {
            ++s;
            if (!parse_paren_value(ctx, def, members, s, explicit_expr))
              return {};
            continue;
          }
          saw_explicit = true;
          ++s;
          continue;
        }
        bool &flag = members[s].is("constexpr")   ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) && !saw_explicit &&
          !explicit_expr && !saw_consteval && s + 6 < members.size() &&
          members[s].is("~") && members[s + 1].is(body[1].text) &&
          members[s + 2].is("(") && members[s + 3].is(")")) {
        size_t tail = s + 4;
        bool is_noexcept = false;
        ValuePattern noexcept_expr;
        if (tail < members.size() && members[tail].is("noexcept")) {
          ++tail;
          if (tail < members.size() && members[tail].is("(")) {
            if (!parse_paren_value(ctx, def, members, tail, noexcept_expr))
              return {};
          } else {
            is_noexcept = true;
          }
        }
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   false))
            return {};
        }
        if (tail < members.size() && members[tail].is("{")) {
          int bdepth = 0;
          size_t close_b = tail;
          while (close_b < members.size()) {
            if (members[close_b].is("{"))
              ++bdepth;
            else if (members[close_b].is("}")) {
              if (--bdepth == 0)
                break;
            }
            ++close_b;
          }
          if (close_b >= members.size() || bdepth != 0)
            return {};
          Tokens btoks(members.begin() + tail + 1, members.begin() + close_b);
          pending_dtors.push_back({SpecialDtor{members[s].loc,
                                               current_access,
                                               saw_constexpr,
                                               is_noexcept,
                                               false,
                                               false,
                                               {},
                                               std::move(noexcept_expr),
                                               std::move(constraint_expr),
                                               nullptr},
                                   std::move(btoks)});
          size_t next = close_b + 1;
          if (next < members.size() && members[next].is(";"))
            ++next;
          members = members.subspan(next);
          continue;
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        if (!is_del &&
            (tail + 2 >= members.size() || !members[tail].is("=") ||
             !members[tail + 1].is("default") || !members[tail + 2].is(";")))
          return {};
        SpecialDtor sd{members[s].loc,
                       current_access,
                       saw_constexpr,
                       is_noexcept,
                       !is_del,
                       is_del,
                       std::move(del_reason),
                       std::move(noexcept_expr),
                       std::move(constraint_expr)};
        result->dtors.push_back(std::move(sd));
        members = members.subspan(is_del ? del_next : tail + 3);
        continue;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) && !saw_explicit &&
          !explicit_expr && !saw_consteval && s + 8 < members.size() &&
          members[s].is(body[1].text) && members[s + 1].is("&") &&
          members[s + 2].is("operator") && members[s + 3].is("=") &&
          members[s + 4].is("(")) {
        const auto &cname = body[1].text;
        int pdepth = 0;
        size_t close_p = s + 4;
        while (close_p < members.size()) {
          if (members[close_p].is("("))
            ++pdepth;
          else if (members[close_p].is(")")) {
            if (--pdepth == 0)
              break;
          }
          ++close_p;
        }
        if (close_p >= members.size() || pdepth != 0)
          return {};
        auto plist = members.subspan(s + 5, close_p - (s + 5));
        bool is_move = false;
        if (plist.size() >= 3 && plist[0].is("const") && plist[1].is(cname) &&
            plist[2].is("&") &&
            (plist.size() == 3 ||
             (plist.size() == 4 && plist[3].id() && !keyword(plist[3].text)))) {
          is_move = false;
        } else if (plist.size() >= 2 && plist[0].is(cname) &&
                   plist[1].is("&&") &&
                   (plist.size() == 2 || (plist.size() == 3 && plist[2].id() &&
                                          !keyword(plist[2].text)))) {
          is_move = true;
        } else
          return {};
        size_t tail = close_p + 1;
        bool is_noexcept = false;
        ValuePattern noexcept_expr;
        if (tail < members.size() && members[tail].is("noexcept")) {
          ++tail;
          if (tail < members.size() && members[tail].is("(")) {
            if (!parse_paren_value(ctx, def, members, tail, noexcept_expr))
              return {};
          } else {
            is_noexcept = true;
          }
        }
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   false))
            return {};
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        if (!is_del &&
            (tail + 2 >= members.size() || !members[tail].is("=") ||
             !members[tail + 1].is("default") || !members[tail + 2].is(";")))
          return {};
        SpecialAssign sa{members[s].loc,
                         current_access,
                         is_move,
                         saw_constexpr,
                         is_noexcept,
                         !is_del,
                         is_del,
                         std::move(del_reason),
                         std::move(noexcept_expr),
                         std::move(constraint_expr)};
        result->assigns.push_back(std::move(sa));
        members = members.subspan(is_del ? del_next : tail + 3);
        continue;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s + 1 < members.size() && members[s].is(body[1].text) &&
          members[s + 1].is("(")) {
        const auto &cname = body[1].text;
        int pdepth = 0;
        size_t close_p = s + 1;
        while (close_p < members.size()) {
          if (members[close_p].is("("))
            ++pdepth;
          else if (members[close_p].is(")")) {
            if (--pdepth == 0)
              break;
          }
          ++close_p;
        }
        if (close_p >= members.size() || pdepth != 0)
          return {};
        auto plist = members.subspan(s + 2, close_p - (s + 2));
        size_t tail = close_p + 1;
        bool is_noexcept = false;
        ValuePattern noexcept_expr;
        if (tail < members.size() && members[tail].is("noexcept")) {
          ++tail;
          if (tail < members.size() && members[tail].is("(")) {
            if (!parse_paren_value(ctx, def, members, tail, noexcept_expr))
              return {};
          } else {
            is_noexcept = true;
          }
        }
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   true))
            return {};
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        bool is_def =
            !is_del && tail + 2 < members.size() && members[tail].is("=") &&
            members[tail + 1].is("default") && members[tail + 2].is(";");
        if (is_del || is_def) {
          Ctor ctor;
          ctor.loc = members[s].loc;
          ctor.access = current_access;
          ctor.is_explicit = saw_explicit;
          ctor.is_constexpr = saw_constexpr;
          ctor.is_consteval = saw_consteval;
          ctor.is_noexcept = is_noexcept;
          ctor.explicit_expr = std::move(explicit_expr);
          ctor.noexcept_expr = std::move(noexcept_expr);
          ctor.constraint_expr = std::move(constraint_expr);
          ctor.is_defaulted = is_def;
          ctor.is_deleted = is_del;
          ctor.deletion_message = std::move(del_reason);
          if (plist.empty()) {
            ctor.is_copy = false;
            ctor.is_move = false;
          } else if (plist[0].is("const") && plist.size() >= 3 &&
                     plist[1].is(cname) && plist[2].is("&") &&
                     (plist.size() == 3 ||
                      (plist.size() == 4 && plist[3].id() &&
                       !keyword(plist[3].text)))) {
            ctor.is_copy = true;
          } else if (plist[0].is(cname) && plist.size() >= 2 &&
                     plist[1].is("&&") &&
                     (plist.size() == 2 ||
                      (plist.size() == 3 && plist[2].id() &&
                       !keyword(plist[2].text)))) {
            ctor.is_move = true;
          } else
            return {};
          result->ctors.push_back(std::move(ctor));
          members = members.subspan(is_del ? del_next : tail + 3);
          continue;
        }
        if (tail < members.size() &&
            (members[tail].is(":") || members[tail].is("{"))) {
          PendingCtor pc;
          pc.ctor.loc = members[s].loc;
          pc.ctor.access = current_access;
          pc.ctor.is_explicit = saw_explicit;
          pc.ctor.is_constexpr = saw_constexpr;
          pc.ctor.is_consteval = saw_consteval;
          pc.ctor.is_noexcept = is_noexcept;
          pc.ctor.explicit_expr = std::move(explicit_expr);
          pc.ctor.noexcept_expr = std::move(noexcept_expr);
          pc.ctor.constraint_expr = std::move(constraint_expr);
          if (!parse_method_params(plist, pc.ctor.params, pc.param_names))
            return {};
          if (members[tail].is(":")) {
            ++tail;
            for (;;) {
              auto id_start = tail;
              int id_ang = 0;
              while (tail < members.size() &&
                     (id_ang > 0 ||
                      (!members[tail].is("(") && !members[tail].is("{") &&
                       !members[tail].is(";")))) {
                if (members[tail].is("<"))
                  ++id_ang;
                else if (members[tail].is(">") && id_ang > 0)
                  --id_ang;
                else if (members[tail].is(">>") && id_ang > 0)
                  id_ang = id_ang >= 2 ? id_ang - 2 : 0;
                ++tail;
              }
              if (tail == id_start || tail >= members.size() || id_ang != 0 ||
                  members[tail].is(";"))
                return {};
              auto name_toks = members.subspan(id_start, tail - id_start);
              string target;
              std::optional<size_t> base_index;
              bool delegating = false;
              bool has_angle = std::ranges::any_of(
                  name_toks, [](auto &t) { return t.is("<"); });
              if (has_angle) {
                auto parsed_base =
                    DependentType::parse(ctx, def, name_toks, 0, body[1].text);
                if (!parsed_base || !parsed_base->layers.empty() ||
                    parsed_base->cv.constant || parsed_base->cv.vol ||
                    !parsed_base->member_path.empty())
                  return {};
                if (parsed_base->self_type) {
                  delegating = true;
                } else {
                  for (size_t bi = 0; bi < result->bases.size(); ++bi) {
                    if (result->bases[bi].type.equivalent(ctx, *parsed_base)) {
                      base_index = bi;
                      break;
                    }
                  }
                  if (!base_index)
                    return {};
                }
              } else {
                bool qualified = false;
                size_t ni = 0;
                if (name_toks[ni].is("::")) {
                  qualified = true;
                  ++ni;
                }
                if (ni >= name_toks.size() || !name_toks[ni].id() ||
                    keyword(name_toks[ni].text))
                  return {};
                target = name_toks[ni++].text;
                while (ni + 1 < name_toks.size() && name_toks[ni].is("::") &&
                       name_toks[ni + 1].id() &&
                       !keyword(name_toks[ni + 1].text)) {
                  qualified = true;
                  target += "::" + name_toks[ni + 1].text;
                  ni += 2;
                }
                if (ni != name_toks.size())
                  return {};
                if (!qualified && target == body[1].text) {
                  delegating = true;
                } else {
                  for (size_t bi = 0; bi < result->bases.size(); ++bi) {
                    const auto &bt = result->bases[bi].type;
                    if (!qualified && bt.parameter &&
                        def.params[*bt.parameter].name == target) {
                      base_index = bi;
                      break;
                    }
                    if (bt.fixed) {
                      const auto &fname = bt.fixed->name;
                      if ((!qualified && unqualified(fname) == target) ||
                          (qualified && (fname == target ||
                                         fname.ends_with("::" + target)))) {
                        base_index = bi;
                        break;
                      }
                    }
                  }
                  if (!base_index && qualified)
                    return {};
                }
              }
              auto open_tok = members[tail].text;
              auto close_tok = open_tok == "(" ? ")" : "}";
              int d = 0;
              size_t close_init = tail;
              while (close_init < members.size()) {
                if (members[close_init].is(open_tok))
                  ++d;
                else if (members[close_init].is(close_tok)) {
                  if (--d == 0)
                    break;
                }
                ++close_init;
              }
              if (close_init >= members.size() || d != 0)
                return {};
              PendingCtorInit pci;
              pci.target = (base_index || delegating) ? string{} : target;
              pci.base_index = base_index;
              pci.delegating = delegating;
              pci.loc = name_toks.front().loc;
              auto arg_span =
                  members.subspan(tail + 1, close_init - (tail + 1));
              if (arg_span.empty()) {
                pci.value_init = true;
              } else {
                while (!arg_span.empty()) {
                  int ang = 0, par = 0, brk = 0, brc = 0;
                  size_t comma = 0;
                  while (comma < arg_span.size()) {
                    auto &tok = arg_span[comma];
                    if (!ang && !par && !brk && !brc && tok.is(","))
                      break;
                    if (tok.is("("))
                      ++par;
                    else if (tok.is(")") && par > 0)
                      --par;
                    else if (tok.is("["))
                      ++brk;
                    else if (tok.is("]") && brk > 0)
                      --brk;
                    else if (tok.is("{"))
                      ++brc;
                    else if (tok.is("}") && brc > 0)
                      --brc;
                    else if (!par && !brk && !brc && tok.is("<"))
                      ++ang;
                    else if (!par && !brk && !brc && tok.is(">") && ang > 0)
                      --ang;
                    else if (!par && !brk && !brc && tok.is(">>") && ang > 0)
                      ang = ang >= 2 ? ang - 2 : 0;
                    ++comma;
                  }
                  if (comma == 0)
                    return {};
                  Tokens one(arg_span.begin(), arg_span.begin() + comma);
                  pci.arg_tokens.push_back(std::move(one));
                  if (comma == arg_span.size())
                    break;
                  arg_span = arg_span.subspan(comma + 1);
                }
              }
              pc.inits.push_back(std::move(pci));
              tail = close_init + 1;
              if (tail < members.size() && members[tail].is(",")) {
                ++tail;
                continue;
              }
              break;
            }
          }
          if (tail >= members.size() || !members[tail].is("{"))
            return {};
          int bd = 0;
          size_t close_b = tail;
          while (close_b < members.size()) {
            if (members[close_b].is("{"))
              ++bd;
            else if (members[close_b].is("}")) {
              if (--bd == 0)
                break;
            }
            ++close_b;
          }
          if (close_b >= members.size() || bd != 0)
            return {};
          if (close_b > tail + 1)
            pc.body_tokens.assign(members.begin() + tail + 1,
                                  members.begin() + close_b);
          pending_ctors.push_back(std::move(pc));
          size_t next_pos = close_b + 1;
          if (next_pos < members.size() && members[next_pos].is(";"))
            ++next_pos;
          members = members.subspan(next_pos);
          continue;
        }
        return {};
      }
      if (saw_explicit && !(s < members.size() && members[s].is("operator")))
        return {};
    }
    if (!result->is_union && !members.empty() && !members[0].is("[") &&
        !members[0].is("alignas") && !members[0].is("mutable") &&
        !members[0].is("using") && !members[0].is("friend") &&
        !members[0].is("virtual") && !members[0].is("static")) {
      size_t s = 0;
      bool saw_explicit = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      ValuePattern explicit_expr;
      while (s < members.size() &&
             (members[s].is("explicit") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        if (members[s].is("explicit")) {
          if (saw_explicit || explicit_expr) {
            dup_spec = true;
            break;
          }
          if (s + 1 < members.size() && members[s + 1].is("(")) {
            ++s;
            if (!parse_paren_value(ctx, def, members, s, explicit_expr))
              return {};
            continue;
          }
          saw_explicit = true;
          ++s;
          continue;
        }
        bool &flag = members[s].is("constexpr")   ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s + 3 < members.size() && members[s].is("operator")) {
        size_t type_end = s + 1;
        while (type_end < members.size() && !members[type_end].is("(") &&
               !members[type_end].is(";") && !members[type_end].is("{"))
          ++type_end;
        if (type_end > s + 1 && type_end + 1 < members.size() &&
            members[type_end].is("(") && members[type_end + 1].is(")")) {
          auto target_toks = members.subspan(s + 1, type_end - (s + 1));
          auto target_type = DependentType::parse(ctx, def, target_toks);
          if (!target_type ||
              (target_type->fixed && target_type->fixed->k == K::Void &&
               target_type->layers.empty()) ||
              std::ranges::any_of(target_type->layers, [](auto &l) {
                return l.kind == K::Ref || l.kind == K::RRef;
              }))
            return {};
          size_t tail = type_end + 2;
          bool is_const = false, is_noexcept = false;
          ValuePattern noexcept_expr;
          K ref_qualifier = K::Void;
          if (tail < members.size() && members[tail].is("const")) {
            is_const = true;
            ++tail;
          }
          if (tail < members.size() &&
              (members[tail].is("&") || members[tail].is("&&"))) {
            ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
            ++tail;
          }
          if (tail < members.size() && members[tail].is("noexcept")) {
            ++tail;
            if (tail < members.size() && members[tail].is("(")) {
              if (!parse_paren_value(ctx, def, members, tail, noexcept_expr))
                return {};
            } else {
              is_noexcept = true;
            }
          }
          ValuePattern constraint_expr;
          if (tail < members.size() && members[tail].is("requires")) {
            if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                     false))
              return {};
          }
          if (tail + 3 < members.size() && members[tail].is("{")) {
            int bdepth = 0;
            size_t close_b = tail;
            while (close_b < members.size()) {
              if (members[close_b].is("{"))
                ++bdepth;
              else if (members[close_b].is("}")) {
                if (--bdepth == 0)
                  break;
              }
              ++close_b;
            }
            if (close_b >= members.size() || bdepth != 0 || close_b < tail + 4)
              return {};
            PendingMethod pm;
            pm.method.name = "";
            pm.method.loc = members[s].loc;
            pm.method.result = std::move(*target_type);
            pm.method.access = current_access;
            pm.method.is_static = false;
            pm.method.is_const = is_const;
            pm.method.is_constexpr = saw_constexpr;
            pm.method.is_consteval = saw_consteval;
            pm.method.is_noexcept = is_noexcept;
            pm.method.is_conversion = true;
            pm.method.is_explicit = saw_explicit;
            pm.method.ref_qualifier = ref_qualifier;
            pm.method.explicit_expr = std::move(explicit_expr);
            pm.method.noexcept_expr = std::move(noexcept_expr);
            pm.method.constraint_expr = std::move(constraint_expr);
            pm.ret_tokens.assign(members.begin() + tail + 1,
                                 members.begin() + close_b);
            pending_methods.push_back(std::move(pm));
            size_t next_pos = close_b + 1;
            if (next_pos < members.size() && members[next_pos].is(";"))
              ++next_pos;
            members = members.subspan(next_pos);
            continue;
          }
          return {};
        }
      }
    }
    if (!result->is_union && !members.empty() && !members[0].is("[") &&
        !members[0].is("alignas") && !members[0].is("mutable") &&
        !members[0].is("using") && !members[0].is("friend") &&
        !members[0].is("virtual") && !members[0].is("explicit")) {
      size_t s = 0;
      bool saw_static = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s < members.size()) {
        auto scan = s;
        while (scan < members.size() && !members[scan].is(";") &&
               !members[scan].is("=") && !members[scan].is("{") &&
               !members[scan].is("(")) {
          if (members[scan].is("decltype") && scan + 1 < members.size() &&
              members[scan + 1].is("(")) {
            int pd = 1;
            scan += 2;
            while (scan < members.size() && pd > 0) {
              if (members[scan].is("("))
                ++pd;
              else if (members[scan].is(")"))
                --pd;
              ++scan;
            }
            continue;
          }
          ++scan;
        }
        if (scan < members.size() && members[scan].is("(") && scan >= s + 2) {
          string mname;
          Loc mloc;
          size_t name_start = scan - 1;
          size_t open_p = scan;
          bool is_op = false;
          bool valid_name = false;
          auto supported_mem_op = [](string_view op) {
            return op == "+" || op == "-" || op == "*" || op == "/" ||
                   op == "%" || op == "^" || op == "&" || op == "|" ||
                   op == "~" || op == "!" || op == "<" || op == ">" ||
                   op == "<=" || op == ">=" || op == "==" || op == "!=" ||
                   op == "<<" || op == ">>" || op == "+=" || op == "-=" ||
                   op == "*=" || op == "/=" || op == "%=" || op == "&=" ||
                   op == "|=" || op == "^=" || op == "<<=" || op == ">>=" ||
                   op == "++" || op == "--" || op == "->" || op == "<=>";
          };
          if (scan + 2 < members.size() && members[scan - 1].is("operator") &&
              members[scan + 1].is(")") && members[scan + 2].is("(")) {
            mname = "operator()";
            mloc = members[scan - 1].loc;
            name_start = scan - 1;
            open_p = scan + 2;
            is_op = true;
            valid_name = !saw_static || ctx.opt.dialect.year >= 23;
          } else if (scan >= s + 4 && members[scan - 3].is("operator") &&
                     members[scan - 2].is("[") && members[scan - 1].is("]")) {
            mname = "operator[]";
            mloc = members[scan - 3].loc;
            name_start = scan - 3;
            open_p = scan;
            is_op = true;
            valid_name = !saw_static || ctx.opt.dialect.year >= 23;
          } else if (scan >= s + 3 && members[scan - 2].is("operator") &&
                     members[scan - 1].kind == Kind::Punct &&
                     supported_mem_op(members[scan - 1].text)) {
            mname = "operator" + members[scan - 1].text;
            mloc = members[scan - 2].loc;
            name_start = scan - 2;
            open_p = scan;
            is_op = true;
            valid_name = !saw_static;
          } else {
            auto &mname_tok = members[scan - 1];
            valid_name =
                mname_tok.id() && !keyword(mname_tok.text) &&
                mname_tok.text != body[1].text &&
                mname_tok.text != "operator" &&
                std::ranges::find(def.params, mname_tok.text,
                                  &TemplateParam::name) == def.params.end();
            mname = mname_tok.text;
            mloc = mname_tok.loc;
          }
          (void)is_op;
          if (valid_name) {
            int pdepth = 0;
            size_t close_p = open_p;
            while (close_p < members.size()) {
              if (members[close_p].is("("))
                ++pdepth;
              else if (members[close_p].is(")")) {
                if (--pdepth == 0)
                  break;
              }
              ++close_p;
            }
            if (close_p < members.size() && pdepth == 0) {
              size_t tail = close_p + 1;
              bool is_const = false, is_noexcept = false;
              ValuePattern noexcept_expr;
              K ref_qualifier = K::Void;
              if (!saw_static && tail < members.size() &&
                  members[tail].is("const")) {
                is_const = true;
                ++tail;
              }
              if (!saw_static && tail < members.size() &&
                  (members[tail].is("&") || members[tail].is("&&"))) {
                ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
                ++tail;
              }
              if (tail < members.size() && members[tail].is("noexcept")) {
                ++tail;
                if (tail < members.size() && members[tail].is("(")) {
                  if (!parse_paren_value(ctx, def, members, tail,
                                         noexcept_expr))
                    return {};
                } else {
                  is_noexcept = true;
                }
              }
              bool has_trailing_ret = false;
              size_t tr_start = 0, tr_end = 0;
              if (tail < members.size() && members[tail].is("->")) {
                if (name_start - s != 1 || !members[s].is("auto"))
                  return {};
                if (!parse_trailing_ret(members, tail, tr_start, tr_end))
                  return {};
                has_trailing_ret = true;
              }
              ValuePattern constraint_expr;
              if (tail < members.size() && members[tail].is("requires")) {
                if (!parse_requires_expr(ctx, def, members, tail,
                                         constraint_expr, false))
                  return {};
              }
              string del_reason;
              size_t del_next = 0;
              if (tail < members.size() &&
                  parse_delete_tail(tail, del_reason, del_next)) {
                auto ret_type_toks =
                    has_trailing_ret
                        ? members.subspan(tr_start, tr_end - tr_start)
                        : members.subspan(s, name_start - s);
                auto res_type = DependentType::parse(ctx, def, ret_type_toks, 0,
                                                     body[1].text);
                if (!res_type)
                  return {};
                Method dm;
                dm.name = std::move(mname);
                dm.loc = mloc;
                dm.result = std::move(*res_type);
                dm.access = current_access;
                dm.is_static = saw_static;
                dm.is_const = is_const;
                dm.is_constexpr = saw_constexpr;
                dm.is_consteval = saw_consteval;
                dm.is_noexcept = is_noexcept;
                dm.is_deleted = true;
                dm.deletion_message = std::move(del_reason);
                dm.ref_qualifier = ref_qualifier;
                dm.noexcept_expr = std::move(noexcept_expr);
                dm.constraint_expr = std::move(constraint_expr);
                auto plist =
                    members.subspan(open_p + 1, close_p - (open_p + 1));
                vector<string> dummy_names;
                bool allow_obj = !saw_static && !is_const &&
                                 ref_qualifier == K::Void &&
                                 ctx.opt.dialect.year >= 23;
                if (!parse_method_params(plist, dm.params, dummy_names,
                                         allow_obj))
                  return {};
                result->methods.push_back(std::move(dm));
                members = members.subspan(del_next);
                continue;
              }
              if (tail + 1 < members.size() && members[tail].is("{")) {
                int bdepth = 0;
                size_t close_b = tail;
                while (close_b < members.size()) {
                  if (members[close_b].is("{"))
                    ++bdepth;
                  else if (members[close_b].is("}")) {
                    if (--bdepth == 0)
                      break;
                  }
                  ++close_b;
                }
                if (close_b < members.size() && bdepth == 0 &&
                    close_b >= tail + 1) {
                  auto ret_type_toks =
                      has_trailing_ret
                          ? members.subspan(tr_start, tr_end - tr_start)
                          : members.subspan(s, name_start - s);
                  DeducedReturn deduced_result = DeducedReturn::None;
                  DependentType parsed_res;
                  if (!has_trailing_ret && ret_type_toks.size() == 1 &&
                      ret_type_toks[0].is("auto")) {
                    deduced_result = DeducedReturn::Auto;
                  } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
                             ret_type_toks[0].is("decltype") &&
                             ret_type_toks[1].is("(") &&
                             ret_type_toks[2].is("auto") &&
                             ret_type_toks[3].is(")")) {
                    deduced_result = DeducedReturn::DecltypeAuto;
                  } else {
                    auto res_type = DependentType::parse(
                        ctx, def, ret_type_toks, 0, body[1].text);
                    if (!res_type)
                      return {};
                    parsed_res = std::move(*res_type);
                  }
                  PendingMethod pm;
                  pm.method.name = std::move(mname);
                  pm.method.loc = mloc;
                  pm.method.result = std::move(parsed_res);
                  pm.method.deduced_result = deduced_result;
                  pm.method.access = current_access;
                  pm.method.is_static = saw_static;
                  pm.method.is_const = is_const;
                  pm.method.is_constexpr = saw_constexpr;
                  pm.method.is_consteval = saw_consteval;
                  pm.method.is_noexcept = is_noexcept;
                  pm.method.ref_qualifier = ref_qualifier;
                  pm.method.noexcept_expr = std::move(noexcept_expr);
                  pm.method.constraint_expr = std::move(constraint_expr);
                  auto plist =
                      members.subspan(open_p + 1, close_p - (open_p + 1));
                  bool allow_obj = !saw_static && !is_const &&
                                   ref_qualifier == K::Void &&
                                   ctx.opt.dialect.year >= 23;
                  if (!parse_method_params(plist, pm.method.params,
                                           pm.param_names, allow_obj))
                    return {};
                  pm.ret_tokens.assign(members.begin() + tail + 1,
                                       members.begin() + close_b);
                  pending_methods.push_back(std::move(pm));
                  size_t next_pos = close_b + 1;
                  if (next_pos < members.size() && members[next_pos].is(";"))
                    ++next_pos;
                  members = members.subspan(next_pos);
                  continue;
                }
              }
            }
          }
        }
      }
    }
    bool no_unique_address = false;
    ValuePattern align_expr;
    while (!members.empty()) {
      if (members.size() >= 5 && members[0].is("[") && members[1].is("[") &&
          members[2].is("no_unique_address") && members[3].is("]") &&
          members[4].is("]")) {
        if (no_unique_address)
          return {};
        no_unique_address = true;
        members = members.subspan(5);
        continue;
      }
      if (members.size() >= 4 && members[0].is("alignas") &&
          members[1].is("(")) {
        if (align_expr)
          return {};
        int depth = 1;
        size_t close = 2;
        while (close < members.size() && depth > 0) {
          if (members[close].is("("))
            ++depth;
          else if (members[close].is(")"))
            --depth;
          if (depth > 0)
            ++close;
        }
        if (depth != 0 || close == 2)
          return {};
        align_expr =
            DependentValue::parse(ctx, def, members.subspan(2, close - 2));
        if (!align_expr)
          return {};
        members = members.subspan(close + 1);
        continue;
      }
      break;
    }
    if (members.empty())
      return {};
    bool mut = members.front().is("mutable");
    if (mut)
      members = members.subspan(1);
    auto end = std::ranges::find(members, ";", &Token::text);
    if (end == members.end() || end - members.begin() < 2)
      return {};
    auto init = std::find_if(members.begin(), end, [](auto &word) {
      return word.is("=") || word.is("{");
    });
    // A single identifier directly precedes the array suffix, bit-field
    // colon, default member initializer, or semicolon.
    auto bracket = members.begin();
    while (bracket != init) {
      if (bracket->is("[") &&
          (bracket == members.begin() || !(bracket - 1)->is("...")))
        break;
      if (bracket->is("[")) {
        int bd = 1;
        ++bracket;
        while (bracket != init && bd > 0) {
          if (bracket->is("["))
            ++bd;
          else if (bracket->is("]"))
            --bd;
          ++bracket;
        }
        continue;
      }
      ++bracket;
    }
    auto colon = std::find_if(members.begin(), bracket,
                              [](auto &word) { return word.is(":"); });
    ValuePattern bit_width;
    Tokens type;
    const Token *name_tok = nullptr;
    if (colon != bracket) {
      if (no_unique_address || align_expr || colon == members.begin() ||
          colon + 1 == init)
        return {};
      name_tok = &*(colon - 1);
      auto wtoks = std::span(&*(colon + 1), size_t(init - (colon + 1)));
      bit_width = DependentValue::parse(ctx, def, wtoks);
      if (!bit_width)
        return {};
      type.assign(members.begin(), colon - 1);
    } else {
      if (bracket == members.begin())
        return {};
      name_tok = &*(bracket - 1);
      type.assign(members.begin(), bracket - 1);
      type.insert(type.end(), bracket, init);
    }
    auto &name = *name_tok;
    if (!name.id() || keyword(name.text) ||
        std::ranges::find(def.params, name.text, &TemplateParam::name) !=
            def.params.end())
      return {};
    // An injected class name or an earlier field can hide a namespace
    // binding. The class-scope parser handles those forms.
    for (size_t ti = 0; ti < type.size(); ++ti) {
      if (type[ti].id() && local.contains(type[ti].text) &&
          !(ti > 0 && type[ti - 1].is("::")))
        return {};
    }
    auto pattern = DependentType::parse(ctx, def, type, 0, body[1].text);
    if (!pattern)
      return {};
    Field field{name.text, name.loc, mut, std::move(*pattern)};
    field.access = current_access;
    field.no_unique_address = no_unique_address;
    field.bit_width = std::move(bit_width);
    field.alignment_expr = std::move(align_expr);
    if (init != end) {
      if (result->is_union && ++initialized_fields > 1)
        return {};
      bool equal = init->is("=");
      field.init_loc = init->loc;
      auto rest = std::span(&*(init + 1), size_t(end - (init + 1)));
      if (rest.empty())
        return {};
      if (equal && rest.front().is("{")) {
        if (rest.size() == 2 && rest.back().is("}")) {
          field.value_init = true;
          field.brace_init = false;
        } else if (!result->is_union && rest.back().is("}")) {
          field.brace_init = false;
          field.default_value =
              DependentValue::parse(ctx, def, rest, earlier_fields, true);
          if (!field.default_value)
            return {};
        } else
          return {};
      } else if (!equal) {
        if (!rest.back().is("}"))
          return {};
        field.brace_init = true;
        auto inner = rest.first(rest.size() - 1);
        if (inner.empty())
          field.value_init = true;
        else {
          auto allowed_fields =
              result->is_union ? std::span<const string>{} : earlier_fields;
          field.default_value =
              DependentValue::parse(ctx, def, inner, allowed_fields, false);
          if (!field.default_value && !result->is_union) {
            auto braced = std::span(&*init, size_t(end - init));
            field.default_value =
                DependentValue::parse(ctx, def, braced, earlier_fields, true);
          }
          if (!field.default_value)
            return {};
        }
      } else {
        field.brace_init = false;
        field.default_value = DependentValue::parse(
            ctx, def, rest,
            result->is_union ? std::span<const string>{} : earlier_fields);
        if (!field.default_value)
          return {};
      }
    }
    local.insert(name.text);
    if (!result->is_union)
      earlier_fields.push_back(name.text);
    result->fields.push_back(std::move(field));
    members = members.subspan(size_t(end - members.begin()) + 1);
  }
  vector<string> method_fields = earlier_fields;
  vector<string> member_methods;
  vector<string> static_methods;
  for (auto &pm : pending_methods) {
    if (pm.method.is_conversion || pm.method.name.empty() ||
        pm.method.name.starts_with("operator"))
      continue;
    if (std::ranges::find(member_methods, pm.method.name) ==
        member_methods.end())
      member_methods.push_back(pm.method.name);
    if (pm.method.is_static &&
        std::ranges::find(static_methods, pm.method.name) ==
            static_methods.end())
      static_methods.push_back(pm.method.name);
  }
  if (!result->bases.empty()) {
    vector<const Record *> queue;
    std::unordered_set<const Record *> visited;
    for (auto &b : result->bases) {
      if (b.type.fixed && b.type.fixed->object() &&
          b.type.fixed->record->complete &&
          visited.insert(b.type.fixed->record).second)
        queue.push_back(b.type.fixed->record);
    }
    for (size_t qi = 0; qi < queue.size(); ++qi) {
      const Record *rec = queue[qi];
      for (auto *f : rec->fields) {
        if (f->is_base) {
          if (f->type && f->type->object() && f->type->record->complete &&
              visited.insert(f->type->record).second)
            queue.push_back(f->type->record);
        } else if (!f->name.empty() &&
                   std::ranges::find(method_fields, f->name) ==
                       method_fields.end()) {
          method_fields.push_back(f->name);
        }
      }
      for (auto *m : rec->methods) {
        if (m->ctor || m->dtor || m->local || m->name.empty())
          continue;
        auto mname = string(unqualified(m->name));
        if (mname.empty() || mname.starts_with("operator"))
          continue;
        if (std::ranges::find(member_methods, mname) == member_methods.end())
          member_methods.push_back(mname);
        if (m->is_static &&
            std::ranges::find(static_methods, mname) == static_methods.end())
          static_methods.push_back(mname);
      }
    }
  }
  bool has_bases = !result->bases.empty();
  for (auto &pc : pending_ctors) {
    FileSet seen_fields;
    vector<bool> seen_bases(result->bases.size(), false);
    for (auto &pci : pc.inits) {
      if (pci.delegating) {
        if (pc.inits.size() != 1)
          return {};
      } else if (pci.base_index) {
        if (seen_bases[*pci.base_index])
          return {};
        seen_bases[*pci.base_index] = true;
      } else {
        if (std::ranges::find(earlier_fields, pci.target) ==
                earlier_fields.end() ||
            !seen_fields.insert(pci.target).second)
          return {};
      }
      CtorInit ci;
      ci.target = std::move(pci.target);
      ci.base_index = pci.base_index;
      ci.loc = pci.loc;
      ci.value_init = pci.value_init;
      ci.delegating = pci.delegating;
      for (auto &arg_toks : pci.arg_tokens) {
        auto parsed = DependentValue::parse(ctx, def, arg_toks, method_fields,
                                            true, pc.param_names, has_bases,
                                            false, member_methods);
        if (!parsed)
          return {};
        ci.args.push_back(std::move(parsed));
      }
      pc.ctor.inits.push_back(std::move(ci));
    }
    if (!pc.body_tokens.empty()) {
      pc.ctor.body = DependentValue::parse_return_body(
          ctx, def, pc.body_tokens, method_fields, pc.param_names, {},
          has_bases, true, member_methods, true, body[1].text);
      if (!pc.ctor.body)
        return {};
    }
    result->ctors.push_back(std::move(pc.ctor));
  }
  for (auto &pd : pending_dtors) {
    pd.dtor.body = DependentValue::parse_return_body(
        ctx, def, pd.body_tokens, method_fields, {}, body[1].text, has_bases,
        true, member_methods, true, body[1].text);
    if (!pd.dtor.body)
      return {};
    result->dtors.push_back(std::move(pd.dtor));
  }
  for (auto &pm : pending_methods) {
    bool has_object_param =
        !pm.method.params.empty() && pm.method.params[0].is_object_param;
    bool implicit_obj = !pm.method.is_static && !has_object_param;
    auto allowed_fields = implicit_obj ? std::span<const string>(method_fields)
                                       : std::span<const string>{};
    auto allowed_methods = implicit_obj
                               ? std::span<const string>(member_methods)
                               : std::span<const string>(static_methods);
    string_view self_name =
        pm.method.result.self_type && pm.method.result.layers.empty()
            ? string_view(body[1].text)
            : string_view{};
    bool is_deduced = pm.method.deduced_result != DeducedReturn::None;
    bool is_void = !is_deduced && pm.method.result.fixed &&
                   pm.method.result.fixed->k == K::Void &&
                   pm.method.result.layers.empty();
    pm.method.return_expr = DependentValue::parse_return_body(
        ctx, def, pm.ret_tokens, allowed_fields, pm.param_names, self_name,
        implicit_obj && has_bases, is_void, allowed_methods, implicit_obj,
        body[1].text, is_deduced);
    if (!pm.method.return_expr)
      return {};
    result->methods.push_back(std::move(pm.method));
  }
  for (auto &pmt : pending_member_templates) {
    bool implicit_obj = !pmt.mt.is_static;
    auto allowed_fields = implicit_obj ? std::span<const string>(method_fields)
                                       : std::span<const string>{};
    auto allowed_methods = implicit_obj
                               ? std::span<const string>(member_methods)
                               : std::span<const string>(static_methods);
    string_view self_name =
        pmt.mt.result.self_type && pmt.mt.result.layers.empty()
            ? string_view(body[1].text)
            : string_view{};
    bool is_deduced = pmt.mt.deduced_result != DeducedReturn::None;
    bool is_void = !is_deduced && pmt.mt.result.fixed &&
                   pmt.mt.result.fixed->k == K::Void &&
                   pmt.mt.result.layers.empty();
    pmt.mt.return_expr = DependentValue::parse_return_body(
        ctx, pmt.combined_def, pmt.ret_tokens, allowed_fields, pmt.param_names,
        self_name, implicit_obj && has_bases, is_void, allowed_methods,
        implicit_obj, body[1].text, is_deduced, pmt.method_pack);
    if (!pmt.mt.return_expr)
      return {};
    result->member_templates.push_back(std::move(pmt.mt));
  }
  return result;
}

void Parser::instantiate_fields(const Template &def, Record &record) {
  auto instantiate = [&](auto &&self_inst, const DependentClass &pattern,
                         Record &record) -> void {
    record.is_class = pattern.is_class;
    record.is_union = pattern.is_union;
    record.is_final = pattern.is_final;
    if (!pattern.bases.empty()) {
      if (record.is_union)
        diagnostic(record.loc, "invalid base clause", "E.class.base");
      for (auto &b : pattern.bases) {
        auto t = require_input(b.type.substitute(ctx, def, scopes.back()));
        complete_class(t, b.loc);
        if (!t->object() || t->incomplete() || t->record->is_union)
          diagnostic(b.loc, "base must be a complete non-union class",
                     "E.class.base");
        if (t->record->is_final)
          diagnostic(b.loc, "cannot derive from final class '" + t->name + "'",
                     "E.class.final");
        for (auto *prev : record.bases)
          if (prev->type->plain == t->plain)
            diagnostic(b.loc, "duplicate direct base '" + t->name + "'",
                       "E.class.base");
        check_exposure(b.loc, t, false, &record);
        auto base =
            ctx.variable(unqualified(t->name), t, b.loc, Storage::Field);
        base->is_base = true;
        base->dependent_base = !b.type.fixed;
        base->owner = &record;
        base->access = b.access;
        base->is_virtual_base = b.is_virtual;
        record.align = std::max(record.align, t->align());
        record.bases.push_back(base);
        if (!b.is_virtual) {
          base->offset = int(align_up(record.size, t->align()));
          auto bytes = t->record->base_size();
          if (int64_t(base->offset) + bytes > INT_MAX / 2)
            diagnostic(b.loc, "class size exceeds implementation limit");
          record.size = base->offset + bytes;
          record.fields.push_back(base);
        }
      }
      auto include_base = [&](Variable *edge) {
        auto type = edge->type;
        if (record.virtual_base(type->record))
          return;
        for (auto *direct : record.bases)
          if (direct->is_virtual_base && direct->type == type) {
            record.virtual_bases.push_back(direct);
            return;
          }
        auto base = ctx.variable(edge->name, type, edge->loc, Storage::Field);
        base->owner = &record;
        base->is_base = base->is_virtual_base = true;
        record.virtual_bases.push_back(base);
      };
      for (auto *direct : record.bases) {
        for (auto *v : direct->type->record->virtual_bases)
          include_base(v);
        if (direct->is_virtual_base)
          include_base(direct);
      }
      record.fields.insert(record.fields.begin(), record.virtual_bases.begin(),
                           record.virtual_bases.end());
    }
    for (auto &ne : pattern.nested_enums) {
      auto full = record.name + "::" + ne.name;
      if (ctx.names.contains(full))
        diagnostic(ne.loc, "conflicting nested enum '" + full + "'");
      auto base = ctx.types[ne.underlying];
      auto t = ctx.types.add({K::Enum, full, base->size(), base->align()});
      t->elem = base;
      t->scoped = ne.scoped;
      t->fixed_base = ne.fixed_base;
      ctx.names.emplace(full, t);
      ctx.type_access[full] = {&record, ne.access};
      record.declared_types.try_emplace(full, ++record.declaration_count);
      if (ctx.opt.dialect.year >= 26)
        reflections(ctx).enum_locations.try_emplace(t, ne.loc, nullptr);
      auto &members = ctx.enumerators[t];
      uint64_t next_bits = 0;
      for (auto &e : ne.enumerators) {
        uint64_t bits = next_bits;
        if (e.value) {
          Expr ev = require_input(e.value->substitute(ctx, def, scopes.back()));
          bits = constant(ctx, ev);
        }
        next_bits = bits + 1;
        auto v = ctx.variable(e.name, t, e.loc, Storage::Enumerator);
        v->constant = true;
        v->folded = ctx.literal(e.loc, t, bits);
        if (!ctx.globals.emplace(full + "::" + e.name, v).second)
          diagnostic(e.loc, "duplicate enumerator '" + e.name + "'");
        members.push_back(v);
        if (!ne.scoped) {
          if (!ctx.globals.emplace(record.name + "::" + e.name, v).second)
            diagnostic(e.loc, "conflicting enumerator '" + e.name + "'");
        }
      }
    }
    for (auto &nc : pattern.nested_classes) {
      auto full = record.name + "::" + nc.name;
      if (ctx.names.contains(full))
        diagnostic(nc.loc, "conflicting nested class '" + full + "'");
      auto &nr = ctx.new_record(full, nc.loc);
      ctx.names[full] = nr.type;
      nr.enclosing = &record;
      nr.type->unit_local = record.type->unit_local;
      ctx.type_access[full] = {&record, nc.access};
      record.declared_types.try_emplace(full, ++record.declaration_count);
      self_inst(self_inst, *nc.pattern, nr);
    }
    for (auto &a : pattern.aliases) {
      auto t = require_input(a.type.substitute(ctx, def, scopes.back()));
      auto id = record.name + "::" + a.name;
      if (ctx.names.contains(id) && ctx.names.at(id) != t)
        diagnostic(a.loc, "conflicting type alias '" + id + "'");
      ctx.names[id] = t;
      ctx.type_access[id] = {&record, a.access};
      record.declared_types.try_emplace(id, ++record.declaration_count);
      if (ctx.opt.dialect.year >= 26 && (id != t->name || t->k == K::Info))
        reflections(ctx).locations.try_emplace(id, a.loc);
    }
    for (auto &s : pattern.statics) {
      Ty type = nullptr;
      Expr expr = nullptr;
      if (s.deduced_type) {
        expr = require_input(s.value->substitute(ctx, def, scopes.back()));
        if (!expr || !expr->type)
          diagnostic(s.loc, "cannot deduce static data member type");
        type =
            ctx.types.qualify(expr->type->plain, true, expr->type->is_volatile);
        if (type->k == K::Void || type->k == K::RRef)
          diagnostic(s.loc, "invalid static data member type");
        complete_class(type, s.loc);
        if (type->incomplete())
          diagnostic(s.loc, "incomplete object type '" + type->name + "'");
        expr = convert(expr, type);
      } else {
        type = require_input(s.type.substitute(ctx, def, scopes.back()));
        if (!type->ref())
          type = ctx.types.qualify(type, true, type->is_volatile);
        if (type->k == K::Void || type->k == K::RRef)
          diagnostic(s.loc, "invalid static data member type");
        complete_class(type, s.loc);
        if (type->incomplete())
          diagnostic(s.loc, "incomplete object type '" + type->name + "'");
        expr = require_input(s.value->substitute(ctx, def, scopes.back()));
        expr = convert(expr, type);
      }
      auto id = record.name + "::" + s.name;
      if (ctx.globals.contains(id))
        diagnostic(s.loc, "redefinition of '" + id + "'",
                   "E.decl.redefinition");
      auto v = ctx.variable(id, type, s.loc, Storage::Global);
      v->owner = &record;
      v->access = s.access;
      v->declared_at = ++record.declaration_count;
      v->constant = true;
      v->inline_storage = !record.type->unit_local;
      v->is_static = record.type->unit_local;
      v->symbol = v->object_symbol();
      v->init = expr;
      if (type->scalar() && !type->member_function()) {
        if (auto c = try_constant(ctx, v->init, true); c && c->address.empty())
          v->folded = ctx.literal(s.loc, type->plain, c->bits);
      }
      static_initialize(ctx, *v, true);
      ctx.globals.emplace(id, v);
    }
    for (auto &sa : pattern.static_asserts) {
      auto expr =
          require_input(sa.condition->substitute(ctx, def, scopes.back()));
      if (!constant(ctx, boolean(expr)))
        diagnostic(sa.loc,
                   sa.message.empty()
                       ? "static assertion failed"
                       : "static assertion failed: " + sa.message,
                   "E.static_assert");
    }
    for (auto &ue : pattern.using_enums) {
      for (auto *member : ctx.enumerators.at(ue.type)) {
        auto [ins, added] =
            ctx.globals.emplace(record.name + "::" + member->name, member);
        if (!added && ins->second != member)
          diagnostic(ue.loc, "conflicting using enum declaration",
                     "E.enum.conflict");
      }
      record.using_enums.push_back({ue.type, ue.loc, ue.access});
    }
    for (auto &field : pattern.fields) {
      auto type = require_input(field.type.substitute(ctx, def, scopes.back()));
      auto &loc = field.loc;
      if (field.mutable_field)
        check_mutable(type, loc);
      if (type->k == K::Void)
        diagnostic(loc, "object cannot have type void");
      complete_class(type, loc);
      if (type->object() && type->record->abstract)
        diagnostic(loc, "object of abstract class type '" + type->name + "'",
                   "E.class.abstract");
      if (type->incomplete())
        diagnostic(loc, "incomplete object type '" + type->name + "'");
      auto v = ctx.variable(field.name, type, loc, Storage::Field);
      v->owner = &record;
      v->declared_at = ++record.declaration_count;
      v->mutable_field = field.mutable_field;
      v->access = field.access;
      v->no_unique_address = field.no_unique_address;
      if (field.alignment_expr) {
        auto expr = require_input(
            field.alignment_expr->substitute(ctx, def, scopes.back()));
        auto a = constant(ctx, expr);
        if (a == 0 || a > 4096 || !std::has_single_bit(a) ||
            int(a) < type->align())
          diagnostic(loc, "invalid alignment specifier", "E.attr.alignas");
        v->alignment = int(a);
      }
      if (field.bit_width) {
        auto expr =
            require_input(field.bit_width->substitute(ctx, def, scopes.back()));
        auto w = constant(ctx, expr);
        if (!type->integral() || w == 0 || int(w) > type->size() * 8 ||
            field.no_unique_address || field.alignment_expr)
          diagnostic(loc, "invalid bit-field width", "E.layout.bitfield");
        v->bit_width = int(w);
      }
      if (field.has_initializer()) {
        v->pending_default = true;
        ctx.dependent_defaults.emplace(
            v, Context::DependentDefault{&def, scopes.back(), &record,
                                         field.init_loc, field.value_init,
                                         field.brace_init, field.default_value,
                                         template_depth});
      }
      add_field(record, *v);
    }
    record.layout_dispatch();
    place_empty_bases(record);
    record.size = int(align_up(std::max(1, record.size), record.align));
    record.complete = true;
    for (auto &eq : pattern.defaulted_eqs) {
      if (eq.constraint_expr) {
        bool satisfied =
            constant(ctx, boolean(require_input(eq.constraint_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        if (!satisfied)
          continue;
      }
      Function f;
      f.loc = eq.loc;
      if (eq.is_spaceship) {
        if (eq.ordering.empty()) {
          f.result = ty[K::Auto];
        } else {
          auto it = ctx.names.find("std::" + eq.ordering);
          if (it == ctx.names.end())
            diagnostic(eq.loc, "defaulted three-way comparison needs <compare>",
                       "E.compare.header");
          f.result = it->second;
        }
      } else {
        f.result = ty[K::Bool];
      }
      f.constant = true;
      f.defaulted = true;
      f.constrained = bool(eq.constraint_expr);
      f.inline_decl = true;
      f.weak = true;
      f.defined = true;
      if (eq.noexcept_expr) {
        f.no_throw =
            constant(ctx, boolean(require_input(eq.noexcept_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        f.explicit_noexcept = true;
      } else {
        f.no_throw = eq.is_noexcept;
        f.explicit_noexcept = eq.is_noexcept;
      }
      string opname = eq.is_spaceship ? "operator<=>" : "operator==";
      if (!eq.is_friend) {
        f.owner = &record;
        f.name = record.name + "::" + opname;
        f.access = eq.access;
        f.declared_at = ++record.declaration_count;
        f.is_const = true;
        Ty param_ty = ty.ref(ty.qualify(record.type, true));
        f.params.push_back(
            ctx.variable("", param_ty, eq.loc, Storage::Parameter));
        f.self = ctx.variable("this", ty.ptr(ty.qualify(record.type, true)),
                              eq.loc, Storage::Parameter);
      } else {
        f.name = (def.scope.empty() ? "" : def.scope + "::") + opname;
        Ty param_ty =
            eq.by_value ? record.type : ty.ref(ty.qualify(record.type, true));
        f.params.push_back(
            ctx.variable("", param_ty, eq.loc, Storage::Parameter));
        f.params.push_back(
            ctx.variable("", param_ty, eq.loc, Storage::Parameter));
        f.hidden_in.push_back(&record);
      }
      f.symbol = ctx.mangle(f);
      if (eq.constraint_expr)
        f.symbol +=
            "$Q" +
            hex_bytes(render(eq.constraint_expr->canonical_tokens(def), true));
      auto *entry = ctx.introduce_function(std::move(f));
      if (eq.constraint_expr)
        ctx.member_constraints.insert_or_assign(
            entry, MemberConstraint{
                       DelayedBody{eq.constraint_expr->canonical_tokens(def),
                                   scopes, def.scope, &record, template_depth},
                       entry->self, true});
      if (eq.is_friend)
        record.friend_functions.insert(entry);
      record.comparisons.push_back(entry);
    }
    if (!record.comparisons.empty())
      define_comparisons(record);
    auto eval_init_expr =
        [&](auto &&self_fn, Ty target, const DependentValue &node,
            Variable *self,
            const vector<TemplateArgument> &param_bindings) -> Expr {
      if (node.is_init) {
        if (node.elements.empty())
          return initialize(target, ctx.make(N::Init, node.loc), true);
        bool is_arr = target->array();
        bool is_agg = target->object() && !target->record->is_union &&
                      target->record->aggregate();
        if (!is_arr && !is_agg) {
          if (target->object() && !target->record->is_union) {
            Args items;
            items.reserve(node.elements.size());
            for (auto &el : node.elements)
              items.push_back(require_input(
                  el->substitute(ctx, def, scopes.back(), nullptr, self,
                                 &record, &param_bindings)));
            auto list = ctx.make(N::Init, node.loc, nullptr, std::move(items));
            return initialize(target, list, true);
          }
          diagnostic(node.loc, "invalid aggregate initializer");
        }
        size_t max_count =
            is_arr ? size_t(target->count) : target->record->fields.size();
        if (node.elements.size() > max_count)
          diagnostic(node.loc, "too many initializers");
        Args items;
        items.reserve(node.elements.size());
        for (size_t i = 0; i < node.elements.size(); ++i) {
          Ty elem_type =
              is_arr ? target->elem : target->record->fields[i]->type;
          items.push_back(self_fn(self_fn, elem_type, *node.elements[i], self,
                                  param_bindings));
        }
        auto list = ctx.make(N::Init, node.loc, nullptr, std::move(items));
        return initialize(target, list, true);
      }
      auto sub = require_input(node.substitute(ctx, def, scopes.back(), nullptr,
                                               self, &record, &param_bindings));
      return initialize(target, sub);
    };
    struct DefinedCtor {
      Function *fn;
      const DependentClass::Ctor *tc;
      vector<TemplateArgument> param_bindings;
    };
    vector<DefinedCtor> defined_ctors;
    for (auto &tc : pattern.ctors) {
      if (tc.constraint_expr) {
        bool satisfied =
            constant(ctx, boolean(require_input(tc.constraint_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        if (!satisfied)
          continue;
      }
      Function f;
      f.owner = &record;
      f.name = record.name + "::" + unqualified(record.name);
      f.loc = tc.loc;
      f.access = tc.access;
      f.declared_at = ++record.declaration_count;
      f.ctor = true;
      f.constrained = bool(tc.constraint_expr);
      f.result = ty[K::Void];
      f.explicit_ctor =
          tc.explicit_expr
              ? constant(ctx,
                         boolean(require_input(tc.explicit_expr->substitute(
                             ctx, def, scopes.back())))) != 0
              : tc.is_explicit;
      f.constant = tc.is_constexpr || tc.is_consteval;
      f.immediate = tc.is_consteval;
      if (tc.noexcept_expr) {
        f.no_throw =
            constant(ctx, boolean(require_input(tc.noexcept_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        f.explicit_noexcept = true;
      } else {
        f.no_throw = tc.is_noexcept;
        f.explicit_noexcept = tc.is_noexcept;
      }
      f.self =
          ctx.variable("this", ty.ptr(record.type), tc.loc, Storage::Parameter);
      if (tc.is_deleted || (tc.is_defaulted && (tc.is_copy || tc.is_move))) {
        if (tc.is_copy)
          f.params.push_back(ctx.variable("",
                                          ty.ref(ty.qualify(record.type, true)),
                                          tc.loc, Storage::Parameter));
        else if (tc.is_move)
          f.params.push_back(ctx.variable("", ty.ref(record.type, true), tc.loc,
                                          Storage::Parameter));
        f.defaulted = tc.is_defaulted;
        f.is_deleted = tc.is_deleted;
        f.deletion_message = tc.deletion_message;
        f.inline_decl = !tc.is_deleted;
        f.weak = true;
        f.defined = true;
        if (tc.is_defaulted)
          f.body = ctx.make(N::Block, tc.loc, nullptr, {});
        f.symbol = ctx.mangle(f);
        if (tc.constraint_expr)
          f.symbol +=
              "$Q" + hex_bytes(render(tc.constraint_expr->canonical_tokens(def),
                                      true));
        Function *introduced = ctx.introduce_function(std::move(f));
        if (tc.constraint_expr)
          ctx.member_constraints.insert_or_assign(
              introduced,
              MemberConstraint{
                  DelayedBody{tc.constraint_expr->canonical_tokens(def), scopes,
                              def.scope, &record, template_depth},
                  introduced->self, true});
        continue;
      }
      f.defaulted = tc.is_defaulted;
      vector<TemplateArgument> param_bindings;
      param_bindings.reserve(tc.params.size());
      for (auto &tp : tc.params) {
        auto pt = require_input(
            tp.type.substitute(ctx, def, scopes.back(), record.type));
        complete_class(pt, tp.loc);
        if (!pt || pt->k == K::Void || pt->array())
          diagnostic(tp.loc, "invalid parameter type in template constructor");
        auto *param = ctx.variable(tp.name, pt, tp.loc, Storage::Parameter);
        if (tp.default_value)
          param->init = eval_init_expr(eval_init_expr, pt, *tp.default_value,
                                       nullptr, {});
        f.params.push_back(param);
        param_bindings.push_back({nullptr, ctx.use(param, tp.loc)});
      }
      f.inline_decl = true;
      f.weak = true;
      f.defined = true;
      f.symbol = ctx.mangle(f);
      if (tc.constraint_expr)
        f.symbol +=
            "$Q" +
            hex_bytes(render(tc.constraint_expr->canonical_tokens(def), true));
      Function *introduced = ctx.introduce_function(std::move(f));
      if (tc.constraint_expr)
        ctx.member_constraints.insert_or_assign(
            introduced,
            MemberConstraint{
                DelayedBody{tc.constraint_expr->canonical_tokens(def), scopes,
                            def.scope, &record, template_depth},
                introduced->self, true});
      defined_ctors.push_back({introduced, &tc, std::move(param_bindings)});
    }
    for (auto &mt : pattern.member_templates) {
      auto &t = ctx.templates.emplace_back();
      t.name = record.name + "::" + mt.name;
      t.scope = def.scope;
      t.loc = mt.loc;
      t.owner = &record;
      t.access = mt.access;
      t.declared_at = ++record.declaration_count;
      t.first_declaration = ++ctx.declarations.epoch;
      t.params = mt.template_params;
      t.environment = {scopes.back()};
      auto fp = std::make_shared<DependentFunction>();
      fp->loc = mt.loc;
      fp->outer_params = def.params;
      fp->result = mt.result;
      fp->deduced_result = mt.deduced_result;
      fp->params = mt.params;
      fp->return_expr = mt.return_expr;
      fp->is_static = mt.is_static;
      fp->is_const = mt.is_const;
      fp->ref_qualifier = mt.ref_qualifier;
      fp->is_constexpr = mt.is_constexpr;
      fp->is_consteval = mt.is_consteval;
      fp->is_inline = true;
      fp->is_noexcept = mt.is_noexcept;
      fp->noexcept_expr = mt.noexcept_expr;
      Template combined = t;
      combined.params = def.params;
      combined.params.insert(combined.params.end(), t.params.begin(),
                             t.params.end());
      t.body = fp->canonical_signature(combined);
      if (mt.constraint_expr)
        t.constraint = mt.constraint_expr->canonical_tokens(combined);
      t.func_pattern = std::move(fp);
      ctx.generic[t.name].push_back(&t);
    }
    {
      auto saved_owner = owner;
      auto saved_fn = fn;
      auto saved_self = self;
      for (auto &entry : defined_ctors) {
        Function &f = *entry.fn;
        const auto &tc = *entry.tc;
        auto &param_bindings = entry.param_bindings;
        owner = &record;
        fn = &f;
        self = f.self;
        if (tc.inits.size() == 1 && tc.inits[0].delegating) {
          const auto &ci = tc.inits[0];
          Expr delegate = nullptr;
          if (ci.value_init) {
            delegate = default_initialize(record.type, ci.loc, true);
          } else {
            Args ctor_args;
            ctor_args.reserve(ci.args.size());
            for (auto &a : ci.args)
              ctor_args.push_back(require_input(
                  a->substitute(ctx, def, scopes.back(), nullptr, f.self,
                                &record, &param_bindings)));
            delegate = construct(record.type, ctor_args, ci.loc);
          }
          auto *target = delegate->fn;
          while (target) {
            if (target == &f)
              diagnostic(ci.loc, "cyclic constructor delegation",
                         "E.class.delegate_cycle");
            auto *body = target->body;
            if (!body || body->children.empty() ||
                body->arg()->kind != N::Delegate)
              break;
            target = body->arg()->arg()->fn;
          }
          require_destructor(record.type, tc.loc);
          f.body =
              ctx.make(N::Block, tc.loc, nullptr,
                       {ctx.make(N::Delegate, ci.loc, nullptr, {delegate})});
          continue;
        }
        Args stmts;
        bool set_dynamic = record.polymorphic();
        for (auto *field : record.fields) {
          if (set_dynamic && !field->is_base) {
            stmts.push_back(ctx.make(N::SetDynamic, tc.loc));
            set_dynamic = false;
          }
          const DependentClass::CtorInit *matched = nullptr;
          if (field->is_base) {
            std::optional<size_t> bi;
            for (size_t i = 0; i < record.bases.size(); ++i)
              if (record.bases[i] == field) {
                bi = i;
                break;
              }
            if (bi) {
              for (auto &ci : tc.inits)
                if (ci.base_index == bi) {
                  matched = &ci;
                  break;
                }
            }
          } else {
            for (auto &ci : tc.inits)
              if (!ci.base_index && ci.target == field->name) {
                matched = &ci;
                break;
              }
          }
          Expr val = nullptr;
          auto saved_base = initializing_base;
          if (field->is_base)
            initializing_base = field->type->record;
          if (matched) {
            if (matched->value_init) {
              val = default_initialize(field->type, matched->loc, true);
            } else if (field->is_base || (field->type->object() &&
                                          (matched->args.size() > 1 ||
                                           !matched->args[0]->is_init))) {
              if (matched->args.size() == 1 && matched->args[0]->is_init) {
                val = eval_init_expr(eval_init_expr, field->type,
                                     *matched->args[0], f.self, param_bindings);
              } else {
                Args ctor_args;
                ctor_args.reserve(matched->args.size());
                for (auto &a : matched->args)
                  ctor_args.push_back(require_input(
                      a->substitute(ctx, def, scopes.back(), nullptr, f.self,
                                    &record, &param_bindings)));
                val = construct(field->type, ctor_args, matched->loc);
              }
            } else {
              if (matched->args.size() != 1)
                diagnostic(matched->loc, "invalid member initializer");
              val = eval_init_expr(eval_init_expr, field->type,
                                   *matched->args[0], f.self, param_bindings);
            }
          } else {
            val = member_default(field, tc.loc);
            if (!val && (field->is_base || field->type->aggregate()))
              val = default_initialize(field->type, field->loc);
            if (!val && field->type->ref())
              diagnostic(tc.loc, "uninitialized reference member");
          }
          initializing_base = saved_base;
          if (val) {
            auto n = ctx.make(N::Decl, val->loc, nullptr, {val});
            n->var = field;
            stmts.push_back(n);
          }
        }
        if (set_dynamic)
          stmts.push_back(ctx.make(N::SetDynamic, tc.loc));
        f.body = ctx.make(N::Block, tc.loc, nullptr, std::move(stmts));
      }
      owner = saved_owner;
      fn = saved_fn;
      self = saved_self;
    }
    for (auto &ta : pattern.assigns) {
      if (ta.constraint_expr) {
        bool satisfied =
            constant(ctx, boolean(require_input(ta.constraint_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        if (!satisfied)
          continue;
      }
      Function f;
      f.owner = &record;
      f.name = record.name + "::operator=";
      f.loc = ta.loc;
      f.access = ta.access;
      f.declared_at = ++record.declaration_count;
      f.result = ty.ref(record.type);
      f.constant = ta.is_constexpr;
      f.constrained = bool(ta.constraint_expr);
      if (ta.noexcept_expr) {
        f.no_throw =
            constant(ctx, boolean(require_input(ta.noexcept_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        f.explicit_noexcept = true;
      } else {
        f.no_throw = ta.is_noexcept;
        f.explicit_noexcept = ta.is_noexcept;
      }
      f.defaulted = ta.is_defaulted;
      f.is_deleted = ta.is_deleted;
      f.deletion_message = ta.deletion_message;
      f.inline_decl = !ta.is_deleted;
      f.weak = true;
      f.defined = true;
      Ty ptype = ta.is_move ? ty.ref(record.type, true)
                            : ty.ref(ty.qualify(record.type, true));
      f.params.push_back(ctx.variable("", ptype, ta.loc, Storage::Parameter));
      f.self =
          ctx.variable("this", ty.ptr(record.type), ta.loc, Storage::Parameter);
      if (ta.is_defaulted)
        f.body = ctx.make(N::Block, ta.loc, nullptr, {});
      f.symbol = ctx.mangle(f);
      if (ta.constraint_expr)
        f.symbol +=
            "$Q" +
            hex_bytes(render(ta.constraint_expr->canonical_tokens(def), true));
      Function *introduced = ctx.introduce_function(std::move(f));
      if (ta.constraint_expr)
        ctx.member_constraints.insert_or_assign(
            introduced,
            MemberConstraint{
                DelayedBody{ta.constraint_expr->canonical_tokens(def), scopes,
                            def.scope, &record, template_depth},
                introduced->self, true});
    }
    struct DefinedDtor {
      Function *fn;
      const DependentClass::SpecialDtor *td;
    };
    vector<DefinedDtor> defined_dtors;
    for (auto &td : pattern.dtors) {
      if (td.constraint_expr) {
        bool satisfied =
            constant(ctx, boolean(require_input(td.constraint_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        if (!satisfied)
          continue;
      }
      Function f;
      f.owner = &record;
      f.name = record.name + "::~" + unqualified(record.name);
      f.loc = td.loc;
      f.access = td.access;
      f.declared_at = ++record.declaration_count;
      f.dtor = true;
      f.result = ty[K::Void];
      f.constant = td.is_constexpr;
      f.constrained = bool(td.constraint_expr);
      if (td.noexcept_expr) {
        f.no_throw =
            constant(ctx, boolean(require_input(td.noexcept_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        f.explicit_noexcept = true;
      } else {
        f.no_throw = td.is_noexcept;
        f.explicit_noexcept = td.is_noexcept;
      }
      f.defaulted = td.is_defaulted;
      f.is_deleted = td.is_deleted;
      f.deletion_message = td.deletion_message;
      f.inline_decl = !td.is_deleted;
      f.weak = true;
      f.defined = true;
      f.self =
          ctx.variable("this", ty.ptr(record.type), td.loc, Storage::Parameter);
      if (td.is_defaulted)
        f.body = ctx.make(N::Block, td.loc, nullptr, {});
      f.symbol = ctx.mangle(f);
      if (td.constraint_expr)
        f.symbol +=
            "$Q" +
            hex_bytes(render(td.constraint_expr->canonical_tokens(def), true));
      Function *introduced = ctx.introduce_function(std::move(f));
      if (td.constraint_expr)
        ctx.member_constraints.insert_or_assign(
            introduced,
            MemberConstraint{
                DelayedBody{td.constraint_expr->canonical_tokens(def), scopes,
                            def.scope, &record, template_depth},
                introduced->self, true});
      if (td.body)
        defined_dtors.push_back({introduced, &td});
    }
    for (auto &tm : pattern.methods) {
      if (tm.constraint_expr) {
        bool satisfied =
            constant(ctx, boolean(require_input(tm.constraint_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        if (!satisfied)
          continue;
      }
      Ty res = nullptr;
      if (tm.deduced_result != DeducedReturn::None) {
        res = tm.deduced_result == DeducedReturn::DecltypeAuto
                  ? ty.decltype_auto
                  : ty[K::Auto];
      } else {
        res = require_input(
            tm.result.substitute(ctx, def, scopes.back(), record.type));
        complete_class(res, tm.loc);
        if (!res || res->is_volatile ||
            (!res->ref() && res->k != K::Void && res->incomplete()) ||
            (tm.is_conversion && res->k == K::Void))
          diagnostic(tm.loc, "invalid return type in template member function");
      }
      Function f;
      f.owner = &record;
      f.name = tm.is_conversion ? record.name + "::operator " + res->name
                                : record.name + "::" + tm.name;
      f.constrained = bool(tm.constraint_expr);
      f.explicit_ctor =
          tm.is_conversion &&
          (tm.explicit_expr
               ? constant(ctx,
                          boolean(require_input(tm.explicit_expr->substitute(
                              ctx, def, scopes.back())))) != 0
               : tm.is_explicit);
      f.loc = tm.loc;
      f.access = tm.access;
      f.declared_at = ++record.declaration_count;
      f.result = res;
      if (tm.deduced_result != DeducedReturn::None)
        f.return_pattern = res;
      f.is_static = tm.is_static;
      f.is_const = tm.is_const;
      f.ref_qualifier = tm.ref_qualifier;
      f.constant = tm.is_constexpr || tm.is_consteval;
      f.immediate = tm.is_consteval;
      f.is_deleted = tm.is_deleted;
      f.deletion_message = tm.deletion_message;
      f.inline_decl = !tm.is_deleted;
      f.weak = true;
      f.defined = true;
      if (tm.noexcept_expr) {
        f.no_throw =
            constant(ctx, boolean(require_input(tm.noexcept_expr->substitute(
                              ctx, def, scopes.back())))) != 0;
        f.explicit_noexcept = true;
      } else {
        f.no_throw = tm.is_noexcept;
        f.explicit_noexcept = tm.is_noexcept;
      }
      vector<TemplateArgument> param_bindings;
      param_bindings.reserve(tm.params.size());
      for (auto &tp : tm.params) {
        auto pt = require_input(
            tp.type.substitute(ctx, def, scopes.back(), record.type));
        complete_class(pt, tp.loc);
        if (!pt || pt->k == K::Void || pt->array())
          diagnostic(tp.loc,
                     "invalid parameter type in template member function");
        auto *param = ctx.variable(tp.name, pt, tp.loc, Storage::Parameter);
        param->object_parameter = tp.is_object_param;
        if (tp.default_value)
          param->init = eval_init_expr(eval_init_expr, pt, *tp.default_value,
                                       nullptr, {});
        f.params.push_back(param);
        param_bindings.push_back({nullptr, ctx.use(param, tp.loc)});
      }
      if (!f.is_static && (f.params.empty() || !f.params[0]->object_parameter))
        f.self = ctx.variable(
            "this", ty.ptr(ty.qualify(record.type, f.is_const, false)), tm.loc,
            Storage::Parameter);
      f.instantiated = true;
      f.pattern = &def;
      f.symbol = ctx.mangle(f);
      if (tm.constraint_expr)
        f.symbol +=
            "$Q" +
            hex_bytes(render(tm.constraint_expr->canonical_tokens(def), true));
      Function *mf = ctx.introduce_function(std::move(f));
      if (tm.constraint_expr)
        ctx.member_constraints.insert_or_assign(
            mf, MemberConstraint{
                    DelayedBody{tm.constraint_expr->canonical_tokens(def),
                                scopes, def.scope, &record, template_depth},
                    mf->self, true});
      if (!tm.is_deleted) {
        DelayedBody db{{}, {scopes.back()}, def.scope, &record, template_depth};
        db.semantic_def = &def;
        db.semantic_body = tm.return_expr;
        ctx.delayed.emplace(mf, std::move(db));
      }
    }
    for (auto &mt : pattern.member_templates) {
      auto &t = ctx.templates.emplace_back();
      t.name = record.name + "::" + mt.name;
      t.scope = def.scope;
      t.loc = mt.loc;
      t.owner = &record;
      t.access = mt.access;
      t.declared_at = ++record.declaration_count;
      t.first_declaration = ++ctx.declarations.epoch;
      t.params = mt.template_params;
      t.environment = {scopes.back()};
      auto fp = std::make_shared<DependentFunction>();
      fp->loc = mt.loc;
      fp->outer_params = def.params;
      fp->result = mt.result;
      fp->deduced_result = mt.deduced_result;
      fp->params = mt.params;
      fp->return_expr = mt.return_expr;
      fp->is_static = mt.is_static;
      fp->is_const = mt.is_const;
      fp->ref_qualifier = mt.ref_qualifier;
      fp->is_constexpr = mt.is_constexpr;
      fp->is_consteval = mt.is_consteval;
      fp->is_inline = true;
      fp->is_noexcept = mt.is_noexcept;
      fp->noexcept_expr = mt.noexcept_expr;
      Template combined = t;
      combined.params = def.params;
      combined.params.insert(combined.params.end(), t.params.begin(),
                             t.params.end());
      t.body = fp->canonical_signature(combined);
      if (mt.constraint_expr)
        t.constraint = mt.constraint_expr->canonical_tokens(combined);
      t.func_pattern = std::move(fp);
      ctx.generic[t.name].push_back(&t);
    }
    {
      auto saved_owner = owner;
      auto saved_fn = fn;
      auto saved_self = self;
      for (auto &entry : defined_ctors) {
        if (!entry.tc->body)
          continue;
        owner = &record;
        fn = entry.fn;
        self = entry.fn->self;
        auto prev_body = std::move(entry.fn->body);
        instantiate_semantic_method(entry.fn, def, *entry.tc->body);
        prev_body->children.push_back(entry.fn->body);
        entry.fn->body = std::move(prev_body);
      }
      for (auto &entry : defined_dtors) {
        owner = &record;
        fn = entry.fn;
        self = entry.fn->self;
        instantiate_semantic_method(entry.fn, def, *entry.td->body);
      }
      owner = saved_owner;
      fn = saved_fn;
      self = saved_self;
    }
    for (auto &mu : pattern.member_usings) {
      auto bt = require_input(mu.base.substitute(ctx, def, scopes.back()));
      if (!bt || !bt->object())
        diagnostic(mu.loc, "invalid base in using-declaration");
      complete_class(bt, mu.loc);
      Record *declaring = bt->record;
      if (record.offset_to(declaring, false) < 0)
        diagnostic(mu.loc, "using-declaration names a non-base class");
      auto injected = unqualified(declaring->primary_template
                                      ? declaring->primary_template->name
                                      : declaring->name);
      if (mu.name == injected) {
        auto it = std::ranges::find_if(record.bases, [&](auto *b) {
          return b->type->plain == declaring->type->plain;
        });
        if (it == record.bases.end())
          diagnostic(mu.loc, "inherited constructor names a non-direct base");
        if (std::ranges::find(record.inherited_bases, *it) ==
            record.inherited_bases.end()) {
          record.inherited_bases.push_back(*it);
          ctx.inheriting[record.name + "::" + unqualified(record.name)] =
              &record;
        }
      } else {
        record.imports[mu.name].push_back({declaring, mu.access});
        auto source = declaring->name + "::" + mu.name;
        auto dest = record.name + "::" + mu.name;
        if (auto found = ctx.overloads.find(source);
            found != ctx.overloads.end()) {
          auto &set = ctx.overloads[dest];
          for (auto *method : found->second) {
            auto hides = [&](Function *decl) {
              if (method == decl)
                return true;
              return decl->owner == &record &&
                     method->is_const == decl->is_const &&
                     method->is_volatile == decl->is_volatile &&
                     method->variadic == decl->variadic &&
                     method->ref_qualifier == decl->ref_qualifier &&
                     std::ranges::equal(
                         method->params, decl->params, [](auto a, auto b) {
                           return a->type->plain == b->type->plain;
                         });
            };
            if (std::ranges::none_of(set, hides))
              set.push_back(method);
          }
        }
        if (auto tit = ctx.names.find(source);
            tit != ctx.names.end() && !ctx.names.contains(dest)) {
          ctx.names[dest] = tit->second;
          ctx.type_access[dest] = {&record, mu.access};
        }
      }
    }
    observe_layout(ctx, record, "definition");
    complete_special_members(record);
    if (record.virtual_destructor && !record.abstract) {
      record.deallocation =
          select_deallocation(record.type, record.loc, false, false);
      if (!record.destructor.deleted)
        request_destruction(record, record.loc, true);
    }
  };
  instantiate(instantiate, *def.class_pattern, record);
}

void Parser::instantiate_semantic_method(Function *f, const Template &def,
                                         const DependentValue &root) {
  Record &record = *f->owner;
  auto saved_owner = owner;
  auto saved_fn = fn;
  auto saved_self = self;
  owner = &record;
  fn = f;
  self = f->self;
  vector<TemplateArgument> param_bindings;
  param_bindings.reserve(f->params.size());
  for (auto *param : f->params)
    param_bindings.push_back({nullptr, ctx.use(param, param->loc)});
  auto eval_ret = [&](auto &&self_fn, Ty target, const DependentValue &node,
                      Variable *cur_self,
                      const vector<TemplateArgument> &bindings) -> Expr {
    if (node.is_init) {
      if (node.elements.empty())
        return initialize(target, ctx.make(N::Init, node.loc), true);
      bool is_arr = target->array();
      bool is_agg = target->object() && !target->record->is_union &&
                    target->record->aggregate();
      if (!is_arr && !is_agg) {
        if (target->object() && !target->record->is_union) {
          Args items;
          items.reserve(node.elements.size());
          for (auto &el : node.elements)
            items.push_back(
                require_input(el->substitute(ctx, def, scopes.back(), nullptr,
                                             cur_self, &record, &bindings)));
          auto list = ctx.make(N::Init, node.loc, nullptr, std::move(items));
          return initialize(target, list, true);
        }
        diagnostic(node.loc, "invalid aggregate initializer");
      }
      size_t max_count =
          is_arr ? size_t(target->count) : target->record->fields.size();
      if (node.elements.size() > max_count)
        diagnostic(node.loc, "too many initializers");
      Args items;
      items.reserve(node.elements.size());
      for (size_t i = 0; i < node.elements.size(); ++i) {
        Ty elem_type = is_arr ? target->elem : target->record->fields[i]->type;
        items.push_back(
            self_fn(self_fn, elem_type, *node.elements[i], cur_self, bindings));
      }
      auto list = ctx.make(N::Init, node.loc, nullptr, std::move(items));
      return initialize(target, list, true);
    }
    auto sub = require_input(node.substitute(ctx, def, scopes.back(), nullptr,
                                             cur_self, &record, &bindings));
    return initialize(target, sub);
  };
  auto emit_stmt = [&](auto &&self_fn, const DependentValue &node) -> Expr {
    if ((node.op == "bind" || node.op == "bind_constexpr") && node.left &&
        node.right && !node.bind_names.empty()) {
      Expr init_expr = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      Ty pat = ty[K::Auto];
      if (node.let_const)
        pat = ty.qualify(pat, true);
      if (node.let_decl == K::Ref)
        pat = ty.ref(pat, false);
      else if (node.let_decl == K::RRef)
        pat = ty.ref(pat, true);
      Spec spec;
      spec.constant = node.op == "bind_constexpr";
      Tokens btoks;
      btoks.reserve(node.bind_names.size());
      for (auto &bn : node.bind_names)
        btoks.push_back({Kind::Id, bn, node.loc});
      Vars bound_vars;
      push();
      Expr decl = decompose(btoks, pat, spec, init_expr, false, &bound_vars);
      for (auto *bv : bound_vars)
        param_bindings.push_back({nullptr, ctx.use(bv, node.loc)});
      Expr rest = self_fn(self_fn, *node.right);
      param_bindings.resize(param_bindings.size() - bound_vars.size());
      leave();
      return ctx.make(N::Block, node.loc, nullptr, {decl, rest});
    }
    if ((node.op == "let" || node.op == "let_constexpr") && node.left &&
        node.right && !node.field_name.empty()) {
      Expr init_expr = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      bool is_ce = node.op == "let_constexpr";
      bool is_auto = !node.let_self && !node.cast_param && !node.cast_kind;
      Ty var_type = init_expr->type->plain;
      if (node.let_self) {
        var_type = record.type;
      } else if (node.cast_param) {
        auto it = scopes.back().names.find(def.params[*node.cast_param].name);
        if (it == scopes.back().names.end() || !it->second)
          diagnostic(node.loc, "unbound type template parameter");
        var_type = it->second;
      } else if (node.cast_kind) {
        var_type = ctx.types[*node.cast_kind];
      } else if (node.let_decl == K::Ptr) {
        if (!var_type->ptr())
          diagnostic(node.loc, "pointer local requires a pointer initializer");
        var_type = var_type->elem->plain;
      }
      bool deduced_const =
          is_auto && node.let_decl != K::Void &&
          (node.let_decl == K::Ptr
               ? (init_expr->type->plain->ptr() &&
                  init_expr->type->plain->elem->is_const)
               : (init_expr->type->ref() ? init_expr->type->elem->is_const
                                         : init_expr->type->is_const));
      bool base_const = node.let_const || deduced_const;
      bool qconst = base_const || (is_ce && node.let_decl == K::Void);
      if (node.let_decl == K::Ptr) {
        var_type =
            ctx.types.ptr(ctx.types.qualify(var_type, base_const, false));
        if (is_ce)
          var_type = ctx.types.qualify(var_type, true, false);
      } else if (node.let_decl == K::Ref) {
        var_type = ctx.types.ref(ctx.types.qualify(var_type, qconst, false));
      } else if (node.let_decl == K::RRef) {
        bool lval = is_auto && init_expr->lvalue;
        var_type =
            ctx.types.ref(ctx.types.qualify(var_type, qconst, false), !lval);
      } else if (qconst) {
        var_type = ctx.types.qualify(var_type, true, false);
      }
      if (!var_type->ref())
        complete_class(var_type, node.loc);
      init_expr = initialize(var_type, init_expr);
      auto *lv =
          ctx.variable(node.field_name, var_type, node.loc, Storage::Local);
      lv->constant = is_ce;
      lv->init = init_expr;
      if (is_ce && !var_type->ref()) {
        if (auto c = try_constant(ctx, init_expr, true);
            c && c->address.empty())
          lv->folded = ctx.literal(node.loc, var_type->plain, c->bits);
      }
      Expr decl = ctx.make(N::Decl, node.loc, nullptr, {init_expr});
      decl->var = lv;
      param_bindings.push_back({nullptr, ctx.use(lv, node.loc)});
      Expr rest = self_fn(self_fn, *node.right);
      param_bindings.pop_back();
      return ctx.make(N::Block, node.loc, nullptr, {decl, rest});
    }
    if (node.op == "void_empty")
      return ctx.make(N::Block, node.loc, nullptr, {});
    if (node.op == "void_return") {
      if (f->return_pattern) {
        if (f->return_pattern->k != K::Auto)
          diagnostic(node.loc, "cannot deduce return type from void",
                     "E.deduction.return");
        if (!f->result->placeholder() && f->result != ty[K::Void])
          diagnostic(node.loc, "inconsistent deduced return types",
                     "E.deduction.return");
        f->result = ty[K::Void];
      }
      return ctx.make(N::Return, node.loc, nullptr, {});
    }
    if (node.op == "break")
      return ctx.make(N::Break, node.loc);
    if (node.op == "continue")
      return ctx.make(N::Continue, node.loc);
    if (node.op == "while" && node.left && node.right) {
      Expr cond = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      Expr body = self_fn(self_fn, *node.right);
      return ctx.make(N::While, node.loc, nullptr, {boolean(cond), body});
    }
    if (node.op == "do_while" && node.left && node.right) {
      Expr cond = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      Expr body = self_fn(self_fn, *node.right);
      return ctx.make(N::Do, node.loc, nullptr, {boolean(cond), body});
    }
    if (node.op == "switch" && node.left && node.right) {
      Expr cond = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      Expr body = self_fn(self_fn, *node.right);
      return ctx.make(N::Switch, node.loc, nullptr, {cond, body});
    }
    if (node.op == "case" && node.left) {
      Expr val = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      uint64_t bits = constant(ctx, val);
      Expr child = node.right ? self_fn(self_fn, *node.right)
                              : ctx.make(N::Empty, node.loc);
      auto n = ctx.make(N::Case, node.loc, nullptr, {child}, "case");
      n->bits = bits;
      return n;
    }
    if (node.op == "default") {
      Expr child = node.right ? self_fn(self_fn, *node.right)
                              : ctx.make(N::Empty, node.loc);
      return ctx.make(N::Case, node.loc, nullptr, {child}, "default");
    }
    if (node.op == "range_for" && node.left && node.right &&
        (!node.field_name.empty() || !node.bind_names.empty())) {
      Expr source = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      auto type = source->type;
      if (type && type->object())
        complete_class(type, node.loc);
      if (!type || !type->aggregate())
        diagnostic(node.loc, "range must be an array or class");
      Ty range_ref = source->lvalue ? ty.ref(type, false) : ty.ref(type, true);
      auto *rv = ctx.variable(".range", range_ref, node.loc, Storage::Local);
      rv->init = initialize(range_ref, source);
      Expr range_decl = ctx.make(N::Decl, node.loc, nullptr, {rv->init});
      range_decl->var = rv;
      Expr seq = ctx.use(rv, node.loc);
      Expr begin, end;
      if (type->array()) {
        begin = decay(seq);
        end = binary("+", begin, literal(node.loc, type->count), node.loc);
      } else if (member_owner(type->record, "begin", node.loc) &&
                 member_owner(type->record, "end", node.loc)) {
        begin = call(member(seq, "begin", node.loc, false), {}, node.loc);
        end = call(member(seq, "end", node.loc, false), {}, node.loc);
      } else {
        auto find = [&](const string &name) {
          auto set = argument_lookup(name, {seq}, node.loc);
          auto *chosen = resolve(set, {seq}, nullptr, node.loc, name);
          return invoke(chosen, {seq}, nullptr, node.loc);
        };
        begin = find("begin");
        end = find("end");
      }
      auto *it_var = ctx.variable(".begin", ty.decay(begin->type), node.loc,
                                  Storage::Local);
      it_var->init = initialize(it_var->type, begin);
      Expr it_decl = ctx.make(N::Decl, node.loc, nullptr, {it_var->init});
      it_decl->var = it_var;
      auto *stop_var =
          ctx.variable(".end", ty.decay(end->type), node.loc, Storage::Local);
      stop_var->init = initialize(stop_var->type, end);
      Expr stop_decl = ctx.make(N::Decl, node.loc, nullptr, {stop_var->init});
      stop_decl->var = stop_var;
      Expr init = ctx.make(N::Block, node.loc, nullptr,
                           {range_decl, it_decl, stop_decl}, "declarations");
      Expr iterator = ctx.use(it_var, node.loc);
      Expr cond = boolean(
          binary("!=", iterator, ctx.use(stop_var, node.loc), node.loc));
      Expr step = unary("++", iterator, node.loc);
      Expr element = unary("*", iterator, node.loc);
      if (!node.bind_names.empty()) {
        Ty pat = ty[K::Auto];
        if (node.let_const)
          pat = ty.qualify(pat, true);
        if (node.let_decl == K::Ref)
          pat = ty.ref(pat, false);
        else if (node.let_decl == K::RRef)
          pat = ty.ref(pat, true);
        Tokens btoks;
        btoks.reserve(node.bind_names.size());
        for (auto &bn : node.bind_names)
          btoks.push_back({Kind::Id, bn, node.loc});
        Vars bound_vars;
        push();
        Expr elem_decl =
            decompose(btoks, pat, Spec{}, element, false, &bound_vars);
        for (auto *bv : bound_vars)
          param_bindings.push_back({nullptr, ctx.use(bv, node.loc)});
        Expr body_stmt = self_fn(self_fn, *node.right);
        param_bindings.resize(param_bindings.size() - bound_vars.size());
        leave();
        Expr loop_body =
            ctx.make(N::Block, node.loc, nullptr, {elem_decl, body_stmt});
        return ctx.make(N::For, node.loc, nullptr,
                        {init, cond, step, loop_body});
      }
      bool is_auto = !node.let_self && !node.cast_param && !node.cast_kind;
      Ty var_type = element->type->plain;
      if (node.let_self) {
        var_type = record.type;
      } else if (node.cast_param) {
        auto it = scopes.back().names.find(def.params[*node.cast_param].name);
        if (it == scopes.back().names.end() || !it->second)
          diagnostic(node.loc, "unbound type template parameter");
        var_type = it->second;
      } else if (node.cast_kind) {
        var_type = ctx.types[*node.cast_kind];
      }
      bool deduced_const = is_auto && node.let_decl != K::Void &&
                           (element->type->ref() ? element->type->elem->is_const
                                                 : element->type->is_const);
      bool qconst = node.let_const || deduced_const;
      if (node.let_decl == K::Ref)
        var_type = ctx.types.ref(ctx.types.qualify(var_type, qconst, false));
      else if (node.let_decl == K::RRef) {
        bool lval = is_auto && element->lvalue;
        var_type =
            ctx.types.ref(ctx.types.qualify(var_type, qconst, false), !lval);
      } else if (qconst)
        var_type = ctx.types.qualify(var_type, true, false);
      if (!var_type->ref())
        complete_class(var_type, node.loc);
      Expr elem_init = initialize(var_type, element);
      auto *lv =
          ctx.variable(node.field_name, var_type, node.loc, Storage::Local);
      lv->init = elem_init;
      Expr elem_decl = ctx.make(N::Decl, node.loc, nullptr, {elem_init});
      elem_decl->var = lv;
      param_bindings.push_back({nullptr, ctx.use(lv, node.loc)});
      Expr body_stmt = self_fn(self_fn, *node.right);
      param_bindings.pop_back();
      Expr loop_body =
          ctx.make(N::Block, node.loc, nullptr, {elem_decl, body_stmt});
      return ctx.make(N::For, node.loc, nullptr, {init, cond, step, loop_body});
    }
    if (node.op == "for" && node.third) {
      Expr cond = node.left ? boolean(require_input(node.left->substitute(
                                  ctx, def, scopes.back(), nullptr, f->self,
                                  &record, &param_bindings)))
                            : nullptr;
      Expr step = node.right ? require_input(node.right->substitute(
                                   ctx, def, scopes.back(), nullptr, f->self,
                                   &record, &param_bindings))
                             : nullptr;
      Expr body = self_fn(self_fn, *node.third);
      return ctx.make(N::For, node.loc, nullptr, {nullptr, cond, step, body});
    }
    if (node.op == "void_stmt" && node.left)
      return require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
    if (node.op == "seq" && node.left && node.right) {
      Expr first =
          (node.left->op == "if" || node.left->op == "if_constexpr" ||
           node.left->op == "if_consteval" ||
           node.left->op == "if_not_consteval" || node.left->op == "let" ||
           node.left->op == "let_constexpr" || node.left->op == "bind" ||
           node.left->op == "bind_constexpr" || node.left->op == "seq" ||
           node.left->op == "void_return" || node.left->op == "void_empty" ||
           node.left->op == "void_stmt" || node.left->op == "while" ||
           node.left->op == "do_while" || node.left->op == "switch" ||
           node.left->op == "case" || node.left->op == "default" ||
           node.left->op == "for" || node.left->op == "range_for" ||
           node.left->op == "break" || node.left->op == "continue")
              ? self_fn(self_fn, *node.left)
              : require_input(node.left->substitute(ctx, def, scopes.back(),
                                                    nullptr, f->self, &record,
                                                    &param_bindings));
      Expr rest = self_fn(self_fn, *node.right);
      return ctx.make(N::Block, node.loc, nullptr, {first, rest});
    }
    if (node.op == "if_constexpr" && node.left && node.right) {
      Expr cond = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      bool taken = constant(ctx, boolean(cond)) != 0;
      if (!node.third)
        return taken ? self_fn(self_fn, *node.right)
                     : ctx.make(N::Block, node.loc, nullptr, {});
      return self_fn(self_fn, taken ? *node.right : *node.third);
    }
    if ((node.op == "if_consteval" || node.op == "if_not_consteval") &&
        node.right) {
      bool reverse = node.op == "if_not_consteval";
      Expr cond = ctx.make(N::IsConstant, node.loc, ty[K::Bool]);
      if (reverse)
        cond = unary("!", cond, node.loc);
      Expr yes = self_fn(self_fn, *node.right);
      Expr no = node.third ? self_fn(self_fn, *node.third) : nullptr;
      auto if_node = ctx.make(N::If, node.loc, nullptr, {cond, yes, no});
      if_node->text = "consteval";
      if_node->bits = reverse;
      return if_node;
    }
    if (node.op == "if" && node.left && node.right) {
      Expr cond = require_input(node.left->substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      Expr yes = self_fn(self_fn, *node.right);
      Expr no = node.third ? self_fn(self_fn, *node.third) : nullptr;
      return ctx.make(N::If, node.loc, nullptr, {boolean(cond), yes, no});
    }
    if (f->return_pattern) {
      if (node.is_init)
        diagnostic(node.loc, "cannot deduce a return type from a braced list",
                   "E.deduction.return");
      Expr sub = require_input(node.substitute(
          ctx, def, scopes.back(), nullptr, f->self, &record, &param_bindings));
      if (ctx.opt.dialect.year >= 23)
        sub = move_operand(sub);
      bool empty_ret = !sub || (sub->type && sub->type->k == K::Void);
      if (empty_ret && f->return_pattern->k != K::Auto)
        diagnostic(node.loc, "cannot deduce return type from void",
                   "E.deduction.return");
      Ty next =
          empty_ret ? ty[K::Void] : deduce(f->return_pattern, sub, node.loc);
      if (!f->result->placeholder() && f->result != next)
        diagnostic(node.loc, "inconsistent deduced return types",
                   "E.deduction.return");
      f->result = next;
      if (f->result->k == K::Void) {
        if (sub)
          return ctx.make(N::Block, node.loc, nullptr,
                          {sub, ctx.make(N::Return, node.loc, nullptr, {})});
        return ctx.make(N::Return, node.loc, nullptr, {});
      }
      Expr val = initialize_result(f->result, sub);
      return ctx.make(N::Return, node.loc, nullptr, {val});
    }
    Expr val = eval_ret(eval_ret, f->result, node, f->self, param_bindings);
    return ctx.make(N::Return, node.loc, nullptr, {val});
  };
  f->body = ctx.make(N::Block, f->loc, nullptr, {emit_stmt(emit_stmt, root)});
  if (f->return_pattern && f->result->placeholder())
    f->result = ty[K::Void];
  owner = saved_owner;
  fn = saved_fn;
  self = saved_self;
}

std::shared_ptr<const DependentVariable>
DependentVariable::parse(Context &ctx, const Template &def) {
  auto body = std::span(def.body);
  if (!def.variable || def.is_concept || def.forward || def.owner ||
      def.params.empty() || body.size() < 5 || !body.back().is(";"))
    return {};
  for (size_t pi = 0; pi < def.params.size(); ++pi) {
    const auto &param = def.params[pi];
    bool pack_ok =
        param.pack && pi + 1 == def.params.size() && !param.has_default();
    bool ttp_ok =
        param.template_params && !param.pack &&
        !param.template_params->empty() && param.template_constraint.empty() &&
        std::ranges::all_of(*param.template_params,
                            [](const TemplateParam &tp) {
                              return !tp.pack && !tp.template_params &&
                                     (tp.type || DependentValue::supported(tp));
                            });
    if ((param.pack && !pack_ok) || (param.template_params && !ttp_ok) ||
        (!param.type && !DependentValue::supported(param)))
      return {};
  }
  bool saw_constexpr = false, saw_inline = false;
  size_t s = 0;
  while (s < body.size() && (body[s].is("constexpr") || body[s].is("inline"))) {
    bool &flag = body[s].is("constexpr") ? saw_constexpr : saw_inline;
    if (flag)
      return {};
    flag = true;
    ++s;
  }
  if (!saw_constexpr || s >= body.size() - 1)
    return {};
  auto spec_end = body.begin() + s;
  auto end = body.end() - 1;
  auto eq = std::find_if(spec_end, end, [](auto &w) { return w.is("="); });
  if (eq == end || eq - spec_end < 2 || eq + 1 == end)
    return {};
  auto bracket = std::find_if(spec_end, eq, [](auto &w) { return w.is("["); });
  if (bracket == spec_end)
    return {};
  for (auto it = spec_end; it != bracket; ++it) {
    if (it->is("(")) {
      if (it == spec_end || !(it - 1)->is("decltype"))
        return {};
      int pd = 1;
      ++it;
      while (it != bracket && pd > 0) {
        if (it->is("("))
          ++pd;
        else if (it->is(")"))
          --pd;
        if (pd > 0)
          ++it;
      }
      if (pd != 0)
        return {};
    }
  }
  auto &name_tok = *(bracket - 1);
  if (!name_tok.id() || !name_tok.is(unqualified(def.name)))
    return {};
  Tokens type_toks;
  type_toks.assign(spec_end, bracket - 1);
  type_toks.insert(type_toks.end(), bracket, eq);
  bool deduced_auto = (type_toks.size() == 1 && type_toks[0].is("auto")) ||
                      (type_toks.size() == 2 && type_toks[0].is("const") &&
                       type_toks[1].is("auto"));
  DependentType parsed_type;
  if (!deduced_auto) {
    auto pattern = DependentType::parse(ctx, def, type_toks);
    if (!pattern || std::ranges::any_of(pattern->layers, [](const auto &l) {
          return l.kind == K::Ref || l.kind == K::RRef;
        }))
      return {};
    parsed_type = std::move(*pattern);
  }
  auto init_toks = std::span(&*(eq + 1), size_t(end - (eq + 1)));
  auto val = DependentValue::parse(ctx, def, init_toks, {}, true);
  if (!val)
    return {};
  return std::make_shared<DependentVariable>(
      DependentVariable{name_tok.loc, std::move(parsed_type), std::move(val),
                        saw_inline, deduced_auto});
}

std::shared_ptr<const DependentFunction>
DependentFunction::parse(Context &ctx, const Template &def) {
  auto body = std::span(def.body);
  if (def.record || def.alias || def.variable || def.guide || def.constructor ||
      def.forward || def.partial || def.owner || def.friend_class ||
      def.params.empty() || body.size() < 7)
    return {};
  for (size_t pi = 0; pi < def.params.size(); ++pi) {
    const auto &param = def.params[pi];
    bool pack_ok =
        param.pack && pi + 1 == def.params.size() && !param.has_default();
    bool ttp_ok =
        param.template_params && !param.pack &&
        !param.template_params->empty() && param.template_constraint.empty() &&
        std::ranges::all_of(*param.template_params,
                            [](const TemplateParam &tp) {
                              return !tp.pack && !tp.template_params &&
                                     (tp.type || DependentValue::supported(tp));
                            });
    if ((param.pack && !pack_ok) || (param.template_params && !ttp_ok) ||
        (!param.type && !DependentValue::supported(param)))
      return {};
  }
  size_t s = 0;
  bool saw_constexpr = false, saw_consteval = false, saw_inline = false;
  while (s < body.size() && (body[s].is("constexpr") ||
                             body[s].is("consteval") || body[s].is("inline"))) {
    bool &flag = body[s].is("constexpr")   ? saw_constexpr
                 : body[s].is("consteval") ? saw_consteval
                                           : saw_inline;
    if (flag)
      return {};
    flag = true;
    ++s;
  }
  if ((saw_constexpr && saw_consteval) || s >= body.size())
    return {};
  size_t scan = s;
  while (scan < body.size() && !body[scan].is(";") && !body[scan].is("=") &&
         !body[scan].is("{") && !body[scan].is("(")) {
    if (body[scan].is("decltype") && scan + 1 < body.size() &&
        body[scan + 1].is("(")) {
      int pd = 1;
      scan += 2;
      while (scan < body.size() && pd > 0) {
        if (body[scan].is("("))
          ++pd;
        else if (body[scan].is(")"))
          --pd;
        ++scan;
      }
      continue;
    }
    ++scan;
  }
  if (scan >= body.size() || !body[scan].is("(") || scan < s + 2)
    return {};
  auto &fname_tok = body[scan - 1];
  if (!fname_tok.id() || !fname_tok.is(unqualified(def.name)) ||
      keyword(fname_tok.text))
    return {};
  int pdepth = 0;
  size_t close_p = scan;
  while (close_p < body.size()) {
    if (body[close_p].is("("))
      ++pdepth;
    else if (body[close_p].is(")")) {
      if (--pdepth == 0)
        break;
    }
    ++close_p;
  }
  if (close_p >= body.size() || pdepth != 0)
    return {};
  size_t tail = close_p + 1;
  bool is_noexcept = false;
  ValuePattern noexcept_expr;
  if (tail < body.size() && body[tail].is("noexcept")) {
    ++tail;
    if (tail < body.size() && body[tail].is("(")) {
      if (!parse_paren_value(ctx, def, body, tail, noexcept_expr))
        return {};
    } else {
      is_noexcept = true;
    }
  }
  bool has_trailing_ret = false;
  size_t tr_start = 0, tr_end = 0;
  if (tail < body.size() && body[tail].is("->")) {
    if ((scan - 1) - s != 1 || !body[s].is("auto"))
      return {};
    if (!parse_trailing_ret(body, tail, tr_start, tr_end))
      return {};
    has_trailing_ret = true;
  }
  if (!def.trailing.empty()) {
    if (tail >= body.size() || !body[tail].is("requires"))
      return {};
    ++tail;
    int pd = 0, bd = 0, brd = 0;
    while (tail < body.size() &&
           (pd || bd || brd || (!body[tail].is("{") && !body[tail].is("=")))) {
      if (body[tail].is("("))
        ++pd;
      else if (body[tail].is(")") && pd > 0)
        --pd;
      else if (body[tail].is("["))
        ++bd;
      else if (body[tail].is("]") && bd > 0)
        --bd;
      else if (body[tail].is("{"))
        ++brd;
      else if (body[tail].is("}") && brd > 0)
        --brd;
      ++tail;
    }
    if (pd || bd || brd)
      return {};
  }
  bool is_deleted = false;
  string deletion_message;
  size_t ret_start = 0, ret_end = 0;
  if (tail + 2 < body.size() && body[tail].is("=") &&
      body[tail + 1].is("delete")) {
    size_t k = tail + 2;
    if (k < body.size() && body[k].is("(")) {
      if (ctx.opt.dialect.year < 26)
        return {};
      ++k;
      if (k >= body.size() || body[k].kind != Kind::String)
        return {};
      while (k < body.size() && body[k].kind == Kind::String) {
        try {
          auto text = decode(body[k], ctx.opt.dialect);
          if (!text.suffix.empty() || !text.prefix.empty() ||
              text.numeric_escape)
            return {};
          deletion_message += text.bytes;
        } catch (const Error &) {
          return {};
        }
        ++k;
      }
      if (k >= body.size() || !body[k].is(")"))
        return {};
      ++k;
    }
    if (k + 1 != body.size() || !body[k].is(";"))
      return {};
    is_deleted = true;
  } else {
    if (!(saw_constexpr || saw_consteval || saw_inline))
      return {};
    if (tail + 1 >= body.size() || !body[tail].is("{"))
      return {};
    int bdepth = 0;
    size_t close_b = tail;
    while (close_b < body.size()) {
      if (body[close_b].is("{"))
        ++bdepth;
      else if (body[close_b].is("}")) {
        if (--bdepth == 0)
          break;
      }
      ++close_b;
    }
    if (close_b >= body.size() || bdepth != 0 || close_b < tail + 1)
      return {};
    size_t after = close_b + 1;
    if (after < body.size() && body[after].is(";"))
      ++after;
    if (after != body.size())
      return {};
    ret_start = tail + 1;
    ret_end = close_b;
  }
  auto ret_type_toks = has_trailing_ret
                           ? body.subspan(tr_start, tr_end - tr_start)
                           : body.subspan(s, (scan - 1) - s);
  DeducedReturn deduced_result = DeducedReturn::None;
  DependentType parsed_res;
  if (!has_trailing_ret && ret_type_toks.size() == 1 &&
      ret_type_toks[0].is("auto")) {
    deduced_result = DeducedReturn::Auto;
  } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
             ret_type_toks[0].is("decltype") && ret_type_toks[1].is("(") &&
             ret_type_toks[2].is("auto") && ret_type_toks[3].is(")")) {
    deduced_result = DeducedReturn::DecltypeAuto;
  } else {
    auto res_type = DependentType::parse(ctx, def, ret_type_toks);
    if (!res_type)
      return {};
    parsed_res = std::move(*res_type);
  }
  auto fn = std::make_shared<DependentFunction>();
  fn->loc = fname_tok.loc;
  fn->result = std::move(parsed_res);
  fn->deduced_result = deduced_result;
  fn->is_constexpr = saw_constexpr;
  fn->is_consteval = saw_consteval;
  fn->is_inline = saw_inline;
  fn->is_noexcept = is_noexcept;
  fn->is_deleted = is_deleted;
  fn->deletion_message = std::move(deletion_message);
  fn->noexcept_expr = std::move(noexcept_expr);
  auto plist = body.subspan(scan + 1, close_p - (scan + 1));
  vector<string> param_names;
  FileSet pseen;
  bool saw_default = false;
  std::optional<size_t> method_pack;
  while (!plist.empty()) {
    int angle = 0, paren = 0, bracket = 0, brace = 0;
    size_t comma = 0;
    size_t eq = size_t(-1);
    while (comma < plist.size()) {
      auto &tok = plist[comma];
      if (!angle && !paren && !bracket && !brace) {
        if (tok.is(","))
          break;
        if (tok.is("=") && eq == size_t(-1))
          eq = comma;
      }
      if (tok.is("("))
        ++paren;
      else if (tok.is(")") && paren > 0)
        --paren;
      else if (tok.is("["))
        ++bracket;
      else if (tok.is("]") && bracket > 0)
        --bracket;
      else if (tok.is("{"))
        ++brace;
      else if (tok.is("}") && brace > 0)
        --brace;
      else if (!paren && !bracket && !brace && tok.is("<"))
        ++angle;
      else if (!paren && !bracket && !brace && tok.is(">") && angle > 0)
        --angle;
      else if (!paren && !bracket && !brace && tok.is(">>") && angle > 0)
        angle = angle >= 2 ? angle - 2 : 0;
      ++comma;
    }
    auto part = plist.first(comma);
    if (part.empty())
      return {};
    size_t dots_count = 0;
    size_t dots_pos = size_t(-1);
    for (size_t i = 0; i < part.size(); ++i) {
      if (part[i].is("...") && (i + 1 >= part.size() || !part[i + 1].is("["))) {
        ++dots_count;
        dots_pos = i;
      }
    }
    bool is_pack = false;
    Tokens pack_decl_buf;
    std::span<const Token> decl_part = part;
    if (dots_count > 0) {
      if (dots_count > 1 || comma != plist.size() || eq != size_t(-1))
        return {};
      if (dots_pos + 1 != part.size() &&
          !(dots_pos + 2 == part.size() && part.back().id() &&
            !keyword(part.back().text)))
        return {};
      pack_decl_buf.assign(part.begin(), part.end());
      pack_decl_buf.erase(pack_decl_buf.begin() + dots_pos);
      decl_part = pack_decl_buf;
      is_pack = true;
    }
    ValuePattern dval;
    if (eq != size_t(-1)) {
      if (eq == 0 || eq + 1 >= part.size())
        return {};
      saw_default = true;
      dval = DependentValue::parse(ctx, def, part.subspan(eq + 1), {}, true);
      if (!dval)
        return {};
      decl_part = part.first(eq);
    } else if (saw_default) {
      return {};
    }
    string pname;
    Loc ploc;
    Tokens ptype_buf;
    auto ptype_span =
        split_param_declarator(def, decl_part, pname, ploc, ptype_buf);
    if (!pname.empty() && !pseen.insert(pname).second)
      return {};
    auto ptype = DependentType::parse(ctx, def, ptype_span, 0, {}, is_pack);
    if (!ptype)
      return {};
    if (is_pack && (!ptype->parameter || !def.params[*ptype->parameter].pack ||
                    ptype->pack_index))
      return {};
    if (is_pack)
      method_pack = fn->params.size();
    DependentClass::MethodParam mp{pname, ploc, std::move(*ptype),
                                   std::move(dval)};
    mp.is_pack = is_pack;
    fn->params.push_back(std::move(mp));
    param_names.push_back(std::move(pname));
    if (comma == plist.size())
      break;
    plist = plist.subspan(comma + 1);
  }
  if (!def.trailing.empty()) {
    fn->trailing_constraint =
        DependentValue::parse(ctx, def, def.trailing, {}, false, param_names,
                              false, false, {}, false, method_pack);
    if (!fn->trailing_constraint)
      return {};
  }
  if (!is_deleted) {
    auto ret_tokens = body.subspan(ret_start, ret_end - ret_start);
    bool is_deduced = fn->deduced_result != DeducedReturn::None;
    bool is_void = !is_deduced && fn->result.fixed &&
                   fn->result.fixed->k == K::Void && fn->result.layers.empty();
    fn->return_expr = DependentValue::parse_return_body(
        ctx, def, ret_tokens, {}, param_names, {}, false, is_void, {}, false,
        {}, is_deduced, method_pack);
    if (!fn->return_expr)
      return {};
  }
  return fn;
}

namespace {
void emit_canonical_id(Tokens &out, const string &s, const Loc &l,
                       bool is_param = false) {
  Token tok{Kind::Id, s, l};
  tok.template_parameter = is_param;
  out.push_back(std::move(tok));
}

void emit_canonical_qualified(Tokens &out, const string &full, const Loc &l) {
  if (full.contains(' ')) {
    size_t pos = 0;
    while (pos < full.size()) {
      while (pos < full.size() && full[pos] == ' ')
        ++pos;
      if (pos >= full.size())
        break;
      size_t start = pos;
      while (pos < full.size() && full[pos] != ' ')
        ++pos;
      emit_canonical_id(out, full.substr(start, pos - start), l);
    }
    return;
  }
  if (full.contains("::"))
    out.push_back({Kind::Punct, "::", l});
  size_t pos = 0;
  while (pos < full.size()) {
    auto next = full.find("::", pos);
    if (next == string::npos) {
      emit_canonical_id(out, full.substr(pos), l);
      break;
    }
    if (next > pos)
      emit_canonical_id(out, full.substr(pos, next - pos), l);
    out.push_back({Kind::Punct, "::", l});
    pos = next + 2;
  }
}

void emit_canonical_value(Tokens &out, const Template &def,
                          const DependentValue &v) {
  if (v.parameter) {
    emit_canonical_id(out, def.params[*v.parameter].name, v.loc, true);
  } else if (v.op == "fold" && v.fold_pack && v.left) {
    out.push_back({Kind::Punct, "(", v.loc});
    if (v.right && !v.fold_right) {
      emit_canonical_value(out, def, *v.right);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.left);
    } else if (v.right && v.fold_right) {
      emit_canonical_value(out, def, *v.left);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.right);
    } else if (!v.fold_right) {
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.left);
    } else {
      emit_canonical_value(out, def, *v.left);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.pack_index_param && v.left) {
    if (v.pack_index_is_method)
      emit_canonical_id(out, "__cf_mp_" + to_string(*v.pack_index_param),
                        v.loc);
    else
      emit_canonical_id(out, def.params[*v.pack_index_param].name, v.loc, true);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "[", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "]", v.loc});
  } else if (v.pack_size_method_param) {
    emit_canonical_id(out, "sizeof", v.loc);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_id(out, "__cf_mp_" + to_string(*v.pack_size_method_param),
                      v.loc);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.pack_size_param) {
    emit_canonical_id(out, "sizeof", v.loc);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_id(out, def.params[*v.pack_size_param].name, v.loc, true);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "requires") {
    auto emit_req_type = [&](const DependentValue::ReqType &rt, const Loc &l) {
      if (rt.is_const)
        emit_canonical_id(out, "const", l);
      if (!rt.member_path.empty())
        emit_canonical_id(out, "typename", l);
      if (rt.type_param)
        emit_canonical_id(out, def.params[*rt.type_param].name, l, true);
      else
        emit_canonical_qualified(
            out, string(DependentValue::scalar_name(*rt.scalar_type)), l);
      for (const auto &m : rt.member_path) {
        out.push_back({Kind::Punct, "::", l});
        emit_canonical_id(out, m, l);
      }
      if (rt.ref_or_ptr == K::Ptr)
        out.push_back({Kind::Punct, "*", l});
      else if (rt.ref_or_ptr == K::Ref)
        out.push_back({Kind::Punct, "&", l});
      else if (rt.ref_or_ptr == K::RRef)
        out.push_back({Kind::Punct, "&&", l});
    };
    emit_canonical_id(out, "requires", v.loc);
    if (!v.req_params.empty()) {
      out.push_back({Kind::Punct, "(", v.loc});
      for (size_t i = 0; i < v.req_params.size(); ++i) {
        if (i)
          out.push_back({Kind::Punct, ",", v.loc});
        emit_req_type(v.req_params[i].type, v.req_params[i].loc);
        emit_canonical_id(out, v.req_params[i].name, v.req_params[i].loc);
      }
      out.push_back({Kind::Punct, ")", v.loc});
    }
    out.push_back({Kind::Punct, "{", v.loc});
    for (const auto &req : v.requirements) {
      if (req.kind == DependentValue::Requirement::Kind::Type) {
        emit_canonical_id(out, "typename", req.loc);
        emit_req_type(req.type, req.loc);
      } else if (req.kind == DependentValue::Requirement::Kind::Nested) {
        emit_canonical_id(out, "requires", req.loc);
        emit_canonical_value(out, def, *req.expr);
      } else if (req.kind == DependentValue::Requirement::Kind::Compound) {
        out.push_back({Kind::Punct, "{", req.loc});
        emit_canonical_value(out, def, *req.expr);
        out.push_back({Kind::Punct, "}", req.loc});
        if (req.is_noexcept)
          emit_canonical_id(out, "noexcept", req.loc);
        if (!req.return_concept.empty()) {
          out.push_back({Kind::Punct, "->", req.loc});
          emit_canonical_qualified(out, req.return_concept, req.loc);
          if (!req.return_concept_args.empty()) {
            out.push_back({Kind::Punct, "<", req.loc});
            for (size_t i = 0; i < req.return_concept_args.size(); ++i) {
              if (i)
                out.push_back({Kind::Punct, ",", req.loc});
              auto &a = req.return_concept_args[i];
              if (a.type_param)
                emit_canonical_id(out, def.params[*a.type_param].name, req.loc,
                                  true);
              else if (a.scalar_type)
                emit_canonical_qualified(
                    out, string(DependentValue::scalar_name(*a.scalar_type)),
                    req.loc);
              else if (a.decltype_expr) {
                emit_canonical_id(out, "decltype", req.loc);
                out.push_back({Kind::Punct, "(", req.loc});
                emit_canonical_value(out, def, *a.decltype_expr);
                out.push_back({Kind::Punct, ")", req.loc});
              } else
                emit_canonical_value(out, def, *a.value);
            }
            out.push_back({Kind::Punct, ">", req.loc});
          }
        }
      } else {
        emit_canonical_value(out, def, *req.expr);
      }
      out.push_back({Kind::Punct, ";", req.loc});
    }
    out.push_back({Kind::Punct, "}", v.loc});
  } else if (v.op == "concept" && !v.concept_name.empty()) {
    emit_canonical_qualified(out, v.concept_name, v.loc);
    out.push_back({Kind::Punct, "<", v.loc});
    for (size_t i = 0; i < v.concept_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      auto &a = v.concept_args[i];
      if (a.type_param)
        emit_canonical_id(out, def.params[*a.type_param].name, v.loc, true);
      else if (a.scalar_type)
        emit_canonical_qualified(
            out, string(DependentValue::scalar_name(*a.scalar_type)), v.loc);
      else if (a.decltype_expr) {
        emit_canonical_id(out, "decltype", v.loc);
        out.push_back({Kind::Punct, "(", v.loc});
        emit_canonical_value(out, def, *a.decltype_expr);
        out.push_back({Kind::Punct, ")", v.loc});
      } else
        emit_canonical_value(out, def, *a.value);
    }
    out.push_back({Kind::Punct, ">", v.loc});
  } else if (v.op == "::" && v.type_query_param && !v.field_name.empty()) {
    emit_canonical_id(out, def.params[*v.type_query_param].name, v.loc, true);
    out.push_back({Kind::Punct, "::", v.loc});
    emit_canonical_id(out, v.field_name, v.loc);
  } else if (v.type_query_param) {
    emit_canonical_id(out, v.op, v.loc);
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_id(out, def.params[*v.type_query_param].name, v.loc, true);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "decay_copy" && v.left) {
    emit_canonical_id(out, "auto", v.loc);
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "cast" && v.left) {
    emit_canonical_id(out, "static_cast", v.loc);
    out.push_back({Kind::Punct, "<", v.loc});
    if (v.cast_param)
      emit_canonical_id(out, def.params[*v.cast_param].name, v.loc, true);
    else if (v.cast_kind == K::Enum && v.enum_type)
      emit_canonical_qualified(out, v.enum_type->name, v.loc);
    else if (v.cast_kind)
      emit_canonical_qualified(
          out, string(DependentValue::scalar_name(*v.cast_kind)), v.loc);
    out.push_back({Kind::Punct, ">", v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if ((v.op == "." || v.op == "->") && v.left && v.is_member_call &&
             !v.callee_name.empty()) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op, v.loc});
    emit_canonical_id(out, v.callee_name, v.loc);
    out.push_back({Kind::Punct, "(", v.loc});
    for (size_t i = 0; i < v.call_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      emit_canonical_value(out, def, *v.call_args[i]);
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (!v.callee_name.empty() && !v.is_member_call) {
    emit_canonical_id(out, v.callee_name, v.loc);
    if (!v.callee_template_args.empty()) {
      out.push_back({Kind::Punct, "<", v.loc});
      for (size_t i = 0; i < v.callee_template_args.size(); ++i) {
        if (i)
          out.push_back({Kind::Punct, ",", v.loc});
        auto &a = v.callee_template_args[i];
        if (a.type_param)
          emit_canonical_id(out, def.params[*a.type_param].name, v.loc, true);
        else if (a.scalar_type)
          emit_canonical_qualified(
              out, string(DependentValue::scalar_name(*a.scalar_type)), v.loc);
        else
          emit_canonical_value(out, def, *a.value);
      }
      out.push_back({Kind::Punct, ">", v.loc});
    }
    out.push_back({Kind::Punct, "(", v.loc});
    for (size_t i = 0; i < v.call_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      emit_canonical_value(out, def, *v.call_args[i]);
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if ((v.op == "." || v.op == "->") && v.left && !v.field_name.empty()) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op, v.loc});
    emit_canonical_id(out, v.field_name, v.loc);
  } else if (v.op == "[]" && v.left && v.right) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "[", v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, "]", v.loc});
  } else if (v.op == "?:" && v.left && v.right && v.third) {
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "?", v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, ":", v.loc});
    emit_canonical_value(out, def, *v.third);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.left && !v.right) {
    out.push_back({Kind::Punct, v.op, v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.left && v.right) {
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op, v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.literal_kind == K::Bool) {
    emit_canonical_id(out, v.literal ? "true" : "false", v.loc);
  } else if (v.literal_kind == K::Null) {
    emit_canonical_id(out, "nullptr", v.loc);
  } else {
    string lit = DependentValue::signed_kind(v.literal_kind)
                     ? to_string(int64_t(v.literal))
                     : to_string(v.literal);
    out.push_back({Kind::Number, lit, v.loc});
  }
}

void emit_canonical_type_named(Tokens &out, const Template &def,
                               const DependentType &dt, string_view name,
                               const Loc &name_loc) {
  if (dt.cv.constant)
    emit_canonical_id(out, "const", dt.loc);
  if (dt.cv.vol)
    emit_canonical_id(out, "volatile", dt.loc);
  if (!dt.member_path.empty())
    emit_canonical_id(out, "typename", dt.loc);
  if (dt.self_type) {
    emit_canonical_id(out, string(unqualified(def.name)), dt.loc);
  } else if (dt.ttp_param) {
    emit_canonical_id(out, def.params[*dt.ttp_param].name, dt.loc, true);
    out.push_back({Kind::Punct, "<", dt.loc});
    for (size_t i = 0; i < dt.ttp_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", dt.loc});
      if (auto *t = std::get_if<DependentType>(&dt.ttp_args[i]))
        emit_canonical_type_named(out, def, *t, {}, t->loc);
      else
        emit_canonical_value(out, def, *std::get<ValuePattern>(dt.ttp_args[i]));
    }
    out.push_back({Kind::Punct, ">", dt.loc});
  } else if (dt.decltype_expr) {
    emit_canonical_id(out, "decltype", dt.loc);
    out.push_back({Kind::Punct, "(", dt.loc});
    emit_canonical_value(out, def, *dt.decltype_expr);
    out.push_back({Kind::Punct, ")", dt.loc});
  } else if (dt.parameter && dt.pack_index) {
    emit_canonical_id(out, def.params[*dt.parameter].name, dt.loc, true);
    out.push_back({Kind::Punct, "...", dt.loc});
    out.push_back({Kind::Punct, "[", dt.loc});
    emit_canonical_value(out, def, *dt.pack_index);
    out.push_back({Kind::Punct, "]", dt.loc});
  } else if (dt.parameter) {
    emit_canonical_id(out, def.params[*dt.parameter].name, dt.loc, true);
  } else if (dt.fixed) {
    emit_canonical_qualified(out, dt.fixed->name, dt.loc);
  } else if (dt.nested) {
    emit_canonical_qualified(out, dt.nested->pattern->name, dt.loc);
    out.push_back({Kind::Punct, "<", dt.loc});
    for (size_t i = 0; i < dt.nested->arguments.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", dt.loc});
      if (auto *t = std::get_if<DependentType>(&dt.nested->arguments[i]))
        emit_canonical_type_named(out, def, *t, {}, t->loc);
      else
        emit_canonical_value(out, def,
                             *std::get<ValuePattern>(dt.nested->arguments[i]));
    }
    out.push_back({Kind::Punct, ">", dt.loc});
  }
  for (const auto &mem : dt.member_path) {
    out.push_back({Kind::Punct, "::", dt.loc});
    emit_canonical_id(out, mem, dt.loc);
  }
  Tokens decl;
  if (!name.empty())
    emit_canonical_id(decl, string(name), name_loc);
  bool need_paren = false;
  for (size_t i = dt.layers.size(); i > 0; --i) {
    const auto &l = dt.layers[i - 1];
    if (l.kind == K::Array) {
      if (need_paren) {
        Tokens wrapped;
        wrapped.push_back({Kind::Punct, "(", l.loc});
        wrapped.insert(wrapped.end(), decl.begin(), decl.end());
        wrapped.push_back({Kind::Punct, ")", l.loc});
        decl = std::move(wrapped);
        need_paren = false;
      }
      decl.push_back({Kind::Punct, "[", l.loc});
      if (l.bound)
        emit_canonical_value(decl, def, *l.bound);
      decl.push_back({Kind::Punct, "]", l.loc});
    } else {
      Tokens prefix;
      if (l.kind == K::Ptr) {
        prefix.push_back({Kind::Punct, "*", l.loc});
        if (l.cv.constant)
          emit_canonical_id(prefix, "const", l.loc);
        if (l.cv.vol)
          emit_canonical_id(prefix, "volatile", l.loc);
      } else if (l.kind == K::Ref)
        prefix.push_back({Kind::Punct, "&", l.loc});
      else if (l.kind == K::RRef)
        prefix.push_back({Kind::Punct, "&&", l.loc});
      prefix.insert(prefix.end(), decl.begin(), decl.end());
      decl = std::move(prefix);
      need_paren = true;
    }
  }
  out.insert(out.end(), decl.begin(), decl.end());
}

void emit_canonical_type(Tokens &out, const Template &def,
                         const DependentType &dt) {
  emit_canonical_type_named(out, def, dt, {}, dt.loc);
}
} // namespace

Tokens DependentValue::canonical_tokens(const Template &def) const {
  Tokens out;
  emit_canonical_value(out, def, *this);
  return out;
}

Tokens DependentType::canonical_tokens(const Template &def) const {
  Tokens out;
  emit_canonical_type(out, def, *this);
  return out;
}

Tokens DependentFunction::canonical_signature(const Template &def) const {
  Tokens out;
  if (is_static)
    emit_canonical_id(out, "static", loc);
  if (is_constexpr)
    emit_canonical_id(out, "constexpr", loc);
  if (is_consteval)
    emit_canonical_id(out, "consteval", loc);
  if (is_inline)
    emit_canonical_id(out, "inline", loc);
  if (deduced_result == DeducedReturn::Auto) {
    emit_canonical_id(out, "auto", loc);
  } else if (deduced_result == DeducedReturn::DecltypeAuto) {
    emit_canonical_id(out, "decltype", loc);
    out.push_back({Kind::Punct, "(", loc});
    emit_canonical_id(out, "auto", loc);
    out.push_back({Kind::Punct, ")", loc});
  } else {
    emit_canonical_type(out, def, result);
  }
  emit_canonical_id(out, string(unqualified(def.name)), loc);
  out.push_back({Kind::Punct, "(", loc});
  for (size_t i = 0; i < params.size(); ++i) {
    if (i)
      out.push_back({Kind::Punct, ",", loc});
    if (params[i].is_pack) {
      emit_canonical_type_named(out, def, params[i].type, {}, params[i].loc);
      out.push_back({Kind::Punct, "...", params[i].loc});
      if (!params[i].name.empty())
        emit_canonical_id(out, params[i].name, params[i].loc);
    } else {
      emit_canonical_type_named(out, def, params[i].type, params[i].name,
                                params[i].loc);
    }
    if (params[i].default_value) {
      out.push_back({Kind::Punct, "=", params[i].default_value->loc});
      emit_canonical_value(out, def, *params[i].default_value);
    }
  }
  out.push_back({Kind::Punct, ")", loc});
  if (is_const)
    emit_canonical_id(out, "const", loc);
  if (ref_qualifier == K::Ref)
    out.push_back({Kind::Punct, "&", loc});
  else if (ref_qualifier == K::RRef)
    out.push_back({Kind::Punct, "&&", loc});
  if (noexcept_expr) {
    emit_canonical_id(out, "noexcept", loc);
    out.push_back({Kind::Punct, "(", loc});
    emit_canonical_value(out, def, *noexcept_expr);
    out.push_back({Kind::Punct, ")", loc});
  } else if (is_noexcept)
    emit_canonical_id(out, "noexcept", loc);
  out.push_back({Kind::Punct, ";", loc});
  return out;
}
} // namespace cf::front
