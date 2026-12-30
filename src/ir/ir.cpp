#include "ir/ir.hpp"
#include "base/image_target.hpp"
#include <algorithm>
#include <array>

namespace cf::ir {
namespace {
constexpr string_view types[] = {"void", "bool", "i8",  "u8",  "i16",
                                 "u16",  "i32",  "u32", "i64", "u64",
                                 "ptr",  "f32",  "f64"};
constexpr string_view ops[] = {"nop",
                               "label",
                               "arg",
                               "const",
                               "alloc",
                               "addr",
                               "thread_addr",
                               "load",
                               "store",
                               "copy",
                               "fill",
                               "cast",
                               "neg",
                               "sqrt",
                               "clz",
                               "ctz",
                               "popcount",
                               "not",
                               "add",
                               "sub",
                               "mul",
                               "div",
                               "mod",
                               "and",
                               "or",
                               "xor",
                               "shl",
                               "shr",
                               "eq",
                               "ne",
                               "lt",
                               "le",
                               "gt",
                               "ge",
                               "call",
                               "indirect",
                               "bitcast",
                               "atomic_load",
                               "atomic_store",
                               "atomic_exchange",
                               "atomic_compare",
                               "atomic_fence",
                               "fenv_get",
                               "fenv_set",
                               "save_context",
                               "breakpoint",
                               "va_start",
                               "va_arg",
                               "va_copy",
                               "va_end",
                               "end",
                               "load_bits",
                               "store_bits",
                               "freeze",
                               "bounds",
                               "packed",
                               "union_field",
                               "union_activate",
                               "distance",
                               "guard",
                               "jump",
                               "branch",
                               "ret",
                               "restore_context",
                               "adjust_this",
                               "trap",
                               "frame_address",
                               "x86_cpuid",
                               "x86_timestamp",
                               "x86_hint"};
static_assert(std::size(types) == F64 + 1 && std::size(ops) == X86Hint + 1);
bool flag(const Json &node, string_view key) {
  auto &v = node.get(key);
  return !v.null() && v.boolean();
}
void put(Json &j, string key, bool b) {
  if (b)
    j[std::move(key)] = true;
}
void encode_convention(Json &node, const VectorCall &cc) {
  if (!cc)
    return;
  if (!cc.extended()) {
    node["simd_result"] = cc.aggregates().front().vector_bytes;
    return;
  }
  node["vectorcall"] = true;
  if (cc.aggregates().empty())
    return;
  Json::Array shapes;
  for (auto &h : cc.aggregates()) {
    Json row{{"param", h.parameter},
             {"element", name(h.element)},
             {"count", h.count}};
    put(row, "result", h.result);
    if (h.vector_bytes)
      row["vector_bytes"] = h.vector_bytes;
    put(row, "positional", h.positional);
    shapes.push_back(std::move(row));
  }
  node["hvas"] = std::move(shapes);
}
VectorCall decode_convention(const Json &node) {
  auto &rows = node.get("hvas");
  if (!node.get("simd_result").null()) {
    if (flag(node, "vectorcall") || !rows.null())
      fail({}, "ordinary SIMD result conflicts with vectorcall", "E.ir");
    return VectorCall({{0, Void, 1, true, node.at("simd_result").integer()}},
                      false);
  }
  if (!flag(node, "vectorcall")) {
    if (!rows.null())
      fail({}, "aggregate register layout requires vectorcall", "E.ir");
    return {};
  }
  vector<HVA> layout;
  if (!rows.null()) {
    if (rows.array().size() > 4096)
      fail({}, "oversized vectorcall aggregate layout", "E.ir");
    for (auto &row : rows.array()) {
      int bytes =
          row.get("vector_bytes").null() ? 0 : row.at("vector_bytes").integer();
      layout.push_back({row.at("param").integer(),
                        parse_type(row.at("element").str()),
                        row.at("count").integer(), flag(row, "result"), bytes,
                        flag(row, "positional")});
    }
  }
  return VectorCall(std::move(layout));
}
Json encode_members(const vector<UnionState> &members) {
  Json::Array output;
  for (auto &member : members) {
    Json state{{"offset", member.offset},
               {"type", member.type},
               {"extent", member.extent},
               {"index", member.index}};
    put(state, "subobject", member.subobject);
    output.push_back(std::move(state));
  }
  return output;
}
vector<UnionState> decode_members(const Json &states) {
  vector<UnionState> members;
  for (auto &state : states.array())
    members.push_back({state.at("offset").integer(), state.at("type").str(),
                       state.at("extent").integer(),
                       state.at("index").integer(), flag(state, "subobject")});
  return members;
}
} // namespace
string_view name(Type t) { return types[t]; }
string_view name(Op op) { return ops[op]; }
Type parse_type(string_view s) {
  for (int i = 0; i <= F64; ++i)
    if (types[i] == s)
      return Type(i);
  fail({}, "unknown IR type '" + string(s) + "'", "E.ir");
}
Op parse_op(string_view s) {
  for (int i = 0; i <= X86Hint; ++i)
    if (ops[i] == s)
      return Op(i);
  fail({}, "unknown IR operation '" + string(s) + "'", "E.ir");
}
uint64_t normalize(uint64_t v, Type t) {
  switch (t) {
  case Void:
    return 0;
  case Bool:
    return v != 0;
  case I8:
    return int8_t(v);
  case U8:
    return uint8_t(v);
  case I16:
    return int16_t(v);
  case U16:
    return uint16_t(v);
  case I32:
    return int32_t(v);
  case U32:
  case F32:
    return uint32_t(v);
  default:
    return v;
  }
}
int Function::max_id() const {
  int n = 0;
  for (auto &inst : code)
    n = std::max(n, inst.dst);
  return n;
}
vector<Type> Function::types() const {
  vector<Type> result(max_id() + 1, Void);
  for (auto &inst : code)
    if (inst.dst)
      result[inst.dst] = inst.type;
  return result;
}
std::unordered_map<int, int> Function::labels() const {
  std::unordered_map<int, int> out;
  for (int i = 0; i < int(code.size()); ++i)
    if (code[i].op == Label)
      out.emplace(code[i].label(), i);
  return out;
}
int Builder::emit(Op op, Type t, vector<int> args, int64_t n, int e, string s) {
  int dst = t == Void ? 0 : ++id;
  fn.code.push_back({op, t, dst, std::move(args), n, e, std::move(s), loc});
  return dst;
}
Json Module::json() const {
  Json::Array fns, objects;
  for (auto &d : data) {
    Json obj{
        {"name", d.name}, {"bytes", hex_bytes(d.bytes)}, {"align", d.align}};
    put(obj, "local", d.local);
    put(obj, "weak", d.weak);
    put(obj, "readonly", d.readonly);
    put(obj, "thread_local", d.thread_storage);
    if (!d.mutable_bits.empty())
      obj["mutable_bits"] = hex_bytes(d.mutable_bits);
    if (!d.inactive.empty())
      obj["inactive"] = hex_bytes(d.inactive);
    if (!d.active.empty())
      obj["active"] = encode_members(d.active);
    if (!d.fixups.empty()) {
      Json::Array refs;
      for (auto &r : d.fixups) {
        Json ref{
            {"offset", r.offset}, {"symbol", r.symbol}, {"addend", r.addend}};
        if (r.hi >= 0) {
          ref["lo"] = r.lo;
          ref["hi"] = r.hi;
        }
        if (!r.path.empty())
          ref["path"] = encode_members(r.path);
        if (r.packing)
          ref["packing"] = r.packing;
        if (r.base_stride)
          ref["base_stride"] = r.base_stride;
        if (r.rva)
          ref["rva"] = true;
        if (r.import_thunk)
          ref["import_thunk"] = true;
        refs.push_back(std::move(ref));
      }
      obj["fixups"] = std::move(refs);
    }
    objects.push_back(std::move(obj));
  }
  for (auto &f : functions) {
    Json::Array params, code;
    for (auto t : f.params)
      params.emplace_back(name(t));
    for (auto &in : f.code) {
      Json n{{"op", name(in.op)}};
      if (in.dst)
        n["id"] = in.dst;
      if (in.type != Void)
        n["type"] = name(in.type);
      if (!in.args.empty()) {
        Json::Array a;
        for (int r : in.args)
          a.emplace_back(r);
        n["args"] = std::move(a);
      }
      if (in.imm || in.op == Const || in.op == Arg)
        n["imm"] = in.imm;
      if (in.extra)
        n["extra"] = in.extra;
      if (!in.symbol.empty())
        n["symbol"] = in.symbol;
      if (!in.variadic_types.empty()) {
        Json::Array types;
        for (auto &type : in.variadic_types)
          types.emplace_back(type);
        n["variadic_types"] = std::move(types);
      }
      if (in.loc)
        n["loc"] = in.loc.json();
      put(n, "volatile", in.vol);
      encode_convention(n, in.vector_call);
      put(n, "byte_transfer", in.byte_transfer);
      code.push_back(std::move(n));
    }
    Json fn{{"name", f.name},
            {"return", name(f.result)},
            {"params", std::move(params)},
            {"code", std::move(code)}};
    put(fn, "local", f.local);
    put(fn, "weak", f.weak);
    put(fn, "library_fallback", f.library_fallback);
    put(fn, "inline_candidate", f.inline_candidate);
    put(fn, "variadic", f.variadic);
    encode_convention(fn, f.vector_call);
    put(fn, "constexpr", f.constant);
    put(fn, "library", f.library);
    if (!f.indeterminate_params.empty()) {
      Json::Array indices;
      for (int i : f.indeterminate_params)
        indices.emplace_back(i);
      fn["indeterminate_params"] = std::move(indices);
    }
    if (f.startup)
      fn["startup"] = f.startup;
    fns.push_back(std::move(fn));
  }
  auto result = dialect.describe({{"format", "cfcpp.ir/1"},
                                  {"target", target.name()},
                                  {"data", std::move(objects)},
                                  {"functions", std::move(fns)}});
  auto linkage = [&](const char *key, const auto &names) {
    if (!names.empty()) {
      Json::Array values;
      for (auto &s : names)
        values.emplace_back(s);
      result[key] = std::move(values);
    }
  };
  linkage("dll_imports", dll_imports);
  linkage("dll_exports", dll_exports);
  if (!occupants.empty()) {
    Json::Array types;
    for (const auto &[key, ids] : occupants) {
      Json::Array names;
      for (const auto &id : ids)
        names.emplace_back(id);
      Json entry{{"type", key}, {"at_start", std::move(names)}};
      if (auto m = members.find(key); m != members.end()) {
        Json::Array fields;
        for (auto &f : m->second.fields)
          fields.emplace_back(Json{{"offset", f.offset},
                                   {"size", f.size},
                                   {"stride", f.stride},
                                   {"type", f.type},
                                   {"storage", f.storage}});
        entry["size"] = m->second.size;
        entry["members"] = std::move(fields);
      }
      types.push_back(std::move(entry));
    }
    result["occupants"] = std::move(types);
  }
  if (!unions.empty()) {
    Json::Array layouts;
    for (auto &[type, layout] : unions) {
      Json::Array fields;
      for (auto &f : layout.fields) {
        Json::Array common;
        for (int size : f.common)
          common.emplace_back(size);
        fields.emplace_back(Json{{"name", f.name},
                                 {"size", f.size},
                                 {"implicit", f.implicit},
                                 {"common", std::move(common)}});
        if (!f.type.empty())
          fields.back()["type"] = f.type;
        if (!f.element_type.empty())
          fields.back()["element_type"] = f.element_type;
        if (f.element_size)
          fields.back()["element_size"] = f.element_size;
        if (!f.scalar_element.empty())
          fields.back()["scalar_element"] = f.scalar_element;
        if (!f.common_tail.empty()) {
          Json::Array tail;
          for (int bits : f.common_tail)
            tail.emplace_back(bits);
          fields.back()["common_tail"] = std::move(tail);
        }
      }
      layouts.emplace_back(Json{{"type", type},
                                {"size", layout.size},
                                {"fields", std::move(fields)}});
    }
    result["unions"] = std::move(layouts);
  }
  return result;
}
Module Module::parse(const Json &j) {
  if (j.at("format").str() != "cfcpp.ir/1")
    fail({}, "expected cfcpp.ir/1", "E.ir");
  Module m;
  m.target = require_input(Target::parse(image_target_name(j)));
  m.dialect = require_input(Dialect::from_ir(j));
  auto linkage = [&](const char *key, auto &names) {
    if (!j.get(key).null())
      for (auto &s : j.at(key).array())
        if (!names.insert(s.str()).second)
          fail({}, "duplicate DLL symbol", "E.ir.verify");
  };
  linkage("dll_imports", m.dll_imports);
  linkage("dll_exports", m.dll_exports);
  if (!j.get("occupants").null())
    for (auto &v : j.at("occupants").array()) {
      auto [pos, inserted] = m.occupants.try_emplace(v.at("type").str());
      if (!inserted)
        fail({}, "duplicate object type", "E.ir.verify");
      for (auto &id : v.at("at_start").array())
        pos->second.push_back(id.str());
      if (!v.get("members").null()) {
        MemberLayout layout{v.at("size").integer()};
        for (auto &f : v.at("members").array())
          layout.fields.push_back({f.at("offset").integer(),
                                   f.at("size").integer(),
                                   f.at("stride").integer(), f.at("type").str(),
                                   f.at("storage").boolean()});
        m.members.emplace(pos->first, std::move(layout));
      }
    }
  if (!j.get("unions").null())
    for (auto &v : j.at("unions").array()) {
      auto [pos, inserted] = m.unions.try_emplace(v.at("type").str());
      if (!inserted)
        fail({}, "duplicate union layout", "E.ir.verify");
      auto &layout = pos->second;
      layout.size = v.at("size").integer();
      for (auto &f : v.at("fields").array()) {
        UnionLayout::Field field{f.at("name").str(), f.at("size").integer(),
                                 f.at("implicit").boolean()};
        for (auto &size : f.at("common").array())
          field.common.push_back(size.integer());
        if (!f.get("type").null())
          field.type = f.at("type").str();
        if (!f.get("element_type").null())
          field.element_type = f.at("element_type").str();
        if (!f.get("element_size").null())
          field.element_size = f.at("element_size").integer();
        if (!f.get("scalar_element").null())
          field.scalar_element = f.at("scalar_element").str();
        if (!f.get("common_tail").null())
          for (auto &bits : f.at("common_tail").array())
            field.common_tail.push_back(bits.integer());
        layout.fields.push_back(std::move(field));
      }
    }
  if (!j.get("data").null())
    for (auto &v : j.at("data").array()) {
      auto &d = m.data.emplace_back();
      d.name = v.at("name").str();
      d.bytes = unhex(v.at("bytes").str());
      if (!v.get("align").null())
        d.align = v.at("align").integer();
      d.local = flag(v, "local");
      d.weak = flag(v, "weak");
      d.readonly = flag(v, "readonly");
      d.thread_storage = flag(v, "thread_local");
      if (!v.get("mutable_bits").null())
        d.mutable_bits = unhex(v.at("mutable_bits").str());
      if (!v.get("inactive").null())
        d.inactive = unhex(v.at("inactive").str());
      if (!v.get("active").null())
        d.active = decode_members(v.at("active"));
      if (!v.get("fixups").null())
        for (auto &r : v.at("fixups").array()) {
          d.fixups.push_back(
              {r.at("offset").integer(), r.at("symbol").str(),
               r.get("addend").null() ? 0 : r.at("addend").number(),
               r.get("lo").null() ? 0 : r.at("lo").number(),
               r.get("hi").null() ? -1 : r.at("hi").number()});
          if (!r.get("path").null())
            d.fixups.back().path = decode_members(r.at("path"));
          if (!r.get("packing").null())
            d.fixups.back().packing = r.at("packing").integer();
          if (!r.get("base_stride").null())
            d.fixups.back().base_stride = r.at("base_stride").integer();
          d.fixups.back().rva = flag(r, "rva");
          d.fixups.back().import_thunk = flag(r, "import_thunk");
        }
    }
  for (auto &v : j.at("functions").array()) {
    auto &f = m.functions.emplace_back();
    f.name = v.at("name").str();
    f.result = parse_type(v.at("return").str());
    f.local = flag(v, "local");
    f.weak = flag(v, "weak");
    f.library_fallback = flag(v, "library_fallback");
    f.inline_candidate = flag(v, "inline_candidate");
    f.variadic = flag(v, "variadic");
    f.vector_call = decode_convention(v);
    f.constant = flag(v, "constexpr");
    f.library = flag(v, "library");
    if (!v.get("startup").null())
      f.startup = v.at("startup").integer();
    for (auto &p : v.at("params").array())
      f.params.push_back(parse_type(p.str()));
    if (!v.get("indeterminate_params").null())
      for (auto &i : v.at("indeterminate_params").array())
        f.indeterminate_params.push_back(i.integer());
    for (auto &entry : v.at("code").array()) {
      auto &n = f.code.emplace_back();
      n.op = parse_op(entry.at("op").str());
      if (!entry.get("type").null())
        n.type = parse_type(entry.at("type").str());
      if (!entry.get("id").null())
        n.dst = entry.at("id").integer();
      if (!entry.get("args").null())
        for (auto &a : entry.at("args").array())
          n.args.push_back(a.integer());
      if (!entry.get("imm").null())
        n.imm = entry.at("imm").number();
      if (!entry.get("extra").null())
        n.extra = entry.at("extra").integer();
      if (!entry.get("symbol").null())
        n.symbol = entry.at("symbol").str();
      if (!entry.get("variadic_types").null())
        for (auto &type : entry.at("variadic_types").array())
          n.variadic_types.push_back(type.str());
      n.vol = flag(entry, "volatile");
      n.vector_call = decode_convention(entry);
      n.byte_transfer = flag(entry, "byte_transfer");
      if (auto &l = entry.get("loc"); !l.null())
        n.loc = {l.at("file").str(), l.at("line").integer(),
                 l.at("column").integer()};
    }
  }
  m.verify();
  return m;
}
} // namespace cf::ir
