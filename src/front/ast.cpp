#include "front/ast.hpp"
#include "front/msvc.hpp"
#include <algorithm>
#include <array>
#include <cctype>

namespace cf::front {
string_view node_name(N n) {
  static constexpr string_view table[] = {"literal",
                                          "name",
                                          "string",
                                          "function",
                                          "this",
                                          "unary",
                                          "binary",
                                          "assign",
                                          "update",
                                          "conditional",
                                          "cast",
                                          "address",
                                          "constant_address",
                                          "deref",
                                          "member_address",
                                          "member_access",
                                          "field",
                                          "call",
                                          "indirect",
                                          "init",
                                          "construct",
                                          "new",
                                          "delete",
                                          "is_constant_evaluated",
                                          "unresolved",
                                          "empty",
                                          "block",
                                          "declaration",
                                          "return",
                                          "coroutine",
                                          "await",
                                          "co_return",
                                          "if",
                                          "for",
                                          "while",
                                          "do",
                                          "switch",
                                          "case",
                                          "break",
                                          "continue",
                                          "goto",
                                          "label",
                                          "set_dynamic_type",
                                          "delegate",
                                          "typeid",
                                          "try",
                                          "handler",
                                          "throw",
                                          "exception_operation",
                                          "atomic",
                                          "floating_environment",
                                          "nonlocal_jump",
                                          "breakpoint",
                                          "varargs",
                                          "bit_cast",
                                          "string_data",
                                          "string_operation",
                                          "launder",
                                          "start_lifetime",
                                          "contract",
                                          "trap",
                                          "frame_address",
                                          "x86_cpuid",
                                          "x86_timestamp",
                                          "x86_hint",
                                          "x86_asm",
                                          "member_relation"};
  static_assert(std::size(table) == int(N::MemberRelation) + 1);
  return table[int(n)];
}
static size_t last_scope(string_view name) {
  size_t p = string_view::npos;
  int depth = 0;
  for (size_t i = 0; i + 1 < name.size(); ++i) {
    // A conversion-type-id may itself be qualified. Its qualifiers
    // belong to the operator name, not to the enclosing scope.
    if (!depth && (i == 0 || (p != string_view::npos && i == p + 2)) &&
        name.substr(i).starts_with("operator "))
      break;
    if (name[i] == '<')
      ++depth;
    else if (name[i] == '>' && depth)
      --depth;
    else if (depth == 0 && name[i] == ':' && name[i + 1] == ':')
      p = i++;
  }
  return p;
}
string unqualified(string_view name) {
  auto p = last_scope(name);
  return string(p == string_view::npos ? name : name.substr(p + 2));
}
string scope_of(string_view name) {
  auto p = last_scope(name);
  return p == string_view::npos ? "" : string(name.substr(0, p));
}
string Function::deleted_diagnostic(string_view display) const {
  auto message = "use of deleted function '" + string(display) + "'";
  if (!deletion_message.empty())
    message += ": " + deletion_message;
  return message;
}

// [over.match.funcs] A member without a ref-qualifier additionally
// accepts rvalues. An explicit & on a const volatile member does not.
bool Function::accepts_implicit_object(Expr object) const {
  if (!implicit_object() || ctor)
    return true;
  if ((object->type->is_const && !is_const) ||
      (object->type->is_volatile && !is_volatile))
    return false;
  if (ref_qualifier == K::RRef)
    return !object->lvalue;
  return ref_qualifier != K::Ref || object->lvalue ||
         (is_const && !is_volatile);
}

Ty Function::type(TypeSystem &ts) const {
  Types types;
  for (auto v : params)
    types.push_back(v->type->plain);
  return ts.signature(ts.function(result, types, variadic, vector_call), false,
                      false, K::Void, no_throw);
}
void Context::dll_linkage(const string &symbol, DllStorage kind,
                          const Loc &where, bool defined, bool internal,
                          bool thread_storage) {
  if (kind == DllStorage::None && dll_imports.empty() && dll_exports.empty())
    return;
  bool importing = kind == DllStorage::Import || dll_imports.contains(symbol);
  bool exporting = kind == DllStorage::Export || dll_exports.contains(symbol);
  if (!importing && !exporting)
    return;
  if (!opt.target.windows_x64() || symbol.empty() || internal || thread_storage)
    fail(where,
         "DLL linkage requires an external Windows x64 function or "
         "non-thread-local object",
         "E.windows.dll");
  if (importing && exporting)
    fail(where, "conflicting DLL linkage", "E.windows.dll");
  if (importing && defined)
    fail(where, "definition of a dllimport entity", "E.windows.dll");
  (importing ? dll_imports : dll_exports).insert(symbol);
}
void Context::check_c_name(Variable &v) {
  if (v.storage != Storage::Global || v.owner || v.block_static)
    return;
  if (!v.c_link) {
    if (c_objects.contains(v.name) || c_functions.contains(v.name))
      fail(v.loc, "global variable conflicts with C name '" + v.name + "'",
           "E.linkage.conflict");
    return;
  }
  auto id = unqualified(v.name);
  auto global = globals.find(id);
  if (c_functions.contains(id) ||
      (global != globals.end() && !global->second->c_link))
    fail(v.loc, "conflicting declaration of C name '" + id + "'",
         "E.linkage.conflict");
  auto &prior = c_objects[id];
  if (prior && prior != &v) {
    auto t = prior->type;
    bool compatible = t == v.type || (t->array() && v.type->array() &&
                                      (!t->count || !v.type->count) &&
                                      t->elem == v.type->elem);
    if (!compatible || v.thread_storage != prior->thread_storage)
      fail(v.loc, "conflicting declarations of C variable '" + id + "'",
           "E.linkage.conflict");
    if (!v.external && !prior->external)
      fail(v.loc, "multiple definitions of C variable '" + id + "'",
           "E.linkage.definition");
  }
  if (!prior || !v.external || (prior->external && prior->type->incomplete()))
    prior = &v;
}
void Context::check_c_name(Function &f, bool defining, const Loc &where) {
  if (!f.c_link)
    return;
  auto id = unqualified(f.name);
  if (c_objects.contains(id) || globals.contains(id))
    fail(where, "conflicting declaration of C name '" + id + "'",
         "E.linkage.conflict");
  auto &prior = c_functions[id];
  if (prior && prior != &f) {
    if (f.type(types) != prior->type(types))
      fail(where, "conflicting declarations of C function '" + id + "'",
           "E.linkage.conflict");
    if (defining && prior->defined)
      fail(where, "multiple definitions of C function '" + id + "'",
           "E.linkage.definition");
  }
  if (!prior || defining)
    prior = &f;
}
Variable *Record::field(string_view s) const {
  for (auto *v : fields) {
    if (v->name == s)
      return v;
    if (v->injects_members())
      if (auto injected = v->type->record->field(s))
        return injected;
  }
  return nullptr;
}
Variable *Record::anonymous_holder(string_view s) const {
  for (auto *v : fields)
    if (v->injects_members() && v->type->record->field(s))
      return v;
  return nullptr;
}
Expr Context::make(N k, Loc loc, Ty t, Args children, string text) {
  return &nodes.emplace_back(k, std::move(loc), t, std::move(children),
                             std::move(text));
}
Expr Context::literal(Loc loc, Ty type, uint64_t n) {
  auto e = make(N::Literal, std::move(loc), type);
  e->bits = ir::normalize(n, type->ir_type());
  return e;
}
Expr Context::use(Variable *v, Loc loc) {
  auto t = v->type;
  auto e = make(N::Name, std::move(loc), t->ref() ? t->elem : t, {}, v->name);
  e->var = v;
  e->lvalue = v->storage != Storage::Enumerator;
  return e;
}
Variable *Context::variable(string name, Ty type, Loc loc, Storage storage) {
  return &variables.emplace_back(std::move(name), type, std::move(loc),
                                 storage);
}
// The owner and parameter types can give otherwise identical function
// specializations different meanings in separate translation units.
void Function::set_linkage(bool internal) {
  internal |= owner && owner->type->unit_local;
  bool closure = owner && owner->lambda;
  for (auto v : params) {
    auto type = v->type->ref() ? v->type->elem : v->type;
    internal |= type->unit_local;
    closure |= type->object() && type->record->lambda;
  }
  local = internal || closure;
  local_closure_symbol = closure && !internal;
}

// The caller resolves redeclarations before introducing a new entity.
// Source declarations and imported signatures share the same order,
// ownership and overload registration.
Function *Context::introduce_function(Function &&declaration) {
  if (declaration.owner && !declaration.owner->complete)
    declaration.declared_at = ++declaration.owner->declaration_count;
  if (!declaration.owner && !declaration.instantiated)
    declaration.first_declaration = ++declarations.epoch;
  auto f = &functions.emplace_back(std::move(declaration));
  overloads[f->name].push_back(f);
  if (f->owner)
    f->owner->methods.push_back(f);
  return f;
}
Expr Context::string_node(const Token &t, const Quoted &q) {
  K k = q.prefix == "u8"  ? K::Char8
        : q.prefix == "u" ? K::Char16
        : q.prefix == "U" ? K::Char32
        : q.prefix == "L" ? K::WChar
                          : K::Char;
  auto elem = types.qualify(types[k], true);
  if (elem->size() < 4 && q.largest_escape >= (1u << (8 * elem->size())))
    fail(t.loc, "numeric escape exceeds string code unit width",
         "E.lex.escape");
  string bytes;
  if (elem->size() == 1)
    bytes = q.bytes;
  else {
    auto append = [&](uint32_t cp) {
      for (int i = 0; i < elem->size(); ++i)
        bytes += char(cp >> (i * 8));
    };
    for (auto cp : q.units) {
      if (elem->size() == 2 && cp >= 0x10000) {
        cp -= 0x10000;
        append(0xd800 + (cp >> 10));
        append(0xdc00 + (cp & 1023));
      } else
        append(cp);
    }
  }
  bytes.append(elem->size(), '\0');
  return string_node(t.loc, elem, bytes);
}
Expr Context::string_node(const Loc &loc, Ty elem, const string &bytes) {
  auto type = types.array(elem, int(bytes.size() / elem->size()), loc);
  auto &name = literals[elem->name + "\n" + bytes];
  if (name.empty()) {
    name = ".Lcf.str." + to_string(strings.size());
    strings.push_back({name, bytes, elem->align(), true, true});
  }
  auto n = make(N::String, loc, type, {}, name);
  n->lvalue = true;
  return n;
}
namespace {
string component(string_view s) {
  static const Map<string> op = {
      {"operator+", "pl"},        {"operator-", "mi"},
      {"operator*", "ml"},        {"operator/", "dv"},
      {"operator==", "eq"},       {"operator!=", "ne"},
      {"operator[]", "ix"},       {"operator()", "cl"},
      {"operator<", "lt"},        {"operator>", "gt"},
      {"operator<<", "ls"},       {"operator>>", "rs"},
      {"operator=", "aS"},        {"operator++", "pp"},
      {"operator--", "mm"},       {"operator+=", "pL"},
      {"operator-=", "mI"},       {"operator<=>", "ss"},
      {"operator new", "nw"},     {"operator delete", "dl"},
      {"operator new[]", "na"},   {"operator delete[]", "da"},
      {"operator co_await", "aw"}};
  if (op.contains(string(s)))
    return op.at(string(s));
  string safe;
  for (unsigned char c : s) {
    if (std::isalnum(c) || c == '_')
      safe += c;
    else
      safe +=
          "$" + hex_bytes(string_view(reinterpret_cast<const char *>(&c), 1));
  }
  return to_string(safe.size()) + safe;
}
string path(string_view name, bool c = false, bool ctor = false,
            bool dtor = false, K ref_qualifier = K::Void,
            bool explicit_object = false, bool v = false) {
  if (!name.contains("::"))
    return component(name);
  string out = "N";
  if (explicit_object)
    out += "H";
  if (v)
    out += "V";
  if (c)
    out += "K";
  if (ref_qualifier == K::Ref)
    out += "R";
  if (ref_qualifier == K::RRef)
    out += "O";
  while (name.contains("::")) {
    auto pos = name.find("::");
    out += component(name.substr(0, pos));
    name.remove_prefix(pos + 2);
  }
  return out + (ctor ? "C1" : dtor ? "D1" : component(name)) + "E";
}
} // namespace
// A named module keeps its own lookup paths. Linkage specifications
// attach declarations to the global module without changing those paths.
bool Context::global_attachment(Ty t) const {
  if (!modules || !t)
    return false;
  t = t->plain;
  if (t->object()) {
    auto &r = *t->record;
    if (r.enclosing)
      return global_attachment(r.enclosing->type);
    if (r.primary_template)
      return global_attachment(*r.primary_template);
  } else if (t->k == K::Enum) {
    auto it = type_access.find(t->name);
    if (it != type_access.end() && it->second.first)
      return global_attachment(it->second.first->type);
  }
  return modules->global_names.contains(t->name);
}
bool Context::global_attachment(const Template &def) const {
  if (!modules)
    return false;
  if (def.owner)
    return global_attachment(def.owner->type);
  return def.first_declaration &&
         modules->global_overloads.contains(def.first_declaration);
}
bool Context::global_attachment(const Function &f) const {
  if (!modules)
    return false;
  if (f.owner)
    return global_attachment(f.owner->type);
  if (f.pattern)
    return global_attachment(*f.pattern);
  return f.first_declaration &&
         modules->global_overloads.contains(f.first_declaration);
}
bool Context::global_attachment(const Variable &v) const {
  if (v.owner)
    return global_attachment(v.owner->type);
  return modules && modules->global_names.contains(v.name);
}
string type_code(Ty t, const Context *ctx) {
  if (t->is_const || t->is_volatile || t->is_unaligned)
    return string(t->is_unaligned ? "U11__unaligned" : "") +
           (t->is_volatile ? "V" : "") + (t->is_const ? "K" : "") +
           type_code(t->plain, ctx);
  static constexpr string_view builtin[] = {
      "v", "b", "c", "a", "h", "Du", "Ds", "Di", "w",     "s",     "t",  "i",
      "j", "l", "m", "x", "y", "f",  "d",  "e",  "DF32_", "DF64_", "Dn", "Da"};
  static_assert(std::size(builtin) == int(K::Auto) + 1);
  if (t->k <= K::Auto)
    return string(builtin[int(t->k)]);
  if (t->k == K::Info)
    return "u9__cf_info";
  if (t->ptr())
    return "P" + type_code(t->elem, ctx);
  if (t->member())
    return "M" + type_code(t->record->type, ctx) + type_code(t->elem, ctx);
  if (t->ref())
    return (t->k == K::Ref ? "R" : "O") + type_code(t->elem, ctx);
  if (t->array())
    return "A" + to_string(t->count) + "_" + type_code(t->elem, ctx);
  if (t->k == K::Fn) {
    string s = string(t->function_volatile ? "V" : "") +
               (t->function_const ? "K" : "") + (t->no_throw ? "Do" : "") +
               "F" + type_code(t->elem, ctx);
    for (auto a : t->params)
      s += type_code(a, ctx);
    return s + (!t->params.empty() ? "" : "v") + (t->variadic ? "z" : "") +
           (t->function_ref == K::Ref    ? "R"
            : t->function_ref == K::RRef ? "O"
                                         : "") +
           "E";
  }
  return path(ctx && ctx->global_attachment(t)
                  ? ModuleVisibility::relative(t->name)
                  : string_view(t->name));
}
// CFIR accepts symbols up to 65535 bytes. The private template encoding
// can exceed that limit even for ordinary integer sequences. Shorten the
// final encoding only, so overload resolution and ODR checking retain
// the complete identities and separately compiled users agree.
static string template_symbol(string name, bool object = false) {
  if (name.size() > 65535 && (object || name.contains('$')))
    return "_Z$cf$" + msvc_name_digest(name);
  return name;
}
string Context::mangle(const Function &f, string_view specialization,
                       const Template *pattern, const Scope *binding,
                       bool in_linkage) const {
  // On the first declaration the overload does not have an order yet.
  bool global = modules && ((in_linkage && !f.owner && !pattern) ||
                            (pattern && global_attachment(*pattern)) ||
                            global_attachment(f));
  if (opt.target.abi == Target::MSVC && !f.c_link && f.name != "main")
    if (auto symbol = msvc_symbol(*this, f, pattern, binding, global))
      return *symbol;
  auto symbol = f.overload_name(this, global);
  // On Windows, C linkage and Itanium C++ decoration use the size
  // of the original argument list, rounded separately to x64 slots.
  if (f.vector_call) {
    int64_t bytes = f.implicit_object() ? 8 : 0;
    for (auto v : f.params)
      bytes += v->type->ref() ? 8 : align_up(std::max(v->type->size(), 1), 8);
    symbol += "@@" + to_string(bytes);
  }
  if (!specialization.empty())
    symbol +=
        "$I" + hex_bytes(global ? ModuleVisibility::relative(specialization)
                                : specialization);
  if (f.c_link)
    return symbol;
  return template_symbol(std::move(symbol));
}
string Function::overload_name(const Context *ctx, bool global) const {
  if (c_link || name == "main") {
    auto id = unqualified(name);
    // An operator-function-id has no spelling as a C identifier.
    // Keep the operator code, omitting the overloaded parameter list.
    if (id.starts_with("operator "))
      return "_Z" + path(id, false, false, false, K::Void, false, false);
    return id;
  }
  auto id = global ? ModuleVisibility::relative(name) : string_view(name);
  string s = "_Z" + path(id, is_const, ctor, dtor, ref_qualifier,
                         explicit_object(), is_volatile);
  if (params.empty() && !variadic)
    s += "v";
  for (auto v : params)
    s += type_code(v->type->plain, ctx);
  if (variadic)
    s += "z";
  return s;
}
int Variable::value_bits() const {
  auto base = type->k == K::Enum ? type->elem : type;
  return std::min(bit_width, base->k == K::Bool ? 1 : base->size() * 8);
}
Variable *Node::bit_field() const {
  if (!lvalue && !xvalue)
    return nullptr;
  switch (kind) {
  case N::Name:
    if (var && var->is_bit_field())
      return var;
    if (var && var->binding)
      return var->binding->bit_field();
    return nullptr;
  case N::Field:
    return var && var->is_bit_field() ? var : nullptr;
  case N::Update:
  case N::Assign:
  case N::Cast:
    return arg()->bit_field();
  case N::Binary:
    return text == "," ? arg(1)->bit_field() : nullptr;
  case N::Conditional:
    if (auto first = arg(1)->bit_field())
      return first;
    return arg(2)->bit_field();
  default:
    return nullptr;
  }
}
// Namespace objects in a named module carry the module domain in name.
// Recompute this symbol for imported declarations as well.
bool Variable::unit_local() const {
  // [basic.link] A static data member has the linkage of its class.
  // Its in-class declaration can still carry the static specifier.
  return owner ? owner->type->unit_local : is_static;
}
string Variable::object_symbol(const Context &ctx) const {
  if (c_link)
    return unqualified(name);
  if (ctx.opt.target.abi == Target::MSVC)
    if (auto decorated = msvc_symbol(ctx, *this))
      return *decorated;
  auto path = ctx.global_attachment(*this) ? ModuleVisibility::relative(name)
                                           : string_view(name);
  if (path.contains("::") || path.contains("<"))
    return template_symbol(
        "_ZN" + to_string(path.size()) + hex_bytes(path) + "E", true);
  return string(path);
}
Json Variable::json() const {
  Json obj{{"name", name}, {"type", type->name}, {"location", loc.json()}};
  if (c_link)
    obj["c_link"] = true;
  if (!symbol.empty())
    obj["symbol"] = symbol;
  if (owner)
    obj["access"] = string(access_name(access));
  if (thread_storage)
    obj["thread_local"] = true;
  if (storage == Storage::Field)
    obj["offset"] = offset;
  if (no_unique_address)
    obj["no_unique_address"] = true;
  if (is_base)
    obj["base"] = true;
  if (is_virtual_base) {
    obj["virtual_base"] = true;
    obj["link_offset"] = link_offset;
    if (vbtable_index)
      obj["vbtable_index"] = vbtable_index;
  }
  if (is_bit_field()) {
    obj["bit_width"] = bit_width;
    obj["bit_shift"] = bit_shift;
  }
  if (constant)
    obj["constexpr"] = true;
  return obj;
}
Json Node::json() const {
  Json j{{"kind", node_name(kind)}, {"location", loc.json()}};
  if (type) {
    if (bit_field())
      j["bit_field"] = true;
    j["type"] = type->name;
    j["category"] = lvalue ? "lvalue" : xvalue ? "xvalue" : "prvalue";
  }
  if (assignment_syntax)
    j["assignment_syntax"] = true;
  if (kind == N::New || kind == N::Delete) {
    j["array"] = bool(bits);
    j["array_cookie"] = array_cookie;
  }
  if (kind == N::Literal || kind == N::Case || kind == N::ConstantAddress)
    j["bits"] = int64_t(bits);
  if (kind == N::Contract)
    j["assertion"] = bits == int(ContractKind::Pre)    ? "pre"
                     : bits == int(ContractKind::Post) ? "post"
                                                       : "assert";
  if (!text.empty())
    j["text"] = text;
  if (var)
    j["variable"] = var->json();
  if (fn)
    j["callee"] = fn->symbol;
  if (!children.empty()) {
    Json::Array a;
    for (auto child : children)
      a.push_back(child ? child->json() : Json());
    j["children"] = std::move(a);
  }
  return j;
}
Json Function::json() const {
  Json::Array parameters;
  for (auto p : params)
    parameters.push_back(p->json());
  Json j{{"name", name},
         {"symbol", symbol},
         {"location", loc.json()},
         {"return", result->name},
         {"params", std::move(parameters)},
         {"constexpr", constant},
         {"consteval", immediate},
         {"noexcept", no_throw},
         {"variadic", variadic}};
  if (owner)
    j["access"] = string(access_name(access));
  if (no_return)
    j["noreturn"] = true;
  if (c_link)
    j["c_link"] = true;
  if (explicit_specialization)
    j["explicit_specialization"] = true;
  if (instantiation != Instantiation::Implicit)
    j["explicit_instantiation"] = instantiation == Instantiation::Declaration
                                      ? "declaration"
                                      : "definition";
  if (is_const)
    j["const"] = true;
  if (is_volatile)
    j["volatile"] = true;
  if (explicit_object())
    j["explicit_object"] = true;
  if (ref_qualifier != K::Void)
    j["ref_qualifier"] = ref_qualifier == K::Ref ? "&" : "&&";
  if (coroutine) {
    Json info{{"promise", coroutine->promise->type->name},
              {"handle", coroutine->handle->type->name}};
    if (coroutine->deallocate)
      info["deallocate"] = coroutine->deallocate->symbol;
    j["coroutine"] = std::move(info);
  }
  if (body)
    j["body"] = body->json();
  if (contracts) {
    Json::Array list;
    for (auto &c : contracts->list)
      list.push_back(c.assertion->json());
    j["contracts"] = std::move(list);
  }
  return j;
}
Json SpecialMember::json() const {
  return {{"implicit", !method},
          {"deleted", deleted},
          {"trivial", trivial},
          {"noexcept", no_throw}};
}
Json Record::json() const {
  Json::Array members;
  for (auto f : fields)
    members.push_back(f->json());
  return {{"name", name},
          {"location", loc.json()},
          {"size", size},
          {"alignment", align},
          {"polymorphic", polymorphic()},
          {"aggregate", aggregate()},
          {"abstract", abstract},
          {"default_constructor", default_ctor.json()},
          {"const_default_constructible", const_default},
          {"destructor", destructor.json()},
          {"fields", members}};
}
Json Context::json() const {
  Json::Array funcs, objects, classes, patterns;
  for (auto &f : functions)
    if (f.loc.file != "<implicit>")
      funcs.push_back(f.json());
  for (auto &v : variables)
    if (v.storage == Storage::Global) {
      auto j = v.json();
      if (v.init)
        j["initializer"] = v.init->json();
      objects.push_back(std::move(j));
    }
  for (auto &r : records)
    classes.push_back(r.json());
  for (auto &t : templates)
    patterns.push_back({{"name", t.name},
                        {"location", t.loc.json()},
                        {"definition", render(t.body)}});
  return opt.dialect.describe({{"format", "cfcpp.front/1"},
                               {"target", opt.target.name()},
                               {"functions", std::move(funcs)},
                               {"objects", std::move(objects)},
                               {"records", std::move(classes)},
                               {"templates", std::move(patterns)}});
}
} // namespace cf::front
