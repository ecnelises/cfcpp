#include "front/allocation.hpp"
#include "front/modules.hpp"
#include "front/uuid.hpp"
#include <algorithm>
#include <charconv>

namespace cf::front {
namespace {
using Description = ModuleDeclarations::Type;

Json site(Loc loc) {
  loc.site = 0;
  return loc.json();
}

string_view kind_name(K kind) {
  if (kind == K::Array)
    return "array";
  if (kind == K::Member)
    return "member-pointer";
  return kind == K::Ptr   ? "pointer"
         : kind == K::Ref ? "lvalue-reference"
                          : "rvalue-reference";
}

Json describe(const Description &type);

Json describe_addresses(const vector<ModuleDeclarations::Address> &addrs) {
  Json::Array bindings;
  for (auto &p : addrs) {
    if (p.is_function) {
      bindings.emplace_back(Json{{"slot", p.slot}, {"function", p.target}});
      continue;
    }
    Json arow{{"slot", p.slot},
              {"offset", p.offset},
              {"first", p.first},
              {"last", p.last}};
    if (p.is_string) {
      arow["string"] = hex_bytes(p.string_bytes);
      arow["align"] = p.string_align;
    } else {
      arow["name"] = p.target;
    }
    if (!p.erased_type.empty())
      arow["erased_type"] = p.erased_type;
    bindings.push_back(std::move(arow));
  }
  return bindings;
}

Json describe_arguments(const vector<Description::Argument> &arguments) {
  Json::Array args;
  for (auto &arg : arguments) {
    if (arg.type)
      args.emplace_back(Json{{"kind", "type"}, {"type", describe(*arg.type)}});
    else if (arg.fn_arg) {
      args.emplace_back(
          Json{{"kind", "function"}, {"target", arg.target_object}});
    } else if (arg.ptr_arg) {
      if (arg.target_object.empty())
        args.emplace_back(Json{{"kind", "pointer"}, {"null", true}});
      else
        args.emplace_back(Json{{"kind", "pointer"},
                               {"target", arg.target_object},
                               {"offset", arg.target_offset}});
    } else if (arg.ref_arg) {
      args.emplace_back(Json{{"kind", "reference"},
                             {"target", arg.target_object},
                             {"offset", arg.target_offset}});
    } else if (arg.object_arg) {
      Json item{{"kind", "object"}, {"bytes", hex_bytes(arg.object_bytes)}};
      if (!arg.object_addresses.empty())
        item["addresses"] = describe_addresses(arg.object_addresses);
      if (!arg.object_active.empty()) {
        Json::Array active;
        for (auto &a : arg.object_active)
          active.emplace_back(
              Json{{"offset", a.offset}, {"type", a.type}, {"index", a.index}});
        item["active"] = std::move(active);
      }
      args.emplace_back(std::move(item));
    } else if (arg.enum_value_type) {
      args.emplace_back(Json{{"kind", "value"},
                             {"type", arg.value_type},
                             {"enum_value_type", true},
                             {"value", to_string(arg.bits)}});
    } else {
      auto parsed_kind = DependentValue::scalar_kind(arg.value_type);
      if (parsed_kind && *parsed_kind == K::Null) {
        args.emplace_back(
            Json{{"kind", "value"}, {"type", arg.value_type}, {"value", "0"}});
      } else if (parsed_kind && DependentValue::real_kind(*parsed_kind)) {
        int width =
            (*parsed_kind == K::Float || *parsed_kind == K::Float32) ? 4 : 8;
        string bytes(width, '\0');
        for (int i = 0; i < width; ++i)
          bytes[i] = char((arg.bits >> (i * 8)) & 0xffu);
        args.emplace_back(Json{{"kind", "value"},
                               {"type", arg.value_type},
                               {"bits", hex_bytes(bytes)}});
      } else {
        Json val;
        if (parsed_kind && *parsed_kind == K::Bool)
          val = arg.bits != 0;
        else if (parsed_kind && DependentValue::signed_kind(*parsed_kind))
          val = to_string(int64_t(arg.bits));
        else
          val = to_string(arg.bits);
        args.emplace_back(
            Json{{"kind", "value"}, {"type", arg.value_type}, {"value", val}});
      }
    }
    if (arg.deduced_type)
      args.back()["deduced_type"] = describe(*arg.deduced_type);
  }
  return args;
}

Json describe(const Description &type) {
  Json::Array layers;
  for (auto &layer : type.layers) {
    auto kind = kind_name(layer.kind);
    layers.emplace_back(Json{
        {"kind", kind}, {"const", layer.constant}, {"volatile", layer.vol}});
    if (layer.unaligned)
      layers.back()["unaligned"] = true;
    if (layer.kind == K::Array)
      layers.back()["count"] = layer.count;
    if (layer.kind == K::Member)
      layers.back()["owner"] = layer.member_owner;
  }
  Json result{{"base", type.base},
              {"record", type.record},
              {"const", type.constant},
              {"volatile", type.vol},
              {"layers", std::move(layers)}};
  if (type.unaligned)
    result["unaligned"] = true;
  if (type.is_enum)
    result["enum"] = true;
  if (type.is_function) {
    Json::Array params;
    params.reserve(type.fn_params.size());
    for (auto &p : type.fn_params)
      params.push_back(describe(p));
    result["function"] = true;
    result["result"] = describe(*type.fn_result);
    result["parameters"] = std::move(params);
    result["variadic"] = type.fn_variadic;
    result["noexcept"] = type.fn_noexcept;
    if (type.fn_vector_call)
      result["vectorcall"] = true;
    if (type.fn_const)
      result["fn_const"] = true;
    if (type.fn_volatile)
      result["fn_volatile"] = true;
    if (type.fn_ref != K::Void)
      result["fn_ref"] = type.fn_ref == K::RRef ? "rvalue" : "lvalue";
  }
  if (type.specialization) {
    result["specialization"] = true;
    result["complete"] = type.complete;
    result["arguments"] = describe_arguments(type.arguments);
  }
  return result;
}

void require(bool valid) {
  if (!valid)
    throw std::runtime_error("invalid module declaration");
}

bool read_vector_call(const Json &row, bool variadic) {
  if (row.get("vectorcall").null())
    return false;
  bool value = row.at("vectorcall").boolean();
  require(!value || !variadic);
  return value;
}

uint8_t read_packing(const Json &row, string_view key = "packing") {
  if (row.get(key).null())
    return 0;
  auto value = row.at(key).integer();
  require(valid_packing(value));
  return uint8_t(value);
}

vector<ModuleDeclarations::Address>
read_bindings(const Json &bindings_json, size_t value_size, bool allow_string) {
  vector<ModuleDeclarations::Address> out;
  auto &bindings = bindings_json.array();
  require(!bindings.empty() && bindings.size() <= value_size / 8);
  int next = 0;
  for (auto &item : bindings) {
    auto slot = item.at("slot").integer();
    require(slot >= next && size_t(slot) + 8 <= value_size &&
            item.get("symbol").null());
    next = slot + 8;
    if (!item.get("function").null()) {
      require(item.get("name").null() && item.get("string").null());
      auto &fname = item.at("function").str();
      require(!fname.empty() && item.get("offset").null() &&
              item.get("first").null() && item.get("last").null() &&
              item.get("erased_type").null());
      out.push_back({slot, fname, 0, 0, 0, false, {}, 1, true});
    } else if (!item.get("string").null()) {
      require(allow_string && item.get("name").null());
      auto &shex = item.at("string").str();
      require(!shex.empty() &&
              shex.size() <= 2 * ModuleDeclarations::Object::max_bytes &&
              shex.size() % 2 == 0 &&
              shex.find_first_not_of("0123456789abcdef") == string::npos);
      int salign = item.get("align").null() ? 1 : item.at("align").integer();
      require(salign == 1 || salign == 2 || salign == 4);
      out.push_back({slot,
                     {},
                     item.at("offset").integer(),
                     item.at("first").integer(),
                     item.at("last").integer(),
                     true,
                     unhex(shex),
                     salign});
    } else {
      auto &name = item.at("name").str();
      require(!name.empty());
      out.push_back({slot, name, item.at("offset").integer(),
                     item.at("first").integer(), item.at("last").integer()});
    }
    if (!item.get("erased_type").null()) {
      auto &tag = item.at("erased_type").str();
      require(!tag.empty() &&
              tag.size() <= ModuleDeclarations::Object::max_bytes);
      out.back().erased_type = tag;
    }
  }
  return out;
}

Loc site(const Json &row, string_view key = "location") {
  auto &value = row.at(key);
  Loc loc{value.at("file").str(), value.at("line").integer(),
          value.at("column").integer()};
  require(!loc.file.empty() && !loc.file.str().contains('\0') &&
          loc.line >= 0 && loc.column >= 0);
  return loc;
}

K layer_kind(const Json &layer) {
  auto &kind = layer.at("kind").str();
  require(kind == "pointer" || kind == "lvalue-reference" ||
          kind == "rvalue-reference");
  return kind == "pointer"            ? K::Ptr
         : kind == "lvalue-reference" ? K::Ref
                                      : K::RRef;
}

bool in_range(K kind, int64_t v) {
  switch (kind) {
  case K::SChar:
    return v >= -128 && v <= 127;
  case K::Short:
    return v >= -32768 && v <= 32767;
  case K::Int:
    return v >= -2147483648LL && v <= 2147483647LL;
  default:
    return true;
  }
}

bool in_range(K kind, uint64_t v) {
  switch (kind) {
  case K::UChar:
  case K::Char8:
    return v <= 255;
  case K::UShort:
  case K::Char16:
    return v <= 65535;
  case K::UInt:
  case K::Char32:
    return v <= 4294967295ULL;
  default:
    return true;
  }
}

uint64_t read_integral_value(K kind, const Json &value) {
  if (kind == K::Bool)
    return value.boolean() ? 1 : 0;
  if (value.data.index() == 3) {
    const auto &s = value.str();
    require(!s.empty());
    if (DependentValue::signed_kind(kind)) {
      int64_t v = 0;
      auto parsed = std::from_chars(s.data(), s.data() + s.size(), v);
      require(parsed.ec == std::errc{} && parsed.ptr == s.data() + s.size() &&
              in_range(kind, v));
      return uint64_t(v);
    }
    uint64_t v = 0;
    auto parsed = std::from_chars(s.data(), s.data() + s.size(), v);
    require(parsed.ec == std::errc{} && parsed.ptr == s.data() + s.size() &&
            in_range(kind, v));
    return v;
  }
  auto v = value.number();
  if (DependentValue::signed_kind(kind))
    require(in_range(kind, v));
  else
    require(v >= 0 && in_range(kind, uint64_t(v)));
  return uint64_t(v);
}

Description type(const Json &row, unsigned depth = 0);

vector<Description::Argument> read_arguments(const Json::Array &args,
                                             unsigned depth) {
  require(!args.empty());
  vector<Description::Argument> out;
  for (auto &arg : args) {
    auto &kind = arg.at("kind").str();
    if (kind == "type") {
      out.push_back(
          {std::make_shared<Description>(type(arg.at("type"), depth + 1))});
    } else if (kind == "function") {
      Description::Argument item;
      item.fn_arg = true;
      item.target_object = arg.at("target").str();
      require(!item.target_object.empty());
      out.push_back(std::move(item));
    } else if (kind == "pointer") {
      Description::Argument item;
      item.ptr_arg = true;
      if (!arg.get("null").null() && arg.at("null").boolean()) {
        require(arg.get("target").null() && arg.get("offset").null());
      } else {
        item.target_object = arg.at("target").str();
        item.target_offset = arg.at("offset").integer();
        require(!item.target_object.empty() && item.target_offset >= 0);
      }
      out.push_back(std::move(item));
    } else if (kind == "reference") {
      Description::Argument item;
      item.ref_arg = true;
      item.target_object = arg.at("target").str();
      item.target_offset = arg.at("offset").integer();
      require(!item.target_object.empty() && item.target_offset >= 0);
      out.push_back(std::move(item));
    } else if (kind == "object") {
      Description::Argument item;
      item.object_arg = true;
      auto &text = arg.at("bytes").str();
      require(!text.empty() &&
              text.size() <= 2 * ModuleDeclarations::Object::max_bytes &&
              text.size() % 2 == 0 &&
              text.find_first_not_of("0123456789abcdef") == string::npos);
      item.object_bytes = unhex(text);
      if (!arg.get("addresses").null())
        item.object_addresses =
            read_bindings(arg.at("addresses"), item.object_bytes.size(), false);
      if (!arg.get("active").null()) {
        auto &active = arg.at("active").array();
        require(!active.empty());
        for (auto &a : active) {
          auto off = a.at("offset").integer();
          auto &tname = a.at("type").str();
          auto idx = a.at("index").integer();
          require(off >= 0 && !tname.empty() && idx >= 0);
          item.object_active.push_back({off, tname, idx});
        }
      }
      out.push_back(std::move(item));
    } else {
      require(kind == "value");
      auto &vname = arg.at("type").str();
      bool is_enum_val = !arg.get("enum_value_type").null() &&
                         arg.at("enum_value_type").boolean();
      if (is_enum_val) {
        const auto &s = arg.at("value").str();
        require(!s.empty());
        uint64_t bits = 0;
        auto parsed = std::from_chars(s.data(), s.data() + s.size(), bits);
        require(parsed.ec == std::errc{} && parsed.ptr == s.data() + s.size());
        out.push_back({nullptr, vname, true, bits});
      } else {
        auto parsed_kind = DependentValue::scalar_kind(vname);
        require(parsed_kind.has_value());
        if (*parsed_kind == K::Null) {
          require(read_integral_value(K::ULLong, arg.at("value")) == 0);
          out.push_back({nullptr, vname, false, 0});
        } else if (DependentValue::real_kind(*parsed_kind)) {
          const auto &text = arg.at("bits").str();
          size_t width =
              (*parsed_kind == K::Float || *parsed_kind == K::Float32) ? 4 : 8;
          require(text.size() == 2 * width &&
                  text.find_first_not_of("0123456789abcdef") == string::npos);
          auto bytes = unhex(text);
          uint64_t bits = 0;
          for (size_t i = width; i; --i)
            bits = (bits << 8) | uint8_t(bytes[i - 1]);
          out.push_back({nullptr, vname, false, bits});
        } else {
          out.push_back({nullptr, vname, false,
                         read_integral_value(*parsed_kind, arg.at("value"))});
        }
      }
    }
    if (!arg.get("deduced_type").null()) {
      require(kind == "function" || kind == "pointer" || kind == "object");
      out.back().deduced_type = std::make_shared<Description>(
          type(arg.at("deduced_type"), depth + 1));
    }
  }
  return out;
}

Description type(const Json &row, unsigned depth) {
  require(depth < 96);
  Description result{row.at("base").str(), row.at("const").boolean(),
                     row.at("volatile").boolean()};
  result.record = row.at("record").boolean();
  if (!row.get("unaligned").null())
    result.unaligned = row.at("unaligned").boolean();
  if (!row.get("enum").null()) {
    result.is_enum = row.at("enum").boolean();
    require(!(result.record && result.is_enum));
  }
  if (!row.get("specialization").null()) {
    result.specialization = row.at("specialization").boolean();
    require(result.specialization && result.record);
    if (!row.get("complete").null())
      result.complete = row.at("complete").boolean();
    result.arguments = read_arguments(row.at("arguments").array(), depth);
  }
  if (!row.get("function").null() && row.at("function").boolean()) {
    require(!result.record && !result.is_enum && !result.specialization &&
            !result.constant && !result.vol && !result.unaligned);
    result.is_function = true;
    result.fn_result =
        std::make_shared<Description>(type(row.at("result"), depth + 1));
    auto &params = row.at("parameters").array();
    require(params.size() <= 256);
    result.fn_params.reserve(params.size());
    for (auto &p : params)
      result.fn_params.push_back(type(p, depth + 1));
    result.fn_variadic = row.at("variadic").boolean();
    result.fn_vector_call = read_vector_call(row, result.fn_variadic);
    result.fn_noexcept = row.at("noexcept").boolean();
    if (!row.get("fn_const").null())
      result.fn_const = row.at("fn_const").boolean();
    if (!row.get("fn_volatile").null())
      result.fn_volatile = row.at("fn_volatile").boolean();
    if (!row.get("fn_ref").null()) {
      auto &rk = row.at("fn_ref").str();
      require(rk == "lvalue" || rk == "rvalue");
      result.fn_ref = rk == "rvalue" ? K::RRef : K::Ref;
    }
  }
  auto &layers = row.at("layers").array();
  require(layers.size() <= ModuleDeclarations::max_layers);
  for (auto &layer : layers) {
    auto &lkind = layer.at("kind").str();
    bool unaligned =
        !layer.get("unaligned").null() && layer.at("unaligned").boolean();
    if (lkind == "member-pointer") {
      auto &owner = layer.at("owner").str();
      require(!owner.empty() && layer.get("count").null());
      result.layers.push_back({K::Member, layer.at("const").boolean(),
                               layer.at("volatile").boolean(), 0, owner,
                               unaligned});
      continue;
    }
    auto array = lkind == "array";
    auto count = array ? layer.at("count").integer() : 0;
    require(count >= 0 && (array || layer.get("count").null()));
    result.layers.push_back({array ? K::Array : layer_kind(layer),
                             layer.at("const").boolean(),
                             layer.at("volatile").boolean(),
                             count,
                             {},
                             unaligned});
  }
  if (result.is_function && !result.layers.empty())
    require(result.layers.front().kind != K::Array);
  return result;
}

using Pattern = ModuleDeclarations::Pattern;
using TemplateReference = ModuleDeclarations::TemplateReference;

Json describe(const TemplateReference &ref) {
  Json saved{{"location", site(ref.location)}};
  if (ref.parameter)
    saved["parameter"] = int64_t(*ref.parameter);
  else
    saved["name"] = ref.name;
  return saved;
}

Json describe(const Pattern &p) {
  if (p.template_argument) {
    auto row = describe(*p.template_argument);
    row["kind"] = p.template_argument->kind == TemplateKind::Concept
                      ? "concept-template"
                      : "template";
    return row;
  }
  Json::Array layers;
  for (auto &layer : p.layers) {
    layers.emplace_back(Json{{"kind", kind_name(layer.kind)},
                             {"location", site(layer.loc)},
                             {"const", layer.cv.constant},
                             {"volatile", layer.cv.vol}});
    if (layer.cv.unaligned)
      layers.back()["unaligned"] = true;
    if (layer.bound)
      layers.back()["bound"] = layer.bound->json();
  }
  Json row{{"location", site(p.location)},
           {"const", p.cv.constant},
           {"volatile", p.cv.vol},
           {"layers", std::move(layers)}};
  if (p.cv.unaligned)
    row["unaligned"] = true;
  if (p.deduced()) {
    row["kind"] =
        p.placeholder == DeducedType::Auto ? "auto" : "decltype(auto)";
  } else if (p.self_type) {
    row["kind"] = "self";
  } else if (p.ttp_param) {
    row["kind"] = "template-param";
    row["index"] = int(*p.ttp_param);
    Json::Array arguments;
    for (auto &arg : p.arguments)
      if (arg.value)
        arguments.emplace_back(
            Json{{"kind", "value"}, {"expression", arg.value->json()}});
      else
        arguments.push_back(describe(arg));
    for (size_t i = 0; i < arguments.size(); ++i)
      if (!p.argument_expansions[i].empty())
        arguments[i]["expand"] = true;
    row["arguments"] = std::move(arguments);
  } else if (p.decltype_expr) {
    row["kind"] = "decltype";
    row["expression"] = p.decltype_expr->json();
  } else if (p.parameter && p.pack_index) {
    row["kind"] = "pack-index";
    row["index"] = int(*p.parameter);
    row["pack_index"] = p.pack_index->json();
  } else if (p.parameter) {
    row["kind"] = "parameter";
    row["index"] = int(*p.parameter);
  } else if (p.fixed) {
    row["kind"] = "type";
    row["type"] = describe(*p.fixed);
  } else {
    row["kind"] = p.class_application ? "class" : "alias";
    row["name"] = p.application;
    Json::Array arguments;
    for (auto &arg : p.arguments)
      if (arg.value)
        arguments.emplace_back(
            Json{{"kind", "value"}, {"expression", arg.value->json()}});
      else
        arguments.push_back(describe(arg));
    for (size_t i = 0; i < p.argument_expansions.size(); ++i)
      if (!p.argument_expansions[i].empty())
        arguments[i]["expand"] = true;
    row["arguments"] = std::move(arguments);
  }
  if (!p.member_path.empty()) {
    Json::Array members;
    for (const auto &m : p.member_path)
      members.emplace_back(m);
    row["members"] = std::move(members);
  }
  return row;
}

Json function_parameters(
    std::span<const ModuleDeclarations::ClassTemplate::TemplateMethodParam>
        params) {
  Json::Array rows;
  for (auto &p : params) {
    Json row{{"name", p.name},
             {"location", site(p.location)},
             {"type", describe(p.type)}};
    if (p.is_object_param)
      row["object"] = true;
    if (!p.expansion.empty())
      row["pack"] = true;
    if (p.default_value)
      row["default"] = p.default_value->json();
    rows.push_back(std::move(row));
  }
  return rows;
}

using Parameters = vector<ModuleDeclarations::TemplateParameter>;

TemplateReference template_reference(const Json &row, const Parameters &visible,
                                     TemplateKind kind) {
  TemplateReference saved{site(row), kind};
  require(row.get("layers").null() && row.get("members").null() &&
          row.get("const").null() && row.get("volatile").null() &&
          row.get("index").null() && row.get("arguments").null());
  if (!row.get("parameter").null()) {
    auto i = row.at("parameter").integer();
    require(row.get("name").null() && i >= 0 && size_t(i) < visible.size() &&
            !visible[size_t(i)].is_pack &&
            visible[size_t(i)].template_kind == kind);
    saved.parameter = size_t(i);
  } else {
    saved.name = row.at("name").str();
    require(!saved.name.empty());
  }
  return saved;
}

std::optional<TemplateKind> argument_kind(const Json &arg) {
  auto &kind = arg.at("kind").str();
  if (kind == "template")
    return TemplateKind::Type;
  if (kind == "concept-template")
    return TemplateKind::Concept;
  return {};
}

Json template_parameters(const Parameters &head) {
  Json::Array params;
  for (auto &param : head) {
    Json item{{"name", param.name}};
    if (param.is_pack)
      item["pack"] = true;
    if (param.outer_default)
      item["outer_default"] = true;
    if (param.template_kind) {
      if (param.outer_constraint)
        item["outer_constraint"] = true;
      if (param.head_constraint)
        item["head_constraint"] = param.head_constraint->json();
      item["kind"] = *param.template_kind == TemplateKind::Concept
                         ? "concept-template"
                         : "template";
      item["parameters"] = template_parameters(param.template_params);
    } else if (!param.is_type()) {
      if (param.value_pattern) {
        item["parameter_type"] = describe(*param.value_pattern);
        if (param.outer_type)
          item["outer_type"] = true;
      } else if (param.value_type_desc)
        item["type_desc"] = describe(*param.value_type_desc);
      else {
        item["value_type"] = param.value_type;
        if (param.enum_value_type)
          item["enum_value_type"] = true;
      }
    }
    if (param.default_value)
      item["default_value"] = param.default_value->json();
    if (param.fallback)
      item["default_type"] = describe(*param.fallback);
    if (param.default_template)
      item["default_template"] = describe(*param.default_template);
    params.push_back(std::move(item));
  }
  return params;
}

void identifier(const string &id, const Dialect &dialect,
                bool function = false);

void qualified_identifier(const string &name, const Dialect &dialect) {
  size_t start = 0;
  for (;;) {
    auto end = name.find("::", start);
    identifier(name.substr(start, end - start), dialect);
    if (end == string::npos)
      return;
    start = end + 2;
  }
}

struct PatternReader {
  const Dialect &dialect;
  unsigned lambda_depth = 0;
  PackExpansion *expansion = nullptr;
  unsigned argument_depth = 0;
  bool class_context = false;

  // Type patterns inside an expression retain the visible function
  // parameters, even through nested template-ids and array declarators.
  struct OperandScope {
    std::span<const string> fields;
    bool calls = false;
    size_t parameters = 0;
    bool ordinary = false;
    bool inherited = false;
    bool object = false;
    bool self = false;
    std::span<const size_t> packs;
  } operands;

  bool record_pack(size_t index) const {
    if (!expansion)
      return false;
    expansion->add(index);
    return true;
  }
  std::shared_ptr<DependentValue>
  value(const Json &row, const Parameters &visible,
        std::span<const string> fields = {}, bool allow_member_calls = false,
        size_t method_param_count = 0, bool allow_if = false,
        bool ordinary_params = false, bool allow_inherited_fields = false,
        bool allow_this = false, bool allow_self = false,
        std::span<const size_t> method_packs = {}) const;
  ValuePattern operand(const Json &row, const Parameters &visible) const {
    auto &s = operands;
    return value(row, visible, s.fields, s.calls, s.parameters, false,
                 s.ordinary, s.inherited, s.object, s.self, s.packs);
  }
  Pattern pattern(const Json &row, const Parameters &visible,
                  unsigned depth = 0, bool allow_self = false,
                  bool allow_placeholder = false) const;
  Pattern return_type(const Json &row, const Parameters &visible,
                      const Loc &loc, bool allow_self = false,
                      bool conversion = false) const;
  Pattern constant_type(const Json &row, const Parameters &visible,
                        const Loc &loc) const;
  using TemplateParameter = ModuleDeclarations::TemplateParameter;
  Parameters template_head(const Json &rows, FileSet &seen, bool function,
                           Parameters visible = {}, unsigned depth = 0,
                           const Parameters *outer = nullptr) const;
  using Param = ModuleDeclarations::ClassTemplate::TemplateMethodParam;
  vector<size_t> parameters(const Json &row, const Parameters &visible,
                            vector<Param> &params, ParameterForm form) const;
};

Parameters PatternReader::template_head(const Json &rows, FileSet &seen,
                                        bool function, Parameters visible,
                                        unsigned depth,
                                        const Parameters *outer) const {
  require(depth < 64);
  auto &params = rows.array();
  require(!params.empty());
  // Defaults can refer to outer parameters and those already read.
  // A function may deduce a later parameter from its arguments.
  visible.reserve(visible.size() + params.size());
  bool defaults = false;
  for (size_t pi = 0; pi < params.size(); ++pi) {
    auto &p = params[pi];
    auto &id = p.at("name").str();
    identifier(id, dialect);
    require(seen.insert(id).second);
    TemplateParameter item{id};
    if (!p.get("pack").null())
      item.is_pack = p.at("pack").boolean();
    if (!p.get("outer_type").null()) {
      require(outer && !outer->empty() && p.at("outer_type").boolean() &&
              !p.get("parameter_type").null());
      item.outer_type = true;
    }
    if (!p.get("parameter_type").null()) {
      require(p.get("kind").null() && p.get("type_desc").null() &&
              p.get("value_type").null() && p.get("enum_value_type").null());
      const auto &head = item.outer_type ? *outer : visible;
      auto shape = pattern(p.at("parameter_type"), head);
      require(shape.parameter && !shape.pack_index &&
              !head[*shape.parameter].is_pack &&
              std::ranges::all_of(shape.layers, [](auto &layer) {
                return layer.kind == K::Ptr || layer.kind == K::Ref;
              }));
      item.value_pattern = std::move(shape);
    } else if (!p.get("kind").null()) {
      auto &kind = p.at("kind").str();
      require(p.get("type_desc").null() && p.get("value_type").null());
      if (kind == "concept-template") {
        require(dialect.year >= 26 && p.get("head_constraint").null() &&
                p.get("outer_constraint").null());
        item.template_kind = TemplateKind::Concept;
      } else {
        require(!item.is_pack && kind == "template");
        item.template_kind = TemplateKind::Type;
      }
      FileSet inner_names;
      Parameters enclosing;
      if (outer)
        enclosing = *outer;
      enclosing.insert(enclosing.end(), visible.begin(), visible.end());
      item.template_params = template_head(p.at("parameters"), inner_names,
                                           false, {}, depth + 1, &enclosing);
      if (!p.get("outer_constraint").null()) {
        require(!enclosing.empty() && p.at("outer_constraint").boolean() &&
                !p.get("head_constraint").null());
        item.outer_constraint = true;
        enclosing.insert(enclosing.end(), item.template_params.begin(),
                         item.template_params.end());
      }
      if (!p.get("head_constraint").null())
        item.head_constraint =
            value(p.at("head_constraint"),
                  item.outer_constraint ? enclosing : item.template_params);
    } else if (!p.get("type_desc").null()) {
      require(p.get("value_type").null());
      item.value_type_desc = type(p.at("type_desc"));
    } else if (!p.get("value_type").null()) {
      auto &vname = p.at("value_type").str();
      bool is_enum_val =
          !p.get("enum_value_type").null() && p.at("enum_value_type").boolean();
      if (is_enum_val) {
        require(!vname.empty());
        item.enum_value_type = true;
      } else
        require(vname == "auto" ||
                DependentValue::scalar_kind(vname).has_value());
      item.value_type = vname;
    }
    require(item.template_kind || (p.get("head_constraint").null() &&
                                   p.get("outer_constraint").null()));
    Parameters combined;
    if (!p.get("outer_default").null()) {
      require(outer && !outer->empty() && p.at("outer_default").boolean() &&
              (!p.get("default_type").null() ||
               !p.get("default_value").null() ||
               !p.get("default_template").null()));
      combined = *outer;
      combined.insert(combined.end(), visible.begin(), visible.end());
      item.outer_default = true;
    }
    const auto &context = item.outer_default ? combined : visible;
    if (!p.get("default_type").null()) {
      require(item.is_type());
      item.fallback =
          pattern(p.at("default_type"), context, 0, class_context && !depth);
    }
    if (!p.get("default_value").null()) {
      require(!item.is_type() && !item.template_kind);
      item.default_value = operand(p.at("default_value"), context);
    }
    if (!p.get("default_template").null()) {
      require(item.template_kind.has_value());
      item.default_template = template_reference(p.at("default_template"),
                                                 context, *item.template_kind);
      require(!item.outer_default || item.default_template->parameter);
    }
    require(!item.is_pack ||
            ((function || pi + 1 == params.size()) && !item.has_default()));
    if (item.has_default())
      defaults = true;
    else
      require(function || item.is_pack || !defaults);
    visible.push_back(std::move(item));
  }
  return visible;
}

vector<size_t> PatternReader::parameters(const Json &row,
                                         const Parameters &visible,
                                         vector<Param> &params,
                                         ParameterForm form) const {
  const auto &rows = row.at("parameters").array();
  FileSet seen;
  vector<size_t> packs;
  bool defaults = false;
  for (auto &p : rows) {
    auto &name = p.at("name").str();
    if (!name.empty()) {
      identifier(name, dialect);
      require(seen.insert(name).second);
    }
    bool object = !p.get("object").null() && p.at("object").boolean();
    if (object)
      require(form == ParameterForm::ExplicitObject && params.empty() &&
              dialect.year >= 23);
    bool is_pack = !p.get("pack").null() && p.at("pack").boolean();
    require(!is_pack || allows_parameter_pack(form));
    PackExpansion expanded;
    auto reader = *this;
    reader.expansion = is_pack ? &expanded : nullptr;
    auto type = reader.pattern(p.at("type"), visible, 0,
                               form != ParameterForm::FreeTemplate);
    if (is_pack) {
      require(!expanded.empty());
      packs.push_back(params.size());
    }
    ValuePattern init;
    if (!p.get("default").null()) {
      require(!object && !is_pack);
      init = value(p.at("default"), visible, operands.fields, class_context,
                   params.size() + 1, false, false, false, false, false, packs);
      require(!init->evaluated_parameter());
      defaults = true;
    } else {
      require(is_pack || !defaults);
    }
    params.push_back(
        {name, site(p), std::move(type), std::move(init), object,
         std::move(expanded)});
  }
  return packs;
}

std::shared_ptr<DependentValue> PatternReader::value(
    const Json &row, const Parameters &visible, std::span<const string> fields,
    bool allow_member_calls, size_t method_param_count, bool allow_if,
    bool ordinary_params, bool allow_inherited_fields, bool allow_this,
    bool allow_self, std::span<const size_t> method_packs) const {
  unsigned remaining = 512;
  Parameters cur_visible = visible;
  size_t cur_mp = method_param_count;
  FileSet block_aliases;
  auto *active = expansion;
  auto is_method_pack = [&](size_t index) {
    return std::ranges::find(method_packs, index) != method_packs.end();
  };
  auto pack_ok = [&](size_t i, bool method = false) {
    if (!active)
      return false;
    active->add(i, method);
    return true;
  };
  auto param_ok = [&](size_t i, bool want_type) {
    return i < cur_visible.size() && !cur_visible[i].template_kind &&
           cur_visible[i].is_type() == want_type &&
           (!cur_visible[i].is_pack || pack_ok(i));
  };
  auto vis_param_ok = [&](size_t i, bool want_type) {
    return i < visible.size() && !visible[i].template_kind &&
           visible[i].is_type() == want_type &&
           (!visible[i].is_pack || pack_ok(i));
  };
  auto read_concept = [&](const Json &name, const Json &index,
                          bool spread = false) {
    DependentValue::ValueTemplateRef ref;
    if (!index.null()) {
      auto i = index.integer();
      require(name.null() && i >= 0 && size_t(i) < visible.size() &&
              visible[size_t(i)].template_kind == TemplateKind::Concept);
      bool pack = visible[size_t(i)].is_pack;
      require(spread ? pack : !pack || pack_ok(size_t(i)));
      ref.parameter = size_t(i);
    } else {
      require(!spread);
      ref.name = name.str();
      qualified_identifier(ref.name, dialect);
    }
    return ref;
  };
  auto read_local_type = [&](const Parameters &params, const Json &trow,
                             bool allow_pack =
                                 false) -> DependentValue::LocalType {
    DependentValue::LocalType rt;
    auto &tk = trow.at("kind").str();
    if (tk == "type-parameter") {
      auto i = trow.at("index").integer();
      require(
          i >= 0 && size_t(i) < params.size() && params[size_t(i)].is_type() &&
          (!params[size_t(i)].is_pack || (allow_pack && pack_ok(size_t(i)))));
      rt.type_param = size_t(i);
    } else {
      require(tk == "scalar");
      auto sk = DependentValue::scalar_kind(trow.at("type").str());
      require(sk.has_value() && *sk != K::Null);
      rt.scalar_type = *sk;
    }
    if (!trow.get("members").null()) {
      require(rt.type_param.has_value());
      for (const auto &m : trow.at("members").array()) {
        auto &ms = m.str();
        require(!ms.empty() && !ms.contains("::") && !keyword(ms));
        rt.member_path.push_back(ms);
      }
    }
    if (!trow.get("const").null())
      rt.is_const = trow.at("const").boolean();
    if (!trow.get("ref").null()) {
      auto &rk = trow.at("ref").str();
      require(rk == "pointer" || rk == "lvalue" || rk == "rvalue");
      rt.ref_or_ptr = rk == "pointer"  ? K::Ptr
                      : rk == "lvalue" ? K::Ref
                                       : K::RRef;
    }
    return rt;
  };
  auto read = [&](auto &&self, const Json &part, unsigned depth,
                  bool in_if = false, bool can_break = false,
                  bool can_continue = false,
                  bool in_switch = false,
                  bool argument = false) -> std::shared_ptr<DependentValue> {
    require(depth < 64 && remaining != 0);
    --remaining;
    auto node = std::make_shared<DependentValue>();
    node->loc = site(part);
    auto read_pattern = [&](const Json &arg, bool allow_template,
                            bool query = false, bool declaration = false) {
      require(arg.at("kind").str() == "type-pattern" &&
              arg.get("expand").null());
      auto &row = arg.at("pattern");
      auto &category = row.at("kind").str();
      auto use = std::make_shared<DependentValue::TypeUse>();
      if (category == "template") {
        require(allow_template);
        use->image.template_argument =
            template_reference(row, visible, TemplateKind::Type);
      } else {
        bool declarator = category == "parameter" || category == "type";
        bool fixed =
            category == "type" && (node->callee_index || node->op == "cast");
        require(fixed || category == "class" || category == "alias" ||
                category == "template-param" ||
                (query && class_context && category == "self") ||
                (query && category == "decltype") ||
                (query && category == "pack-index" && dialect.year >= 26) ||
                (declarator && query));
        auto inner = *this;
        // A type inside a fold or an argument expansion belongs to its
        // innermost pattern, just like a direct value parameter.
        inner.expansion = active;
        inner.operands = {fields,
                          allow_member_calls,
                          cur_mp,
                          ordinary_params,
                          allow_inherited_fields,
                          allow_this,
                          allow_self,
                          method_packs};
        require(++inner.argument_depth <= 16);
        use->image = inner.pattern(row, visible, 0, class_context);
        if (declarator && !fixed && !declaration)
          require(!use->image.layers.empty() ||
                  !use->image.member_path.empty() ||
                  use->image.cv != DependentType::Cv{});
      }
      return use;
    };
    auto read_argument =
        [&](const Json &arg,
            bool allow_concept) -> DependentValue::TemplateOperand {
      auto &kind = arg.at("kind").str();
      if (kind == "concept") {
        require(allow_concept && dialect.year >= 26);
        DependentValue::TemplateOperand result;
        bool spread = !arg.get("expand").null();
        if (spread)
          require(arg.at("expand").boolean());
        result.concept_ref =
            read_concept(arg.get("name"), arg.get("parameter"), spread);
        if (spread)
          result.expansion.add(*result.concept_ref.parameter);
        return result;
      }
      require(arg.get("expand").null());
      if (kind == "type-pattern") {
        DependentValue::TemplateOperand result;
        result.pattern = read_pattern(arg, allow_concept, true);
        return result;
      }
      if (kind == "type-parameter") {
        auto i = arg.at("index").integer();
        require(i >= 0 && vis_param_ok(size_t(i), true));
        return {DependentValue::LocalType{size_t(i)}};
      }
      if (kind == "scalar" || kind == "type") {
        auto type = read_local_type(
            visible, kind == "type" ? arg.at("type") : arg, true);
        bool compound = type.is_const || type.ref_or_ptr != K::Void ||
                        !type.member_path.empty();
        require(compound == (kind == "type"));
        return {std::move(type)};
      }
      require(kind == "value" || (!node->callee_index && kind == "decltype"));
      return {std::nullopt, self(self, arg.at("expression"), depth + 1),
              kind == "decltype"};
    };
    // Each argument owns its ellipsis. Reconstruct the pack slots from
    // the enclosed pattern, without lending them to an enclosing fold.
    auto read_expansion = [&](const Json &arg, bool allow_concept) {
      if (arg.at("kind").str() != "pack-expansion")
        return read_argument(arg, allow_concept);
      require(!node->callee_index && !visible.empty() && !ordinary_params &&
              arg.get("expand").null());
      PackExpansion use;
      auto outer = std::exchange(active, &use);
      auto a = read_argument(arg.at("pattern"), false);
      active = outer;
      require(!use.empty());
      a.expansion = std::move(use);
      return a;
    };
    auto read_value_arguments = [&](const Json &row, const auto &ref, auto &out,
                                    size_t implicit) {
      const Json::Array empty;
      const auto &args = implicit && row.null() ? empty : row.array();
      require(args.size() <= 16);
      // A concept parameter supplies its own defaults. A compound
      // requirement supplies its first argument implicitly.
      const Parameters *head = nullptr;
      if (ref.parameter) {
        head = &visible[*ref.parameter].template_params;
        require(!head->empty() && (head->back().is_pack ||
                                   implicit + args.size() <= head->size()));
        require(!implicit || head->front().is_type());
        for (size_t i = implicit + args.size(); i < head->size(); ++i)
          require((*head)[i].is_pack || (*head)[i].has_default());
      }
      for (auto &arg : args) {
        auto a = read_expansion(arg, true);
        if (head) {
          auto &slot =
              (*head)[std::min(implicit + out.size(), head->size() - 1)];
          require((a.expansion.empty() || slot.is_pack) &&
                  ModuleDeclarations::matches_template_argument(
                      a, slot.is_type(), slot.template_kind));
        }
        out.push_back(std::move(a));
      }
    };
    auto read_member_name = [&](const Json &id) -> string {
      if (auto path = std::get_if<Json::Array>(&id.data)) {
        require(!visible.empty() && !ordinary_params && path->size() >= 2 &&
                path->size() <= 32);
        string name;
        for (auto &component : *path) {
          identifier(component.str(), dialect);
          if (!name.empty())
            name += "::";
          name += component.str();
        }
        return name;
      }
      auto &name = id.str();
      require(!name.empty() && !name.contains("::") && !keyword(name));
      return name;
    };
    auto read_template_arguments = [&] {
      if (part.get("template_args").null())
        return;
      auto &targs = part.at("template_args").array();
      require(targs.size() <= 16);
      auto &args = node->callee_template_args.emplace();
      for (auto &arg : targs) {
        auto a = read_expansion(arg, false);
        if (node->callee_index && !a.expression)
          require(a.pattern && a.pattern->image.fixed &&
                  a.pattern->image.layers.empty() &&
                  a.pattern->image.cv == DependentType::Cv{});
        args.push_back(std::move(a));
      }
    };
    auto read_binding_type = [&] {
      require(int(!part.get("self").null()) + int(!part.get("index").null()) +
                  int(!part.get("type").null()) +
                  int(!part.get("target").null()) <=
              1);
      if (!part.get("self").null()) {
        require(allow_self && part.at("self").boolean());
        node->let_self = true;
      } else if (!part.get("index").null()) {
        auto i = part.at("index").integer();
        require(i >= 0 && size_t(i) < cur_visible.size() &&
                cur_visible[i].is_type() && !cur_visible[i].is_pack);
        node->cast_param = size_t(i);
      } else if (!part.get("type").null()) {
        auto sk = DependentValue::scalar_kind(part.at("type").str());
        require(sk.has_value() && *sk != K::Null);
        node->cast_kind = *sk;
      } else if (!part.get("target").null()) {
        require(!ordinary_params);
        node->type_query = read_pattern(part.at("target"), false, true, true);
      }
      return node->let_self || node->cast_param || node->cast_kind ||
             node->type_query;
    };
    auto &kind = part.at("kind").str();
    require(part.get("overload").null() || kind == "call" ||
            kind == "function-id");
    require(kind == "call" ||
            (part.get("unqualified").null() && part.get("adl_only").null() &&
             part.get("lookup_paths").null()));
    require(part.get("template_args").null() || kind == "call" ||
            kind == "dot-call" || kind == "arrow-call");
    require(part.get("direct").null() || kind == "init" ||
            kind == "designated-init");
    if (kind == "bool") {
      node->literal_kind = K::Bool;
      node->literal = part.at("value").boolean() ? 1 : 0;
    } else if (kind == "null") {
      node->literal_kind = K::Null;
      node->literal = 0;
    } else if (kind == "string-literal") {
      auto k = DependentValue::integral_kind(part.at("type").str());
      require(k && (*k == K::Char || *k == K::WChar || *k == K::Char8 ||
                    *k == K::Char16 || *k == K::Char32));
      auto &text = part.at("bytes").str();
      require(!text.empty() && text.size() % 2 == 0 &&
              text.size() <= 2 * ModuleDeclarations::Object::max_bytes &&
              text.find_first_not_of("0123456789abcdef") == string::npos);
      node->literal_kind = *k;
      node->string_bytes = std::make_shared<const string>(unhex(text));
    } else if (kind == "float") {
      auto parsed_kind = DependentValue::scalar_kind(part.at("type").str());
      require(parsed_kind.has_value() &&
              DependentValue::real_kind(*parsed_kind));
      const auto &text = part.at("bits").str();
      size_t width =
          (*parsed_kind == K::Float || *parsed_kind == K::Float32) ? 4 : 8;
      require(text.size() == 2 * width &&
              text.find_first_not_of("0123456789abcdef") == string::npos);
      auto bytes = unhex(text);
      uint64_t bits = 0;
      for (size_t i = width; i; --i)
        bits = (bits << 8) | uint8_t(bytes[i - 1]);
      node->literal_kind = *parsed_kind;
      node->literal = bits;
    } else if (kind == "enum") {
      const auto &ename = part.at("type").str();
      require(!ename.empty());
      const auto &s = part.at("value").str();
      require(!s.empty());
      uint64_t bits = 0;
      auto parsed = std::from_chars(s.data(), s.data() + s.size(), bits);
      require(parsed.ec == std::errc{} && parsed.ptr == s.data() + s.size());
      node->literal_kind = K::Enum;
      node->enum_name = ename;
      node->literal = bits;
    } else if (kind == "integer" || kind == "character") {
      node->is_character = kind == "character";
      auto &type_field = part.get("type");
      if (type_field.null()) {
        require(!node->is_character);
        node->literal_kind = K::Int;
        auto v = part.at("value").integer();
        require(v >= 0);
        node->literal = uint64_t(v);
      } else {
        auto parsed_kind = DependentValue::integral_kind(type_field.str());
        require(parsed_kind.has_value() && *parsed_kind != K::Bool);
        node->literal_kind = *parsed_kind;
        node->literal =
            read_integral_value(node->literal_kind, part.at("value"));
        if (node->is_character) {
          auto k = node->literal_kind;
          require(k == K::Char || k == K::WChar || k == K::Char8 ||
                  k == K::Char16 || k == K::Char32 || k == K::Int);
          // The sign of plain char and the width of wchar_t depend on the
          // target. Permit a sign-extended value or one unsigned code unit.
          if (k == K::Char)
            require(node->literal <= 255 || node->literal >= uint64_t(-128));
          if (k == K::WChar)
            require(node->literal <= UINT32_MAX ||
                    node->literal >= uint64_t(INT32_MIN));
        }
      }
    } else if (kind == "field") {
      auto &fname = part.at("name").str();
      require(allow_inherited_fields
                  ? (!fname.empty() && !fname.contains("::") && !keyword(fname))
                  : std::ranges::find(fields, fname) != fields.end());
      node->field_name = fname;
    } else if (kind == "object") {
      auto &oname = part.at("name").str();
      require(!oname.empty());
      node->object_name = oname;
    } else if (kind == "function-id") {
      auto index = part.at("overload").integer();
      auto &name = part.at("name").str();
      require(index > 0 && !name.empty() &&
              (visible.empty() || ordinary_params));
      node->op = "function-id";
      node->callee_name = name;
      node->callee_index = size_t(index);
    } else if (kind == "init" || kind == "designated-init") {
      auto &elems = part.at("elements").array();
      bool designated = kind == "designated-init";
      require(elems.size() <= 256);
      // Ordinary record expressions already describe initialized subobjects.
      // A designator is resolved only when a template gets its target type.
      if (designated)
        require(!elems.empty() && !visible.empty() && !ordinary_params);
      node->is_init = true;
      if (!part.get("direct").null()) {
        // An argument supplies a brace-enclosed list, never the direct
        // initializer of a declaration or functional conversion.
        require(!argument && !visible.empty() && !ordinary_params);
        node->direct_init = part.at("direct").boolean();
      }
      for (auto &el : elems) {
        DependentValue::InitClause clause;
        if (designated) {
          clause.designator = el.at("name").str();
          identifier(clause.designator, dialect);
          clause.loc = site(el);
        }
        clause.value = self(self, designated ? el.at("value") : el, depth + 1);
        require(designated || !clause.value->direct_init);
        node->elements.push_back(std::move(clause));
      }
    } else if (kind == "lambda") {
      require(lambda_depth < 16 && !visible.empty() && !ordinary_params);
      auto spec = std::make_shared<DependentValue::Lambda>();
      auto inner = visible;
      if (!part.get("enclosing_types").null()) {
        auto count = part.at("enclosing_types").integer();
        require(count > 0 && size_t(count) <= block_aliases.size());
        spec->enclosing_types = size_t(count);
        inner.resize(inner.size() + spec->enclosing_types);
      }
      FileSet seen;
      for (auto &p : visible)
        seen.insert(p.name);
      auto &head = part.at("template_parameters").array();
      require(head.size() <= 32);
      for (auto &id : head) {
        auto &name = id.str();
        identifier(name, dialect);
        require(seen.insert(name).second);
        spec->template_parameters.push_back(name);
        inner.push_back({name});
      }
      spec->capture_default = part.at("capture_default").boolean();
      if (!part.get("host").null()) {
        auto &host = part.at("host").str();
        require(allow_this && (host == "pointer" || host == "copy"));
        spec->captures_this = true;
        spec->copy_this = host == "copy";
      }
      auto &captures = part.at("captures").array();
      require(captures.size() <= 32);
      vector<string> captured_names;
      for (auto &capture : captures) {
        auto &name = capture.at("name").str();
        identifier(name, dialect);
        require(seen.insert(name).second);
        bool initialized = capture.at("initialized").boolean();
        auto init = self(self, capture.at("value"), depth + 1);
        require(initialized || init->method_param);
        captured_names.push_back(name);
        spec->captures.push_back(
            {name, site(capture), capture.at("ref").boolean(), initialized});
        node->call_args.push_back(std::move(init));
      }
      auto &parameters = part.at("parameters").array();
      require(parameters.size() <= 32);
      for (auto &param : parameters) {
        auto &name = param.at("name").str();
        if (!name.empty()) {
          identifier(name, dialect);
          require(seen.insert(name).second);
        }
        spec->parameters.push_back(
            {name, site(param), read_local_type(inner, param.at("type"))});
      }
      if (part.get("result").null()) {
        auto &result = part.at("deduced_result").str();
        require(result == "auto" || result == "decltype(auto)");
        spec->deduced_result =
            result == "auto" ? DeducedType::Auto : DeducedType::DecltypeAuto;
      } else if (part.at("result").at("kind").str() == "auto") {
        require(part.get("deduced_result").null());
        auto use = std::make_shared<DependentValue::TypeUse>();
        use->image = return_type(part, inner, node->loc);
        for (auto &layer : use->image.layers)
          require(layer.kind != K::Array);
        node->type_query = std::move(use);
      } else {
        require(part.get("deduced_result").null());
        spec->deduced_result = DeducedType::None;
        spec->result = read_local_type(inner, part.at("result"));
      }
      spec->is_mutable = part.at("mutable").boolean();
      spec->is_static = part.at("static").boolean();
      require(!spec->is_static || (dialect.year >= 23 && !spec->is_mutable &&
                                   !spec->capture_default &&
                                   !spec->captures_this && captures.empty()));
      spec->is_consteval = part.at("consteval").boolean();
      spec->is_noexcept = part.at("noexcept").boolean();
      PatternReader nested{dialect, lambda_depth + 1, nullptr, argument_depth,
                           class_context};
      if (!part.get("condition").null()) {
        require(spec->is_noexcept);
        node->right = nested.value(part.at("condition"), inner, {}, false,
                                   parameters.size());
      }
      node->left = nested.value(part.at("body"), inner, captured_names, false,
                                parameters.size(), true, false, false,
                                spec->captures_this);
      node->lambda = std::move(spec);
    } else if (kind == "invoke") {
      require(!visible.empty() && !ordinary_params);
      node->op = "invoke";
      node->left = self(self, part.at("target"), depth + 1);
      auto &args = part.at("arguments").array();
      require(args.size() <= 16);
      for (auto &a : args)
        node->call_args.push_back(
            self(self, a, depth + 1, false, false, false, false, true));
    } else if (kind == "member-call") {
      require(allow_member_calls);
      auto &cname = part.at("callee").str();
      require(!cname.empty());
      node->is_member_call = true;
      node->callee_name = cname;
      auto &args = part.at("arguments").array();
      require(args.size() <= 16);
      for (auto &a : args)
        node->call_args.push_back(
            self(self, a, depth + 1, false, false, false, false, true));
    } else if (kind == "call") {
      auto &cname = part.at("callee").str();
      require(!cname.empty());
      node->callee_name = cname;
      using CallLookup = DependentValue::CallLookup;
      if (!part.get("unqualified").null() && part.at("unqualified").boolean())
        node->call_lookup = CallLookup::Unqualified;
      if (!part.get("adl_only").null()) {
        require(part.at("adl_only").boolean() &&
                node->call_lookup == CallLookup::Unqualified &&
                !visible.empty() && !ordinary_params);
        identifier(cname, dialect);
        node->call_lookup = CallLookup::AdlOnly;
      }
      if (!part.get("lookup_paths").null()) {
        auto &paths = part.at("lookup_paths").array();
        require(paths.size() >= 2 && node->call_lookup != CallLookup::AdlOnly &&
                (node->call_lookup != CallLookup::Unqualified ||
                 !cname.contains("::")));
        qualified_identifier(cname, dialect);
        FileSet seen;
        auto name = unqualified(cname);
        for (auto &item : paths) {
          auto &path = item.str();
          qualified_identifier(path, dialect);
          require(unqualified(path) == name && seen.insert(path).second);
          node->callee_paths.push_back(path);
        }
      }
      if (!part.get("overload").null()) {
        auto index = part.at("overload").integer();
        require(index > 0 && (visible.empty() || ordinary_params) &&
                node->call_lookup == CallLookup::Qualified &&
                node->callee_paths.empty());
        node->callee_index = size_t(index);
      }
      read_template_arguments();
      auto &args = part.at("arguments").array();
      require(args.size() <= 16);
      for (auto &a : args)
        node->call_args.push_back(
            self(self, a, depth + 1, false, false, false, false, true));
    } else if (kind == "value-parameter") {
      auto i = part.at("index").integer();
      require(i >= 0 && param_ok(size_t(i), false));
      node->parameter = size_t(i);
    } else if (kind == "method-parameter") {
      auto i = part.at("index").integer();
      require(i >= 0 && size_t(i) < cur_mp &&
              (!is_method_pack(size_t(i)) || pack_ok(size_t(i), true)));
      node->method_param = size_t(i);
    } else if (kind == "requires") {
      node->op = "requires";
      size_t saved_mp = cur_mp;
      FileSet rpseen;
      for (const auto &prow : part.at("parameters").array()) {
        auto &pn = prow.at("name").str();
        require(!pn.empty() && !pn.contains("::") && !keyword(pn));
        require(rpseen.insert(pn).second);
        DependentValue::LocalParameter param{pn, site(prow)};
        auto &type = prow.at("type");
        if (type.at("kind").str() == "type-pattern")
          param.type_pattern = read_pattern(type, false, true);
        else
          param.type = read_local_type(visible, type);
        node->req_params.push_back(std::move(param));
        ++cur_mp;
      }
      auto &rrows = part.at("requirements").array();
      require(!rrows.empty() && rrows.size() <= 64);
      for (const auto &rrow : rrows) {
        DependentValue::Requirement req;
        req.loc = site(rrow);
        auto &rk = rrow.at("kind").str();
        if (rk != "compound")
          require(rrow.get("concept").null() &&
                  rrow.get("concept_parameter").null() &&
                  rrow.get("concept_args").null());
        if (rk == "simple") {
          req.kind = DependentValue::Requirement::Kind::Simple;
          req.expr = self(self, rrow.at("expression"), depth + 1);
        } else if (rk == "type") {
          req.kind = DependentValue::Requirement::Kind::Type;
          const auto &type = rrow.at("type");
          if (type.at("kind").str() == "type-pattern") {
            auto pattern = read_pattern(type, false);
            require(pattern->image.cv == DependentType::Cv{} &&
                    pattern->image.layers.empty());
            req.type_pattern = std::move(pattern);
          } else
            req.type = read_local_type(visible, type);
        } else if (rk == "nested") {
          req.kind = DependentValue::Requirement::Kind::Nested;
          req.expr = self(self, rrow.at("expression"), depth + 1);
        } else {
          require(rk == "compound");
          req.kind = DependentValue::Requirement::Kind::Compound;
          req.expr = self(self, rrow.at("expression"), depth + 1);
          if (!rrow.get("noexcept").null())
            req.is_noexcept = rrow.at("noexcept").boolean();
          if (!rrow.get("concept").null() ||
              !rrow.get("concept_parameter").null()) {
            req.return_concept = read_concept(rrow.get("concept"),
                                              rrow.get("concept_parameter"));
            read_value_arguments(rrow.get("concept_args"), req.return_concept,
                                 req.return_concept_args, 1);
          } else
            require(rrow.get("concept_args").null());
        }
        node->requirements.push_back(std::move(req));
      }
      cur_mp = saved_mp;
    } else if (kind == "concept-id" || kind == "variable-template-id") {
      node->op = "template-id";
      if (kind == "variable-template-id") {
        // A named variable template must resolve to a previously declared
        // primary in this module. It cannot alias a concept parameter.
        require(part.get("parameter").null());
        node->value_template.kind = TemplateKind::Variable;
        node->value_template.name = part.at("name").str();
        qualified_identifier(node->value_template.name, dialect);
      } else {
        node->value_template =
            read_concept(part.get("name"), part.get("parameter"));
      }
      read_value_arguments(part.at("arguments"), node->value_template,
                           node->value_arguments, 0);
    } else if (kind == "type-member") {
      node->op = "::";
      if (part.get("index").null()) {
        node->type_query = read_pattern(part.at("type"), false, true);
        auto &qualifier = node->type_query->image;
        require(!qualifier.fixed && qualifier.layers.empty() &&
                qualifier.cv == DependentType::Cv{});
      } else {
        require(part.get("type").null());
        auto i = part.at("index").integer();
        require(i >= 0 && vis_param_ok(size_t(i), true));
        node->type_query_param = size_t(i);
      }
      node->field_name = part.at("name").str();
      identifier(node->field_name, dialect);
    } else if (kind == "sizeof" || kind == "alignof") {
      auto i = part.at("index").integer();
      require(i >= 0 && vis_param_ok(size_t(i), true));
      node->op = kind;
      node->type_query_param = size_t(i);
    } else if (kind == "sizeof-type" || kind == "alignof-type") {
      require(part.get("index").null());
      node->op = kind[0] == 's' ? "sizeof" : "alignof";
      node->type_query = read_pattern(part.at("type"), false, true);
    } else if (kind == "sizeof-scalar" || kind == "alignof-scalar") {
      auto sk = DependentValue::scalar_kind(part.at("type").str());
      require(sk.has_value() && *sk != K::Null);
      node->op = kind[0] == 's' ? "sizeof" : "alignof";
      node->cast_kind = *sk;
    } else if (kind == "sizeof-expr") {
      node->op = "sizeof-expr";
      node->left = self(self, part.at("operand"), depth + 1);
    } else if (kind == "sizeof...") {
      auto i = part.at("index").integer();
      if (!part.get("method_pack").null() && part.at("method_pack").boolean()) {
        require(i >= 0 && is_method_pack(size_t(i)));
        node->op = kind;
        node->pack_size_method_param = size_t(i);
      } else {
        require(i >= 0 && size_t(i) < visible.size() && visible[i].is_pack);
        node->op = kind;
        node->pack_size_param = size_t(i);
      }
    } else if (kind == "pack-index") {
      auto p_idx = part.at("pack").integer();
      if (!part.get("method_pack").null() && part.at("method_pack").boolean()) {
        require(p_idx >= 0 && is_method_pack(size_t(p_idx)));
        node->op = "pack-index";
        node->pack_index_param = size_t(p_idx);
        node->pack_index_is_method = true;
        node->left = self(self, part.at("index"), depth + 1);
      } else {
        require(p_idx >= 0 && size_t(p_idx) < visible.size() &&
                visible[size_t(p_idx)].is_pack &&
                !visible[size_t(p_idx)].is_type());
        node->op = "pack-index";
        node->pack_index_param = size_t(p_idx);
        node->left = self(self, part.at("index"), depth + 1);
      }
    } else if (kind == "fold" || kind == "pack-expansion") {
      require(kind == "fold" || argument);
      node->op = kind;
      auto uses = std::make_shared<PackExpansion>();
      auto outer = std::exchange(active, uses.get());
      node->left = self(self, part.at("pattern"), depth + 1);
      active = outer;
      if (node->left->is_init)
        require(kind == "pack-expansion" &&
                part.at("pattern").get("direct").null());
      // The pattern itself is authoritative. Check that its actual uses
      // match the saved slots, including their kind, order and count.
      auto check = [&](const Json &item, PackExpansion::Slot slot) {
        int index = item.at("pack").integer();
        bool method = !item.get("method_pack").null() &&
                      item.at("method_pack").boolean();
        require(index >= 0 && size_t(index) == slot.index && method == slot.method);
      };
      require(!uses->empty());
      if (uses->slots.size() == 1) {
        require(part.get("packs").null());
        check(part, uses->slots.front());
      } else {
        require(part.get("pack").null() && part.get("method_pack").null());
        auto &items = part.at("packs").array();
        require(items.size() == uses->slots.size());
        for (size_t i = 0; i < items.size(); ++i)
          check(items[i], uses->slots[i]);
      }
      node->expansion = std::move(uses);
      if (kind == "fold") {
        node->fold_op = part.at("operator").str();
        require(DependentValue::fold_operator(node->fold_op));
        node->fold_right = part.at("right_fold").boolean();
        if (!part.get("init").null()) {
          active = nullptr;
          node->right = self(self, part.at("init"), depth + 1);
          active = outer;
        }
      } else {
        require(part.get("init").null() && part.get("operator").null() &&
                part.get("right_fold").null());
      }
    } else if (kind == "decay-copy") {
      node->op = "decay_copy";
      node->left = self(self, part.at("value"), depth + 1);
    } else if (kind == "cast") {
      node->op = "cast";
      if (!part.get("functional").null()) {
        require(part.at("functional").boolean() &&
                part.get("enum_type").null());
        node->functional_cast = true;
      }
      require(int(!part.get("target").null()) + int(!part.get("index").null()) +
                  int(!part.get("enum_type").null()) +
                  int(!part.get("type").null()) ==
              1);
      if (!part.get("target").null()) {
        node->type_query = read_pattern(part.at("target"), false, true);
      } else if (!part.get("index").null()) {
        auto i = part.at("index").integer();
        require(i >= 0 && vis_param_ok(size_t(i), true));
        node->cast_param = size_t(i);
      } else if (!part.get("enum_type").null()) {
        const auto &ename = part.at("enum_type").str();
        require(!ename.empty());
        node->cast_kind = K::Enum;
        node->enum_name = ename;
      } else if (part.at("type").str() == "void") {
        node->cast_kind = K::Void;
      } else {
        auto sk = DependentValue::scalar_kind(part.at("type").str());
        require(sk.has_value() && *sk != K::Null);
        node->cast_kind = *sk;
      }
      if (!part.get("arguments").null()) {
        require(node->functional_cast && part.get("value").null());
        auto &args = part.at("arguments").array();
        require(args.size() <= 16);
        for (auto &a : args)
          node->call_args.push_back(
              self(self, a, depth + 1, false, false, false, false, true));
      } else {
        node->left = self(self, part.at("value"), depth + 1);
        require(!node->left->is_init ||
                (node->functional_cast && node->left->direct_init));
      }
    } else if (kind == "dot-destroy" || kind == "arrow-destroy") {
      node->op = kind == "dot-destroy" ? ".~" : "->~";
      node->qualified_destroy = part.at("qualified").boolean();
      require(part.get("arguments").null() && part.get("callee").null());
      // Record pack uses in source order, with the receiver before the type.
      node->left = self(self, part.at("object"), depth + 1);
      if (part.get("index").null()) {
        node->type_query = read_pattern(part.at("type"), false);
        auto &type = node->type_query->image;
        require(type.layers.empty() && type.member_path.empty() &&
                type.cv == DependentType::Cv{});
      } else {
        auto i = part.at("index").integer();
        require(part.get("type").null() && i >= 0 &&
                vis_param_ok(size_t(i), true));
        node->type_query_param = size_t(i);
      }
    } else if (kind == "dot-call" || kind == "arrow-call") {
      auto &args = part.at("arguments").array();
      require(args.size() <= 16);
      node->op = kind == "dot-call" ? "." : "->";
      node->is_member_call = true;
      node->callee_name = read_member_name(part.at("callee"));
      node->left = self(self, part.at("object"), depth + 1);
      read_template_arguments();
      for (auto &a : args)
        node->call_args.push_back(
            self(self, a, depth + 1, false, false, false, false, true));
    } else if (kind == "member" || kind == "arrow") {
      node->op = kind == "member" ? "." : "->";
      node->field_name = read_member_name(part.at("name"));
      node->left = self(self, part.at("object"), depth + 1);
    } else if (kind == "subscript") {
      node->op = "[]";
      node->left = self(self, part.at("object"), depth + 1);
      node->right = self(self, part.at("index"), depth + 1);
    } else if (kind == "bind" || kind == "bind-constexpr") {
      require(in_if && !read_binding_type());
      auto &narr = part.at("names").array();
      require(!narr.empty());
      FileSet seen_bind;
      vector<string> bnames;
      bnames.reserve(narr.size());
      for (auto &nval : narr) {
        auto &vname = nval.str();
        require(!vname.empty() && !vname.contains("::") && !keyword(vname));
        if (vname != "_")
          require(seen_bind.insert(vname).second);
        bnames.push_back(vname);
      }
      if (!part.get("const").null())
        node->let_const = part.at("const").boolean();
      if (!part.get("decl").null()) {
        auto &dk = part.at("decl").str();
        require(dk == "lvalue" || dk == "rvalue");
        node->let_decl = dk == "lvalue" ? K::Ref : K::RRef;
      }
      node->op = kind == "bind-constexpr" ? "bind_constexpr" : "bind";
      node->left = self(self, part.at("init"), depth + 1, false, can_break,
                        can_continue, false);
      if (ordinary_params) {
        for (auto &bn : bnames) {
          ModuleDeclarations::TemplateParameter dummy;
          dummy.name = bn;
          dummy.value_type = "int";
          cur_visible.push_back(std::move(dummy));
        }
        node->right = self(self, part.at("body"), depth + 1, true, can_break,
                           can_continue, false);
        for (size_t i = 0; i < bnames.size(); ++i)
          cur_visible.pop_back();
      } else {
        cur_mp += bnames.size();
        node->right = self(self, part.at("body"), depth + 1, true, can_break,
                           can_continue, false);
        cur_mp -= bnames.size();
      }
      node->bind_names = std::move(bnames);
    } else if (kind == "local-alias") {
      require(in_if && !ordinary_params && !part.get("target").null() &&
              part.get("init").null() && part.get("decl").null() &&
              part.get("arguments").null() && part.get("default").null() &&
              part.get("const").null());
      auto &name = part.at("name").str();
      identifier(name, dialect);
      node->op = kind;
      node->field_name = name;
      require(std::ranges::none_of(visible,
                                   [&](auto &p) { return p.name == name; }));
      require(read_binding_type() && block_aliases.insert(name).second);
      node->right = self(self, part.at("body"), depth + 1, true, can_break,
                         can_continue, false);
      block_aliases.erase(name);
    } else if (kind == "let" || kind == "let-constexpr") {
      require(in_if);
      auto &vname = part.at("name").str();
      require(!vname.empty() && !vname.contains("::") && !keyword(vname));
      bool typed = read_binding_type();
      if (!part.get("const").null())
        node->let_const = part.at("const").boolean();
      if (!part.get("decl").null()) {
        auto &dk = part.at("decl").str();
        require(dk == "lvalue" || dk == "rvalue" || dk == "ptr");
        node->let_decl = dk == "lvalue"   ? K::Ref
                         : dk == "rvalue" ? K::RRef
                                          : K::Ptr;
        require(!(kind == "let-constexpr" && node->let_decl == K::RRef));
      }
      node->op = kind == "let-constexpr" ? "let_constexpr" : "let";
      node->field_name = vname;
      require(int(!part.get("init").null()) +
                  int(!part.get("arguments").null()) +
                  int(!part.get("default").null()) ==
              1);
      if (!part.get("init").null()) {
        node->left = self(self, part.at("init"), depth + 1, false, can_break,
                          can_continue, false);
        require(!node->left->is_init || typed);
      } else {
        require(typed && !ordinary_params);
        if (!part.get("arguments").null()) {
          auto &args = part.at("arguments").array();
          require(!args.empty() && args.size() <= 16);
          for (auto &a : args)
            node->call_args.push_back(
                self(self, a, depth + 1, false, false, false, false, true));
        } else
          require(part.at("default").boolean());
      }
      if (ordinary_params) {
        ModuleDeclarations::TemplateParameter dummy;
        dummy.name = vname;
        dummy.value_type = "int";
        cur_visible.push_back(std::move(dummy));
        node->right = self(self, part.at("body"), depth + 1, true, can_break,
                           can_continue, false);
        cur_visible.pop_back();
      } else {
        ++cur_mp;
        node->right = self(self, part.at("body"), depth + 1, true, can_break,
                           can_continue, false);
        --cur_mp;
      }
    } else if (kind == "void-empty") {
      require(in_if);
      node->op = "void_empty";
    } else if (kind == "void-return") {
      require(in_if);
      node->op = "void_return";
    } else if (kind == "break") {
      require(in_if && can_break);
      node->op = "break";
    } else if (kind == "continue") {
      require(in_if && can_continue);
      node->op = "continue";
    } else if (kind == "while") {
      require(in_if);
      node->op = "while";
      node->left = self(self, part.at("condition"), depth + 1, false, can_break,
                        can_continue, false);
      node->right =
          self(self, part.at("body"), depth + 1, true, true, true, false);
    } else if (kind == "do-while") {
      require(in_if);
      node->op = "do_while";
      node->left = self(self, part.at("condition"), depth + 1, false, can_break,
                        can_continue, false);
      node->right =
          self(self, part.at("body"), depth + 1, true, true, true, false);
    } else if (kind == "switch") {
      require(in_if);
      node->op = "switch";
      node->left = self(self, part.at("condition"), depth + 1, false, can_break,
                        can_continue, false);
      node->right = self(self, part.at("body"), depth + 1, true, true,
                         can_continue, true);
    } else if (kind == "case") {
      require(in_if && in_switch);
      node->op = "case";
      node->left =
          self(self, part.at("value"), depth + 1, false, false, false, false);
      if (!part.get("body").null())
        node->right = self(self, part.at("body"), depth + 1, true, true,
                           can_continue, false);
    } else if (kind == "default") {
      require(in_if && in_switch);
      node->op = "default";
      if (!part.get("body").null())
        node->right = self(self, part.at("body"), depth + 1, true, true,
                           can_continue, false);
    } else if (kind == "range-for") {
      require(in_if);
      bool has_name = !part.get("name").null();
      bool has_names = !part.get("names").null();
      require(has_name != has_names);
      if (!part.get("const").null())
        node->let_const = part.at("const").boolean();
      if (!part.get("decl").null()) {
        auto &dk = part.at("decl").str();
        require(dk == "lvalue" || dk == "rvalue");
        node->let_decl = dk == "lvalue" ? K::Ref : K::RRef;
      }
      node->op = "range_for";
      if (has_names) {
        require(!read_binding_type());
        auto &narr = part.at("names").array();
        require(!narr.empty());
        FileSet seen_bind;
        vector<string> bnames;
        bnames.reserve(narr.size());
        for (auto &nval : narr) {
          auto &vname = nval.str();
          require(!vname.empty() && !vname.contains("::") && !keyword(vname));
          if (vname != "_")
            require(seen_bind.insert(vname).second);
          bnames.push_back(vname);
        }
        node->left = self(self, part.at("range"), depth + 1, false, can_break,
                          can_continue, false);
        if (ordinary_params) {
          for (auto &bn : bnames) {
            ModuleDeclarations::TemplateParameter dummy;
            dummy.name = bn;
            dummy.value_type = "int";
            cur_visible.push_back(std::move(dummy));
          }
          node->right =
              self(self, part.at("body"), depth + 1, true, true, true, false);
          for (size_t i = 0; i < bnames.size(); ++i)
            cur_visible.pop_back();
        } else {
          cur_mp += bnames.size();
          node->right =
              self(self, part.at("body"), depth + 1, true, true, true, false);
          cur_mp -= bnames.size();
        }
        node->bind_names = std::move(bnames);
      } else {
        auto &vname = part.at("name").str();
        require(!vname.empty() && !vname.contains("::") && !keyword(vname));
        read_binding_type();
        node->field_name = vname;
        node->left = self(self, part.at("range"), depth + 1, false, can_break,
                          can_continue, false);
        if (ordinary_params) {
          ModuleDeclarations::TemplateParameter dummy;
          dummy.name = vname;
          dummy.value_type = "int";
          cur_visible.push_back(std::move(dummy));
          node->right =
              self(self, part.at("body"), depth + 1, true, true, true, false);
          cur_visible.pop_back();
        } else {
          ++cur_mp;
          node->right =
              self(self, part.at("body"), depth + 1, true, true, true, false);
          --cur_mp;
        }
      }
    } else if (kind == "for") {
      require(in_if);
      node->op = "for";
      if (!part.get("condition").null())
        node->left = self(self, part.at("condition"), depth + 1, false,
                          can_break, can_continue, false);
      if (!part.get("step").null())
        node->right = self(self, part.at("step"), depth + 1, false, can_break,
                           can_continue, false);
      node->third =
          self(self, part.at("body"), depth + 1, true, true, true, false);
    } else if (kind == "this") {
      require(allow_this);
      node->op = "this";
    } else if (kind == "void-stmt") {
      require(in_if);
      node->op = "void_stmt";
      node->left = self(self, part.at("value"), depth + 1, false, can_break,
                        can_continue, false);
    } else if (kind == "seq") {
      require(in_if);
      node->op = "seq";
      node->left = self(self, part.at("first"), depth + 1, true, can_break,
                        can_continue, in_switch);
      node->right = self(self, part.at("next"), depth + 1, true, can_break,
                         can_continue, in_switch);
    } else if (kind == "assign") {
      require(allow_if);
      node->op = part.at("operator").str();
      require(DependentValue::assign_op(node->op));
      node->left = self(self, part.at("left"), depth + 1, false, can_break,
                        can_continue, false);
      node->right = self(self, part.at("right"), depth + 1, false, can_break,
                         can_continue, false);
    } else if (kind == "update") {
      require(allow_if);
      node->op = part.at("operator").str();
      require(DependentValue::update_op(node->op));
      node->left = self(self, part.at("operand"), depth + 1, false, can_break,
                        can_continue, false);
    } else if (kind == "if" || kind == "if-constexpr") {
      require(in_if);
      node->op = kind == "if-constexpr" ? "if_constexpr" : "if";
      node->left = self(self, part.at("condition"), depth + 1, false, can_break,
                        can_continue, false);
      node->right = self(self, part.at("then"), depth + 1, true, can_break,
                         can_continue, false);
      if (!part.get("else").null())
        node->third = self(self, part.at("else"), depth + 1, true, can_break,
                           can_continue, false);
    } else if (kind == "if-consteval" || kind == "if-not-consteval") {
      require(in_if);
      node->op =
          kind == "if-not-consteval" ? "if_not_consteval" : "if_consteval";
      node->right = self(self, part.at("then"), depth + 1, true, can_break,
                         can_continue, false);
      if (!part.get("else").null())
        node->third = self(self, part.at("else"), depth + 1, true, can_break,
                           can_continue, false);
    } else if (kind == "conditional") {
      node->op = "?:";
      node->left = self(self, part.at("condition"), depth + 1);
      node->right = self(self, part.at("then"), depth + 1);
      node->third = self(self, part.at("else"), depth + 1);
    } else {
      require(kind == "binary" || kind == "unary");
      node->op = part.at("operator").str();
      require(DependentValue::operation(node->op, kind == "unary"));
      node->left = self(self, part.at("left"), depth + 1);
      if (kind == "binary")
        node->right = self(self, part.at("right"), depth + 1);
    }
    if (!part.get("parenthesized").null())
      node->parenthesized = part.at("parenthesized").boolean();
    return node;
  };
  return read(read, row, 0, allow_if);
}

Pattern PatternReader::pattern(const Json &row, const Parameters &visible,
                               unsigned depth, bool allow_self,
                               bool allow_placeholder) const {
  require(depth < 96);
  Pattern result{site(row),
                 {row.at("const").boolean(), row.at("volatile").boolean()}};
  if (!row.get("unaligned").null())
    result.cv.unaligned = row.at("unaligned").boolean();
  auto &kind = row.at("kind").str();
  if (kind == "auto" || kind == "decltype(auto)") {
    require(allow_placeholder && row.get("members").null() &&
            row.get("index").null() && row.get("name").null() &&
            row.get("arguments").null() && row.get("type").null() &&
            row.get("expression").null() && row.get("pack_index").null());
    result.placeholder =
        kind == "auto" ? DeducedType::Auto : DeducedType::DecltypeAuto;
  } else if (kind == "self") {
    require(allow_self && row.get("index").null() && row.get("name").null() &&
            row.get("arguments").null() && row.get("type").null() &&
            row.get("expression").null() && row.get("pack_index").null());
    result.self_type = true;
  } else if (kind == "template-param") {
    auto index = row.at("index").integer();
    require(index >= 0 && size_t(index) < visible.size() &&
            visible[size_t(index)].template_kind == TemplateKind::Type);
    result.ttp_param = size_t(index);
    auto &args = row.at("arguments").array();
    const auto &head = visible[size_t(index)].template_params;
    require(!head.empty());
    require(head.back().is_pack || args.size() <= head.size());
    for (size_t i = args.size(); i < head.size(); ++i)
      require(head[i].is_pack || head[i].has_default());
    for (size_t i = 0; i < args.size(); ++i) {
      auto &arg = args[i];
      bool is_value = arg.at("kind").str() == "value";
      const auto &slot = head[std::min(i, head.size() - 1)];
      bool expand = !arg.get("expand").null() && arg.at("expand").boolean();
      require(!expand || (head.back().is_pack && i >= head.size() - 1));
      auto &packs = result.argument_expansions.emplace_back();
      auto reader = *this;
      if (expand)
        reader.expansion = &packs;
      if (slot.template_kind) {
        if (auto category = argument_kind(arg)) {
          require(!expand && category == slot.template_kind);
          result.arguments.emplace_back().template_argument =
              template_reference(arg, visible, *category);
          continue;
        }
        require(!expand && arg.at("kind").str() == "parameter" &&
                !arg.at("const").boolean() && !arg.at("volatile").boolean() &&
                arg.get("unaligned").null() &&
                arg.at("layers").array().empty() && arg.get("members").null());
        auto source = arg.at("index").integer();
        require(source >= 0 && size_t(source) < visible.size() &&
                !visible[size_t(source)].is_pack &&
                visible[size_t(source)].template_kind == slot.template_kind);
        auto &ref = result.arguments.emplace_back();
        ref.location = site(arg);
        ref.parameter = size_t(source);
        continue;
      }
      require(is_value != slot.is_type());
      if (is_value)
        result.arguments.emplace_back().value =
            reader.operand(arg.at("expression"), visible);
      else
        result.arguments.push_back(
            reader.pattern(arg, visible, depth + 1, class_context));
      require(!expand || !packs.empty());
    }
  } else if (kind == "decltype") {
    result.decltype_expr = operand(row.at("expression"), visible);
  } else if (kind == "pack-index") {
    auto index = row.at("index").integer();
    require(index >= 0 && size_t(index) < visible.size() &&
            visible[size_t(index)].is_type() && visible[size_t(index)].is_pack);
    result.parameter = size_t(index);
    result.pack_index = operand(row.at("pack_index"), visible);
  } else if (kind == "parameter") {
    auto index = row.at("index").integer();
    require(index >= 0 && size_t(index) < visible.size() &&
            visible[index].is_type() &&
            (!visible[index].is_pack || record_pack(size_t(index))));
    result.parameter = size_t(index);
  } else if (kind == "type")
    result.fixed = type(row.at("type"));
  else {
    require(kind == "alias" || kind == "class");
    result.class_application = kind == "class";
    result.application = row.at("name").str();
    require(!result.application.empty());
    for (auto &arg : row.at("arguments").array()) {
      bool expand = !arg.get("expand").null() && arg.at("expand").boolean();
      auto &packs = result.argument_expansions.emplace_back();
      auto reader = *this;
      if (expand)
        reader.expansion = &packs;
      if (auto category = argument_kind(arg)) {
        require(arg.get("expand").null());
        result.arguments.emplace_back().template_argument =
            template_reference(arg, visible, *category);
      } else if (arg.at("kind").str() == "value")
        result.arguments.emplace_back().value =
            reader.operand(arg.at("expression"), visible);
      else
        result.arguments.push_back(
            reader.pattern(arg, visible, depth + 1, class_context));
      require(!expand || !packs.empty());
    }
  }
  if (!row.get("members").null()) {
    require(!result.fixed);
    auto &members = row.at("members").array();
    require(!members.empty() && members.size() <= 16);
    for (auto &m : members) {
      auto &mname = m.str();
      identifier(mname, dialect);
      result.member_path.push_back(mname);
    }
  }
  auto &layers = row.at("layers").array();
  require(layers.size() <= ModuleDeclarations::max_layers);
  for (auto &layer : layers) {
    DependentType::Cv cv{layer.at("const").boolean(),
                         layer.at("volatile").boolean()};
    if (!layer.get("unaligned").null())
      cv.unaligned = layer.at("unaligned").boolean();
    auto &bound = layer.get("bound");
    if (layer.at("kind").str() == "array") {
      require(cv == DependentType::Cv{});
      require(!bound.null() || &layer == &layers.back());
      result.layers.push_back(
          {K::Array, site(layer), cv,
           bound.null() ? nullptr : operand(bound, visible)});
    } else {
      require(bound.null());
      auto op = layer_kind(layer);
      require(op == K::Ptr ||
              (&layer == &layers.back() && cv == DependentType::Cv{}));
      result.layers.push_back({op, site(layer), cv});
    }
  }
  return result;
}

Pattern PatternReader::return_type(const Json &row, const Parameters &visible,
                                   const Loc &loc, bool allow_self,
                                   bool conversion) const {
  if (!row.get("deduced_result").null()) {
    require(row.get("result").null() && !conversion);
    auto &kind = row.at("deduced_result").str();
    require(kind == "auto" || kind == "decltype(auto)");
    Pattern type{loc};
    type.placeholder =
        kind == "auto" ? DeducedType::Auto : DeducedType::DecltypeAuto;
    return type;
  }
  auto type = pattern(row.at("result"), visible, 0, allow_self, !conversion);
  // A structured placeholder carries a declarator. Keep one canonical
  // spelling of bare auto and decltype(auto) in existing images.
  if (type.deduced())
    require(type.placeholder == DeducedType::Auto && !type.plain_auto() &&
            (type.layers.empty() || type.layers.back().kind != K::Array));
  return type;
}

Pattern PatternReader::constant_type(const Json &row, const Parameters &visible,
                                     const Loc &loc) const {
  if (!row.get("deduced").null() && row.at("deduced").boolean()) {
    // The original shorthand represents exactly an unqualified auto.
    require(row.get("type").null());
    Pattern type{loc};
    type.placeholder = DeducedType::Auto;
    return type;
  }
  auto type = pattern(row.at("type"), visible, 0, class_context, true);
  if (type.placeholder == DeducedType::DecltypeAuto)
    require(type.cv == DependentType::Cv{} && type.layers.empty());
  for (auto &layer : type.layers)
    require(type.deduced() ? layer.kind != K::Array
                           : layer.kind != K::Ref && layer.kind != K::RRef);
  return type;
}

Access read_access(const Json &row) {
  if (row.get("access").null())
    return Access::Public;
  auto &s = row.at("access").str();
  require(s == "public" || s == "protected" || s == "private");
  return s == "private"     ? Access::Private
         : s == "protected" ? Access::Protected
                            : Access::Public;
}

// Check spelling only. In particular, no qualified name may inject
// a source fragment or escape the provider's namespace.
void identifier(const string &id, const Dialect &dialect, bool function) {
  require(!id.empty() && !keyword(id));
  try {
    if (function && (id == "operator()" || id == "operator[]"))
      return;
    if (function && id.starts_with("operator\"\"")) {
      auto suffix = id.substr(10);
      require(!suffix.empty() && !keyword(suffix));
      auto words = lex(suffix, {}, dialect);
      require(words.size() == 2 && words.back().kind == Kind::Newline &&
              words.front().id() && words.front().text == suffix);
      return;
    }
    auto words = lex(id, {}, dialect);
    // The lexer terminates a source file with a newline.
    // The parser joins an operator-function-id into one linker spelling.
    if (function && words.size() == 3 && words[0].is("operator") &&
        words[1].kind == Kind::Punct && words[2].kind == Kind::Newline &&
        words[1].text != "::" && id == "operator" + words[1].text)
      return;
    require(words.size() == 2 && words.back().kind == Kind::Newline &&
            words.front().id() && words.front().text == id);
  } catch (const Error &) {
    throw std::runtime_error("invalid identifier in module declaration");
  }
}
} // namespace
Json DependentValue::type_image(const TypePattern &use) {
  return Json{{"kind", "type-pattern"}, {"pattern", describe(use->image)}};
}

// A template name and an application of that template both have a
// type pattern. Only the former satisfies a template template parameter.
bool ModuleDeclarations::matches_template_argument(
    const DependentValue::TemplateOperand &arg, bool type,
    std::optional<TemplateKind> kind) {
  if (!arg.concept_ref.empty())
    return kind == TemplateKind::Concept;
  if (arg.pattern && arg.pattern->image.template_argument)
    return kind == TemplateKind::Type;
  return !kind && type == (!arg.expression || arg.is_decltype);
}

Json DependentValue::TemplateOperand::json() const {
  if (concept_ref.parameter) {
    Json result{{"kind", "concept"},
                {"parameter", int64_t(*concept_ref.parameter)}};
    if (!expansion.empty())
      result["expand"] = true;
    return result;
  }
  if (!concept_ref.name.empty())
    return Json{{"kind", "concept"}, {"name", concept_ref.name}};
  Json argument;
  if (pattern)
    argument = type_image(pattern);
  else if (type) {
    if (type->is_const || type->ref_or_ptr != K::Void ||
        !type->member_path.empty())
      argument = Json{{"kind", "type"}, {"type", type->json()}};
    else
      argument = type->json();
  } else
    argument = Json{{"kind", is_decltype ? "decltype" : "value"},
                    {"expression", expression->json()}};
  if (!expansion.empty())
    return Json{{"kind", "pack-expansion"}, {"pattern", std::move(argument)}};
  return argument;
}

Json ModuleDeclarations::json() const {
  Json::Array dependencies, namespaces, aggregates, types, declarations;
  for (auto &edge : imports)
    dependencies.emplace_back(Json{{"name", edge.name},
                                   {"location", site(edge.location)},
                                   {"reexport", edge.reexport}});
  for (auto &[name, space] : spaces) {
    Json item{{"name", name},
              {"location", site(space.location)},
              {"exported", space.exported},
              {"imported", space.imported}};
    if (space.is_inline)
      item["inline"] = true;
    namespaces.push_back(std::move(item));
  }
  Json::Array ns_aliases;
  for (auto &[name, alias] : namespace_aliases)
    ns_aliases.emplace_back(Json{{"name", name},
                                 {"location", site(alias.location)},
                                 {"target", alias.target},
                                 {"exported", alias.exported}});
  auto describe_record = [&](const Aggregate &r, const string &name) -> Json {
    Json::Array bases, fields, methods;
    for (auto &b : r.bases) {
      Json brow{{"type", describe(b.type)}, {"location", site(b.location)}};
      if (b.access != Access::Public)
        brow["access"] = access_name(b.access);
      if (b.is_virtual)
        brow["virtual"] = true;
      bases.push_back(std::move(brow));
    }
    for (auto &f : r.fields) {
      if (f.is_anonymous_union) {
        Json::Array ufields;
        for (auto &uf : f.union_fields) {
          Json urow{{"name", uf.name},
                    {"location", site(uf.location)},
                    {"type", describe(uf.type)},
                    {"alignment", uf.alignment},
                    {"width", uf.width},
                    {"mutable", uf.mutable_field},
                    {"no_unique_address", uf.no_unique_address}};
          if (uf.packing)
            urow["packing"] = int(uf.packing);
          if (uf.explicitly_aligned)
            urow["explicitly_aligned"] = true;
          if (uf.access != Access::Public)
            urow["access"] = access_name(uf.access);
          if (uf.has_initializer)
            urow["initializer"] = hex_bytes(uf.initializer);
          ufields.push_back(std::move(urow));
        }
        Json row{{"name", f.name},
                 {"location", site(f.location)},
                 {"anonymous_union", true},
                 {"union_name", f.union_name},
                 {"fields", std::move(ufields)}};
        if (f.packing)
          row["packing"] = int(f.packing);
        if (f.access != Access::Public)
          row["access"] = access_name(f.access);
        fields.push_back(std::move(row));
        continue;
      }
      Json row{{"name", f.name},
               {"location", site(f.location)},
               {"type", describe(f.type)},
               {"alignment", f.alignment},
               {"width", f.width},
               {"mutable", f.mutable_field},
               {"no_unique_address", f.no_unique_address}};
      if (f.packing)
        row["packing"] = int(f.packing);
      if (f.explicitly_aligned)
        row["explicitly_aligned"] = true;
      if (f.access != Access::Public)
        row["access"] = access_name(f.access);
      if (f.expression)
        row["expression"] = f.expression->json();
      else if (f.has_initializer)
        row["initializer"] = hex_bytes(f.initializer);
      fields.push_back(std::move(row));
    }
    for (auto &m : r.methods) {
      Json::Array params, inits;
      for (auto &p : m.parameters) {
        Json prows{{"name", p.name},
                   {"location", site(p.location)},
                   {"type", describe(p.type)}};
        if (p.is_object_param)
          prows["object"] = true;
        if (p.default_expr)
          prows["default_expression"] = p.default_expr->json();
        else if (p.has_default)
          prows["default_initializer"] = hex_bytes(p.default_bytes);
        params.push_back(std::move(prows));
      }
      for (auto &in : m.initializers)
        inits.emplace_back(Json{{"target", in.target},
                                {"base", in.is_base},
                                {"expression", in.expression->json()}});
      Json mrow{{"name", m.name},
                {"location", site(m.location)},
                {"result", describe(m.result)},
                {"parameters", std::move(params)},
                {"ctor", m.is_ctor},
                {"dtor", m.is_dtor},
                {"static", m.is_static},
                {"const", m.is_const},
                {"volatile", m.is_volatile},
                {"constexpr", m.is_constexpr},
                {"defaulted", m.is_defaulted},
                {"explicit", m.is_explicit},
                {"variadic", m.variadic},
                {"noexcept", m.no_throw},
                {"explicit_noexcept", m.explicit_noexcept},
                {"noreturn", m.no_return}};
      if (m.vector_call)
        mrow["vectorcall"] = true;
      if (m.provided_definition)
        mrow["provided_definition"] = true;
      if (m.dll_import)
        mrow["dllimport"] = true;
      if (m.access != Access::Public)
        mrow["access"] = access_name(m.access);
      if (m.is_virtual)
        mrow["virtual"] = true;
      if (m.is_override)
        mrow["override"] = true;
      if (m.is_final)
        mrow["final"] = true;
      if (m.is_pure)
        mrow["pure"] = true;
      if (m.is_deleted)
        mrow["deleted"] = true;
      if (!m.deletion_message.empty())
        mrow["deletion_message"] = m.deletion_message;
      if (m.is_conversion)
        mrow["conversion"] = true;
      if (m.ref_qualifier != K::Void)
        mrow["ref"] = m.ref_qualifier == K::RRef ? "rvalue" : "lvalue";
      if (m.is_consteval)
        mrow["consteval"] = true;
      if (m.is_inline)
        mrow["inline"] = true;
      if (!m.ordering.empty())
        mrow["ordering"] = m.ordering;
      if (!inits.empty())
        mrow["initializers"] = std::move(inits);
      if (m.return_expr)
        mrow["return_expr"] = m.return_expr->json();
      methods.push_back(std::move(mrow));
    }
    Json rec{{"name", name},
             {"location", site(r.location)},
             {"exported", r.exported},
             {"complete", r.complete},
             {"key", r.is_class   ? "class"
                     : r.is_union ? "union"
                                  : "struct"},
             {"alignment", r.alignment},
             {"final", r.is_final},
             {"fields", std::move(fields)}};
    if (!r.uuid.empty())
      rec["uuid"] = r.uuid;
    if (r.intrin_type)
      rec["intrin_type"] = true;
    if (r.novtable)
      rec["novtable"] = true;
    if (r.packing)
      rec["packing"] = int(r.packing);
    if (r.end_packing)
      rec["end_packing"] = int(r.end_packing);
    Json::Array nested_aliases, static_fields;
    for (auto &a : r.nested_aliases) {
      Json arow{{"name", a.name},
                {"location", site(a.location)},
                {"target", describe(a.target)}};
      if (a.access != Access::Public)
        arow["access"] = access_name(a.access);
      if (a.from_using)
        arow["from_using"] = true;
      nested_aliases.push_back(std::move(arow));
    }
    for (auto &sf : r.static_fields) {
      Json srow{{"name", sf.name},
                {"location", site(sf.location)},
                {"type", describe(sf.type)},
                {"alignment", sf.alignment},
                {"defined", sf.defined},
                {"constexpr", sf.constant},
                {"inline", sf.inline_storage},
                {"thread_local", sf.thread_storage}};
      if (sf.dll_import)
        srow["dllimport"] = true;
      if (sf.access != Access::Public)
        srow["access"] = access_name(sf.access);
      if (!sf.value.empty())
        srow["value"] = hex_bytes(sf.value);
      if (!sf.addresses.empty())
        srow["addresses"] = describe_addresses(sf.addresses);
      static_fields.push_back(std::move(srow));
    }
    if (!bases.empty())
      rec["bases"] = std::move(bases);
    if (!methods.empty())
      rec["methods"] = std::move(methods);
    if (!nested_aliases.empty())
      rec["aliases"] = std::move(nested_aliases);
    if (!static_fields.empty())
      rec["static_fields"] = std::move(static_fields);
    if (!r.friend_classes.empty()) {
      Json::Array fcs;
      for (auto &fc : r.friend_classes)
        fcs.emplace_back(fc);
      rec["friend_classes"] = std::move(fcs);
    }
    if (!r.friend_functions.empty()) {
      Json::Array ffs;
      for (auto &ff : r.friend_functions) {
        Json::Array params;
        for (auto &p : ff.parameters)
          params.push_back(describe(p));
        ffs.emplace_back(Json{{"name", ff.name},
                              {"parameters", std::move(params)},
                              {"variadic", ff.variadic}});
        if (ff.vector_call)
          ffs.back()["vectorcall"] = true;
      }
      rec["friend_functions"] = std::move(ffs);
    }
    if (!r.member_usings.empty()) {
      Json::Array mus;
      for (auto &mu : r.member_usings)
        mus.emplace_back(Json{{"name", mu.name},
                              {"declaring", mu.declaring},
                              {"access", access_name(mu.access)}});
      rec["member_usings"] = std::move(mus);
    }
    if (!r.using_enums.empty()) {
      Json::Array ues;
      for (auto &ue : r.using_enums) {
        Json urow{{"enum", ue.enum_name}, {"location", site(ue.location)}};
        if (ue.access != Access::Public)
          urow["access"] = access_name(ue.access);
        ues.push_back(std::move(urow));
      }
      rec["using_enums"] = std::move(ues);
    }
    if (!r.inherited_bases.empty()) {
      Json::Array ibs;
      for (auto &ib : r.inherited_bases)
        ibs.emplace_back(ib);
      rec["inherited_bases"] = std::move(ibs);
    }
    if (!r.enclosing_record.empty()) {
      rec["enclosing"] = r.enclosing_record;
      if (r.access != Access::Public)
        rec["access"] = access_name(r.access);
    }
    return rec;
  };
  for (auto &[name, r] : records)
    aggregates.push_back(describe_record(r, name));
  Json::Array spec_list;
  for (auto &spec : specializations)
    spec_list.emplace_back(
        Json{{"primary", spec.primary},
             {"location", site(spec.location)},
             {"arguments", describe_arguments(spec.arguments)},
             {"body", describe_record(spec.body, "")}});
  for (auto &[name, alias] : aliases)
    types.emplace_back(Json{{"name", name},
                            {"location", site(alias.location)},
                            {"target", describe(alias.target)},
                            {"exported", alias.exported}});
  Json::Array variables;
  for (auto &[name, v] : objects) {
    Json row{{"name", name},
             {"location", site(v.location)},
             {"type", describe(v.type)},
             {"alignment", v.alignment},
             {"exported", v.exported},
             {"defined", v.defined},
             {"constexpr", v.constant},
             {"inline", v.inline_storage},
             {"thread_local", v.thread_storage}};
    if (v.c_link)
      row["c_link"] = true;
    if (v.dll_import)
      row["dllimport"] = true;
    if (!v.value.empty())
      row["value"] = hex_bytes(v.value);
    if (!v.addresses.empty())
      row["addresses"] = describe_addresses(v.addresses);
    variables.push_back(std::move(row));
  }
  Json::Array var_spec_list;
  for (auto &vs : var_specializations) {
    auto &v = vs.value;
    Json vrow{
        {"location", site(v.location)}, {"type", describe(v.type)},
        {"alignment", v.alignment},     {"constexpr", v.constant},
        {"inline", v.inline_storage},   {"thread_local", v.thread_storage}};
    if (!v.value.empty())
      vrow["value"] = hex_bytes(v.value);
    if (!v.addresses.empty())
      vrow["addresses"] = describe_addresses(v.addresses);
    var_spec_list.emplace_back(
        Json{{"primary", vs.primary},
             {"location", site(vs.location)},
             {"arguments", describe_arguments(vs.arguments)},
             {"value", std::move(vrow)}});
  }
  auto parameters = [&](const vector<Parameter> &items) {
    Json::Array params;
    for (auto &p : items) {
      Json prow{{"name", p.name},
                {"location", site(p.location)},
                {"type", describe(p.type)}};
      if (p.default_expr)
        prow["default_expression"] = p.default_expr->json();
      else if (p.has_default)
        prow["default_initializer"] = hex_bytes(p.default_bytes);
      params.push_back(std::move(prow));
    }
    return params;
  };
  for (auto &f : functions) {
    auto params = parameters(f.parameters);
    Json frow{{"name", f.name},
              {"location", site(f.location)},
              {"result", describe(f.result)},
              {"parameters", std::move(params)},
              {"exported", f.exported},
              {"defined", f.defined},
              {"variadic", f.variadic},
              {"noexcept", f.no_throw},
              {"explicit_noexcept", f.explicit_noexcept},
              {"noreturn", f.no_return}};
    if (f.vector_call)
      frow["vectorcall"] = true;
    if (f.order)
      frow["order"] = f.order;
    if (f.c_link)
      frow["c_link"] = true;
    if (f.dll_import)
      frow["dllimport"] = true;
    if (f.is_deleted)
      frow["deleted"] = true;
    if (!f.deletion_message.empty())
      frow["deletion_message"] = f.deletion_message;
    if (f.is_defaulted)
      frow["defaulted"] = true;
    if (f.is_constexpr)
      frow["constexpr"] = true;
    if (f.is_consteval)
      frow["consteval"] = true;
    if (f.is_inline)
      frow["inline"] = true;
    if (!f.ordering.empty())
      frow["ordering"] = f.ordering;
    if (f.return_expr)
      frow["return_expr"] = f.return_expr->json();
    if (!f.hidden_in.empty()) {
      Json::Array hidden;
      for (auto &h : f.hidden_in)
        hidden.emplace_back(h);
      frow["hidden_in"] = std::move(hidden);
    }
    declarations.push_back(std::move(frow));
  }
  Json::Array patterns;
  for (auto &def : templates) {
    Json row{{"name", def.name},
             {"location", site(def.location)},
             {"declaration", site(def.declaration)},
             {"exported", def.exported},
             {"parameters", template_parameters(def.parameters)}};
    if (def.order) {
      row["order"] = def.order;
      if (def.definition_order != def.order)
        row["definition_order"] = def.definition_order;
    }
    if (def.constraint)
      row["constraint"] = def.constraint->json();
    if (def.is_partial) {
      row["partial"] = true;
      Json::Array pargs;
      for (auto &arg : def.partial_arguments)
        if (arg.value)
          pargs.emplace_back(
              Json{{"kind", "value"}, {"expression", arg.value->json()}});
        else
          pargs.push_back(describe(arg));
      row["partial_arguments"] = std::move(pargs);
    }
    if (def.forward && def.record) {
      row["forward"] = def.record->is_union   ? "union"
                       : def.record->is_class ? "class"
                                              : "struct";
    } else if (def.record) {
      auto write_class = [&](auto &&self_wc, const ClassTemplate &r) -> Json {
        Json::Array fields;
        for (auto &f : r.fields) {
          Json item{{"name", f.name},
                    {"location", site(f.location)},
                    {"mutable", f.mutable_field},
                    {"type", describe(f.type)}};
          if (f.access != Access::Public)
            item["access"] = access_name(f.access);
          if (f.no_unique_address)
            item["no_unique_address"] = true;
          if (f.bit_width)
            item["bit_width"] = f.bit_width->json();
          if (f.packing)
            item["packing"] = int(f.packing);
          if (f.alignment_expr)
            item["alignment"] = f.alignment_expr->json();
          if (f.default_value) {
            auto init = f.default_value->member_initializer();
            init["location"] = site(f.init_location);
            item["initializer"] = std::move(init);
          }
          fields.push_back(std::move(item));
        }
        Json rec{{"key", r.is_union   ? "union"
                         : r.is_class ? "class"
                                      : "struct"},
                 {"final", r.is_final},
                 {"fields", std::move(fields)}};
        if (r.packing)
          rec["packing"] = int(r.packing);
        if (r.end_packing)
          rec["end_packing"] = int(r.end_packing);
        if (!r.bases.empty()) {
          Json::Array bases;
          for (auto &b : r.bases) {
            Json brow{{"type", describe(b.type)},
                      {"location", site(b.location)}};
            if (b.access != Access::Public)
              brow["access"] = access_name(b.access);
            if (b.is_virtual)
              brow["virtual"] = true;
            bases.push_back(std::move(brow));
          }
          rec["bases"] = std::move(bases);
        }
        if (!r.nested_enums.empty()) {
          Json::Array nes;
          for (auto &ne : r.nested_enums) {
            Json::Array items;
            for (auto &e : ne.enumerators) {
              Json erow{{"name", e.name}, {"location", site(e.location)}};
              if (e.value)
                erow["value"] = e.value->json();
              items.push_back(std::move(erow));
            }
            Json nrow{{"name", ne.name},
                      {"location", site(ne.location)},
                      {"scoped", ne.scoped},
                      {"fixed_base", ne.fixed_base},
                      {"underlying", ne.underlying},
                      {"enumerators", std::move(items)}};
            if (ne.access != Access::Public)
              nrow["access"] = access_name(ne.access);
            nes.push_back(std::move(nrow));
          }
          rec["nested_enums"] = std::move(nes);
        }
        if (!r.aliases.empty()) {
          Json::Array aliases;
          for (auto &a : r.aliases) {
            Json arow{{"name", a.name},
                      {"location", site(a.location)},
                      {"type", describe(a.type)}};
            if (a.access != Access::Public)
              arow["access"] = access_name(a.access);
            if (a.statics_before)
              arow["after_statics"] = int64_t(a.statics_before);
            aliases.push_back(std::move(arow));
          }
          rec["aliases"] = std::move(aliases);
        }
        if (!r.statics.empty()) {
          Json::Array statics;
          for (auto &s : r.statics) {
            Json srow{{"name", s.name},
                      {"location", site(s.location)},
                      {"value", s.value->json()}};
            if (s.type.plain_auto())
              srow["deduced"] = true;
            else
              srow["type"] = describe(s.type);
            if (s.shared_auto)
              srow["shared_auto"] = true;
            if (s.access != Access::Public)
              srow["access"] = access_name(s.access);
            statics.push_back(std::move(srow));
          }
          rec["statics"] = std::move(statics);
        }
        if (!r.static_asserts.empty()) {
          Json::Array sas;
          for (auto &sa : r.static_asserts) {
            Json sarow{{"location", site(sa.location)},
                       {"condition", sa.condition->json()}};
            if (!sa.message.empty())
              sarow["message"] = sa.message;
            sas.push_back(std::move(sarow));
          }
          rec["static_asserts"] = std::move(sas);
        }
        if (!r.using_enums.empty()) {
          Json::Array ues;
          for (auto &ue : r.using_enums) {
            Json urow{{"enum", ue.enum_name}, {"location", site(ue.location)}};
            if (ue.access != Access::Public)
              urow["access"] = access_name(ue.access);
            ues.push_back(std::move(urow));
          }
          rec["using_enums"] = std::move(ues);
        }
        if (!r.member_usings.empty()) {
          Json::Array mus;
          for (auto &mu : r.member_usings) {
            Json mrow{{"base", describe(mu.base)},
                      {"name", mu.name},
                      {"location", site(mu.location)}};
            if (mu.kind == MemberUsingKind::Constructor)
              mrow["constructor"] = true;
            if (mu.kind == MemberUsingKind::Type)
              mrow["typename"] = true;
            if (mu.access != Access::Public)
              mrow["access"] = access_name(mu.access);
            mus.push_back(std::move(mrow));
          }
          rec["member_usings"] = std::move(mus);
        }
        if (!r.defaulted_eqs.empty()) {
          Json::Array eqs;
          for (auto &eq : r.defaulted_eqs) {
            Json eqrow{{"location", site(eq.location)},
                       {"friend", eq.is_friend},
                       {"by_value", eq.by_value},
                       {"noexcept", eq.is_noexcept}};
            if (eq.is_spaceship)
              eqrow["spaceship"] = true;
            if (!eq.ordering.empty())
              eqrow["ordering"] = eq.ordering;
            if (eq.noexcept_expr)
              eqrow["noexcept_expr"] = eq.noexcept_expr->json();
            if (eq.constraint_expr)
              eqrow["constraint_expr"] = eq.constraint_expr->json();
            if (eq.access != Access::Public)
              eqrow["access"] = access_name(eq.access);
            eqs.push_back(std::move(eqrow));
          }
          rec["defaulted_eqs"] = std::move(eqs);
        }
        if (!r.ctors.empty()) {
          Json::Array cs;
          for (auto &c : r.ctors) {
            Json::Array inits;
            for (auto &ci : c.inits) {
              Json::Array args;
              for (auto &a : ci.args)
                args.push_back(a->json());
              Json irow{{"location", site(ci.location)},
                        {"value_init", ci.value_init},
                        {"arguments", std::move(args)}};
              if (ci.delegating)
                irow["delegating"] = true;
              else if (ci.base_index)
                irow["base_index"] = int(*ci.base_index);
              else
                irow["target"] = ci.target;
              inits.push_back(std::move(irow));
            }
            Json crow{{"location", site(c.location)},
                      {"parameters", function_parameters(c.params)},
                      {"initializers", std::move(inits)},
                      {"explicit", c.is_explicit},
                      {"constexpr", c.is_constexpr},
                      {"consteval", c.is_consteval},
                      {"noexcept", c.is_noexcept},
                      {"defaulted", c.is_defaulted},
                      {"deleted", c.is_deleted},
                      {"copy", c.is_copy},
                      {"move", c.is_move}};
            if (c.body)
              crow["body"] = c.body->json();
            if (!c.deletion_message.empty())
              crow["deletion_message"] = c.deletion_message;
            if (c.explicit_expr)
              crow["explicit_expr"] = c.explicit_expr->json();
            if (c.noexcept_expr)
              crow["noexcept_expr"] = c.noexcept_expr->json();
            if (c.constraint_expr)
              crow["constraint_expr"] = c.constraint_expr->json();
            if (c.access != Access::Public)
              crow["access"] = access_name(c.access);
            cs.push_back(std::move(crow));
          }
          rec["constructors"] = std::move(cs);
        }
        if (!r.assigns.empty()) {
          Json::Array as;
          for (auto &a : r.assigns) {
            Json arow{
                {"location", site(a.location)}, {"move", a.is_move},
                {"constexpr", a.is_constexpr},  {"noexcept", a.is_noexcept},
                {"defaulted", a.is_defaulted},  {"deleted", a.is_deleted}};
            if (a.noexcept_expr)
              arow["noexcept_expr"] = a.noexcept_expr->json();
            if (!a.deletion_message.empty())
              arow["deletion_message"] = a.deletion_message;
            if (a.constraint_expr)
              arow["constraint_expr"] = a.constraint_expr->json();
            if (a.access != Access::Public)
              arow["access"] = access_name(a.access);
            as.push_back(std::move(arow));
          }
          rec["assignments"] = std::move(as);
        }
        if (!r.dtors.empty()) {
          Json::Array ds;
          for (auto &d : r.dtors) {
            Json drow{{"location", site(d.location)},
                      {"constexpr", d.is_constexpr},
                      {"noexcept", d.is_noexcept},
                      {"defaulted", d.is_defaulted},
                      {"deleted", d.is_deleted}};
            if (d.noexcept_expr)
              drow["noexcept_expr"] = d.noexcept_expr->json();
            if (d.constraint_expr)
              drow["constraint_expr"] = d.constraint_expr->json();
            if (d.body)
              drow["body"] = d.body->json();
            if (!d.deletion_message.empty())
              drow["deletion_message"] = d.deletion_message;
            if (d.access != Access::Public)
              drow["access"] = access_name(d.access);
            ds.push_back(std::move(drow));
          }
          rec["destructors"] = std::move(ds);
        }
        if (!r.methods.empty()) {
          Json::Array ms;
          for (auto &m : r.methods) {
            Json mrow{{"name", m.name},
                      {"location", site(m.location)},
                      {"parameters", function_parameters(m.params)},
                      {"static", m.is_static},
                      {"const", m.is_const},
                      {"constexpr", m.is_constexpr},
                      {"consteval", m.is_consteval},
                      {"noexcept", m.is_noexcept}};
            if (m.is_deleted)
              mrow["deleted"] = true;
            else
              mrow["return_expr"] = m.return_expr->json();
            if (!m.deletion_message.empty())
              mrow["deletion_message"] = m.deletion_message;
            if (!describe_deduced_result(mrow, m.result))
              mrow["result"] = describe(m.result);
            if (m.ref_qualifier != K::Void)
              mrow["ref"] = m.ref_qualifier == K::RRef ? "rvalue" : "lvalue";
            if (m.is_conversion)
              mrow["conversion"] = true;
            if (m.is_explicit)
              mrow["explicit"] = true;
            if (m.explicit_expr)
              mrow["explicit_expr"] = m.explicit_expr->json();
            if (m.noexcept_expr)
              mrow["noexcept_expr"] = m.noexcept_expr->json();
            if (m.constraint_expr)
              mrow["constraint_expr"] = m.constraint_expr->json();
            if (m.access != Access::Public)
              mrow["access"] = access_name(m.access);
            ms.push_back(std::move(mrow));
          }
          rec["methods"] = std::move(ms);
        }
        if (!r.member_templates.empty()) {
          Json::Array mts;
          for (auto &mt : r.member_templates) {
            Json mtrow{{"name", mt.name},
                       {"location", site(mt.location)},
                       {"template_parameters",
                        template_parameters(mt.template_params)},
                       {"parameters", function_parameters(mt.params)},
                       {"return_expr", mt.return_expr->json()},
                       {"static", mt.is_static},
                       {"const", mt.is_const},
                       {"constexpr", mt.is_constexpr},
                       {"consteval", mt.is_consteval},
                       {"noexcept", mt.is_noexcept}};
            if (!describe_deduced_result(mtrow, mt.result))
              mtrow["result"] = describe(mt.result);
            if (mt.ref_qualifier != K::Void)
              mtrow["ref"] = mt.ref_qualifier == K::RRef ? "rvalue" : "lvalue";
            if (mt.noexcept_expr)
              mtrow["noexcept_expr"] = mt.noexcept_expr->json();
            if (mt.constraint_expr)
              mtrow["constraint_expr"] = mt.constraint_expr->json();
            if (mt.access != Access::Public)
              mtrow["access"] = access_name(mt.access);
            mts.push_back(std::move(mtrow));
          }
          rec["member_templates"] = std::move(mts);
        }
        if (!r.nested_classes.empty()) {
          Json::Array ncs;
          for (auto &nc : r.nested_classes) {
            Json nrow{{"name", nc.name},
                      {"location", site(nc.location)},
                      {"record_location", site(nc.record_loc)},
                      {"record", self_wc(self_wc, *nc.body)}};
            if (nc.access != Access::Public)
              nrow["access"] = access_name(nc.access);
            ncs.push_back(std::move(nrow));
          }
          rec["nested_classes"] = std::move(ncs);
        }
        return rec;
      };
      row["record"] = write_class(write_class, *def.record);
    } else if (def.variable) {
      auto &vp = *def.variable;
      Json vrow{{"inline", vp.is_inline}, {"value", vp.value->json()}};
      if (vp.type.plain_auto())
        vrow["deduced"] = true;
      else
        vrow["type"] = describe(vp.type);
      row["variable"] = std::move(vrow);
    } else if (def.is_concept) {
      row["concept"] = true;
    } else if (def.function) {
      auto &ft = *def.function;
      Json frow{{"parameters", function_parameters(ft.params)},
                {"constexpr", ft.is_constexpr},
                {"consteval", ft.is_consteval},
                {"inline", ft.is_inline},
                {"noexcept", ft.is_noexcept}};
      if (def.forward)
        frow["declaration_only"] = true;
      else if (ft.is_deleted)
        frow["deleted"] = true;
      else
        frow["return_expr"] = ft.return_expr->json();
      if (!ft.deletion_message.empty())
        frow["deletion_message"] = ft.deletion_message;
      if (!describe_deduced_result(frow, ft.result))
        frow["result"] = describe(ft.result);
      if (ft.trailing_constraint)
        frow["trailing_constraint"] = ft.trailing_constraint->json();
      if (ft.noexcept_expr)
        frow["noexcept_expr"] = ft.noexcept_expr->json();
      row["function"] = std::move(frow);
    } else
      row["target"] = describe(*def.target);
    patterns.push_back(std::move(row));
  }
  Json::Array enum_list;
  for (auto &[name, entry] : enums) {
    Json::Array items;
    auto parsed_kind = DependentValue::integral_kind(entry.underlying);
    bool is_signed = parsed_kind && DependentValue::signed_kind(*parsed_kind);
    for (auto &e : entry.enumerators) {
      Json val;
      if (parsed_kind && *parsed_kind == K::Bool)
        val = e.bits != 0;
      else if (is_signed)
        val = to_string(int64_t(e.bits));
      else
        val = to_string(e.bits);
      items.emplace_back(Json{
          {"name", e.name}, {"location", site(e.location)}, {"value", val}});
    }
    Json erow{{"name", name},
              {"location", site(entry.location)},
              {"underlying", entry.underlying},
              {"exported", entry.exported},
              {"defined", entry.defined},
              {"scoped", entry.scoped},
              {"fixed_base", entry.fixed_base},
              {"enumerators", std::move(items)}};
    if (!entry.uuid.empty())
      erow["uuid"] = entry.uuid;
    if (!entry.enclosing_record.empty()) {
      erow["enclosing"] = entry.enclosing_record;
      if (entry.access != Access::Public)
        erow["access"] = access_name(entry.access);
    }
    enum_list.push_back(std::move(erow));
  }
  Json result{{"format", "cfcpp.declarations/1"},
              {"location", site(location)},
              {"imports", std::move(dependencies)},
              {"namespaces", std::move(namespaces)},
              {"records", std::move(aggregates)},
              {"aliases", std::move(types)},
              {"templates", std::move(patterns)},
              {"functions", std::move(declarations)}};
  if (!function_updates.empty()) {
    Json::Array changes;
    for (auto &f : function_updates)
      changes.emplace_back(
          Json{{"name", f.name},
               {"location", site(f.location)},
               {"declaration", site(f.declaration)},
               {"parameters", parameters(f.parameters)},
               {"inherited_defaults", int(f.inherited_defaults)},
               {"definition", f.definition},
               {"publish", f.publish}});
    result["partition_functions"] = std::move(changes);
  }
  if (!global_names.empty() || !global_overloads.empty()) {
    Json::Array names, overloads;
    for (auto &id : global_names)
      names.emplace_back(id);
    for (auto order : global_overloads)
      overloads.emplace_back(order);
    result["global_module"] =
        Json{{"names", std::move(names)}, {"overloads", std::move(overloads)}};
  }
  if (!ns_aliases.empty())
    result["namespace_aliases"] = std::move(ns_aliases);
  if (!enum_list.empty())
    result["enums"] = std::move(enum_list);
  if (!variables.empty())
    result["objects"] = std::move(variables);
  Json::Array using_dirs, using_enum_list, using_decl_list;
  for (auto &d : using_directives)
    using_dirs.emplace_back(Json{{"space", d.space},
                                 {"target", d.target},
                                 {"location", site(d.location)}});
  for (auto &ue : using_enums)
    using_enum_list.emplace_back(Json{{"space", ue.space},
                                      {"enum", ue.enum_name},
                                      {"location", site(ue.location)},
                                      {"exported", ue.exported}});
  for (auto &u : using_declarations) {
    Json row{{"name", u.name},
             {"target", u.target},
             {"kind", u.kind},
             {"location", site(u.location)},
             {"exported", u.exported}};
    if (u.entity) {
      if (u.partition_declaration) {
        row["partition_declaration"] = site(u.partition_declaration);
        row["occurrence"] = u.entity;
      } else
        row["entity"] = u.entity;
      row["order"] = u.order;
    }
    using_decl_list.push_back(std::move(row));
  }
  if (!using_dirs.empty())
    result["using_directives"] = std::move(using_dirs);
  if (!spec_list.empty())
    result["specializations"] = std::move(spec_list);
  if (!var_spec_list.empty())
    result["var_specializations"] = std::move(var_spec_list);
  if (!using_enum_list.empty())
    result["using_enums"] = std::move(using_enum_list);
  if (!using_decl_list.empty())
    result["using_declarations"] = std::move(using_decl_list);
  return result;
}

ModuleDeclarations ModuleDeclarations::read(const Json &stored,
                                            const string &name,
                                            const Dialect &dialect) {
  require(stored.at("format").str() == "cfcpp.declarations/1");
  const auto colon = name.find(':');
  const auto primary = name.substr(0, colon);
  size_t start = 0;
  for (;;) {
    auto end = name.find_first_of(".:", start);
    auto part = name.substr(start, end - start);
    identifier(part, dialect);
    require(part != "import" && part != "module");
    if (end == string::npos)
      break;
    require(name[end] != ':' || end == colon);
    start = end + 1;
  }
  PatternReader reader{dialect};
  ModuleDeclarations result;
  result.location = site(stored);
  bool has_partition = false;
  for (auto &edge : stored.at("imports").array()) {
    auto &id = edge.at("name").str();
    require(!id.empty() && id != name);
    if (auto split = id.find(':'); split != string::npos) {
      require(id.substr(0, split) == primary);
      has_partition = true;
    }
    result.imports.push_back({id, site(edge), edge.at("reexport").boolean()});
  }
  auto check_name = [&](const string &id, bool function) {
    auto split = id.rfind("::");
    if (split == string::npos)
      identifier(id, dialect, function);
    else {
      require(result.spaces.contains(id.substr(0, split)));
      identifier(id.substr(split + 2), dialect, function);
    }
  };
  auto qualified = [&](const Json &row, bool function = false) {
    auto &id = row.at("name").str();
    check_name(id, function);
    return id;
  };
  auto read_addresses = [&](const Json &bindings, size_t size) {
    auto addresses = read_bindings(bindings, size, true);
    for (auto &p : addresses)
      if (!p.is_string)
        check_name(p.target, p.is_function);
    return addresses;
  };
  for (auto &row : stored.at("namespaces").array()) {
    auto id = qualified(row);
    bool is_inline = !row.get("inline").null() && row.at("inline").boolean();
    require(result.spaces
                .emplace(id, Space{site(row), row.at("exported").boolean(),
                                   row.at("imported").boolean(), is_inline})
                .second);
  }
  if (!stored.get("namespace_aliases").null())
    for (auto &row : stored.at("namespace_aliases").array()) {
      auto id = qualified(row);
      auto &target = row.at("target").str();
      require(!target.empty() && target != id && !result.spaces.contains(id) &&
              result.spaces.contains(target));
      require(result.namespace_aliases
                  .emplace(id, NamespaceAlias{site(row), target,
                                              row.at("exported").boolean()})
                  .second);
    }
  auto nested_qualified = [&](const Json &row, const string &enclosing) {
    auto &id = row.at("name").str();
    require(!enclosing.empty() && scope_of(id) == enclosing);
    identifier(unqualified(id), dialect);
    return id;
  };
  auto read_uuid = [&](const Json &row) -> string {
    if (row.get("uuid").null())
      return {};
    auto &text = row.at("uuid").str();
    auto uuid = windows_uuid(text);
    require(uuid && *uuid == text);
    return text;
  };
  if (!stored.get("enums").null())
    for (auto &row : stored.at("enums").array()) {
      string enclosing;
      if (!row.get("enclosing").null())
        enclosing = row.at("enclosing").str();
      require(row.get("access").null() || !enclosing.empty());
      auto id =
          enclosing.empty() ? qualified(row) : nested_qualified(row, enclosing);
      auto &underlying = row.at("underlying").str();
      auto parsed_kind = DependentValue::integral_kind(underlying);
      require(parsed_kind.has_value());
      Enum entry{site(row),
                 underlying,
                 row.at("exported").boolean(),
                 row.at("defined").boolean(),
                 row.at("scoped").boolean(),
                 row.at("fixed_base").boolean(),
                 {},
                 std::move(enclosing),
                 read_access(row)};
      entry.uuid = read_uuid(row);
      require(entry.defined || entry.fixed_base);
      FileSet seen;
      for (auto &e : row.at("enumerators").array()) {
        require(entry.defined);
        auto &ename = e.at("name").str();
        identifier(ename, dialect);
        require(seen.insert(ename).second);
        uint64_t bits = 0;
        if (*parsed_kind == K::Bool)
          bits = e.at("value").boolean() ? 1 : 0;
        else if (*parsed_kind == K::Char) {
          auto &val = e.at("value");
          if (val.data.index() == 3) {
            const auto &s = val.str();
            int64_t signed_val = 0;
            auto parsed =
                std::from_chars(s.data(), s.data() + s.size(), signed_val);
            if (parsed.ec == std::errc{} && parsed.ptr == s.data() + s.size()) {
              require(signed_val >= -128 && signed_val <= 255);
              bits = uint64_t(signed_val) & 0xffu;
            } else
              require(false);
          } else {
            auto n = val.number();
            require(n >= -128 && n <= 255);
            bits = uint64_t(n) & 0xffu;
          }
        } else
          bits = read_integral_value(*parsed_kind, e.at("value"));
        entry.enumerators.push_back({ename, site(e), bits});
      }
      require(result.enums.emplace(id, std::move(entry)).second);
    }
  auto read_record = [&](const Json &row) -> Aggregate {
    string enclosing;
    if (!row.get("enclosing").null())
      enclosing = row.at("enclosing").str();
    require(row.get("access").null() || !enclosing.empty());
    auto &key = row.at("key").str();
    require(key == "struct" || key == "class" || key == "union");
    Aggregate record{site(row),
                     row.at("alignment").integer(),
                     row.at("exported").boolean(),
                     row.at("complete").boolean(),
                     key == "class",
                     key == "union",
                     row.at("final").boolean()};
    record.uuid = read_uuid(row);
    if (!row.get("intrin_type").null())
      record.intrin_type = row.at("intrin_type").boolean();
    if (!row.get("novtable").null())
      record.novtable = row.at("novtable").boolean();
    record.packing = read_packing(row);
    record.end_packing = read_packing(row, "end_packing");
    require(record.complete || (!record.packing && !record.end_packing));
    record.enclosing_record = std::move(enclosing);
    record.access = read_access(row);
    require(record.complete ||
            (!record.is_final && row.at("fields").array().empty()));
    if (!row.get("bases").null()) {
      require(!record.is_union && record.complete);
      for (auto &b : row.at("bases").array()) {
        auto btype = type(b.at("type"));
        require(btype.record && btype.layers.empty());
        bool is_virtual = !b.get("virtual").null() && b.at("virtual").boolean();
        record.bases.push_back(
            {std::move(btype), site(b), read_access(b), is_virtual});
      }
    }
    FileSet seen;
    vector<string> earlier_fields;
    for (auto &member : row.at("fields").array()) {
      if (!member.get("anonymous_union").null() &&
          member.at("anonymous_union").boolean()) {
        auto &hname = member.at("name").str();
        auto &uname = member.at("union_name").str();
        require(!record.is_union && hname.starts_with(".union.") &&
                !uname.empty() && member.get("expression").null() &&
                member.get("initializer").null());
        Field item{hname, site(member), {}, 1, -1, false, false};
        item.access = read_access(member);
        item.packing = read_packing(member);
        item.is_anonymous_union = true;
        item.union_name = uname;
        auto &ufields = member.at("fields").array();
        require(!ufields.empty());
        size_t u_inits = 0;
        for (auto &uf : ufields) {
          auto &ufield = uf.at("name").str();
          identifier(ufield, dialect);
          require(seen.insert(ufield).second);
          require(uf.get("expression").null());
          Field uitem{ufield,
                      site(uf),
                      type(uf.at("type")),
                      uf.at("alignment").integer(),
                      uf.at("width").integer(),
                      uf.at("mutable").boolean(),
                      uf.at("no_unique_address").boolean()};
          uitem.access = read_access(uf);
          uitem.packing = read_packing(uf);
          if (!uf.get("explicitly_aligned").null())
            uitem.explicitly_aligned = uf.at("explicitly_aligned").boolean();
          if (!uf.get("initializer").null()) {
            require(++u_inits == 1);
            auto &text = uf.at("initializer").str();
            require(text.size() <= 2 * ModuleDeclarations::Object::max_bytes &&
                    text.size() % 2 == 0 &&
                    text.find_first_not_of("0123456789abcdef") == string::npos);
            uitem.has_initializer = true;
            uitem.initializer = unhex(text);
          }
          item.union_fields.push_back(std::move(uitem));
        }
        record.fields.push_back(std::move(item));
        continue;
      }
      auto &field = member.at("name").str();
      if (!field.empty()) {
        identifier(field, dialect);
        require((field == "_" && dialect.year >= 26) ||
                seen.insert(field).second);
      }
      Field item{field,
                 site(member),
                 type(member.at("type")),
                 member.at("alignment").integer(),
                 member.at("width").integer(),
                 member.at("mutable").boolean(),
                 member.at("no_unique_address").boolean()};
      item.access = read_access(member);
      item.packing = read_packing(member);
      if (!member.get("explicitly_aligned").null())
        item.explicitly_aligned = member.at("explicitly_aligned").boolean();
      if (!member.get("expression").null()) {
        require(!field.empty() && !record.is_union &&
                member.get("initializer").null());
        item.has_initializer = true;
        item.expression =
            reader.value(member.at("expression"), {}, earlier_fields);
      } else if (!member.get("initializer").null()) {
        auto &text = member.at("initializer").str();
        require(!field.empty() && !text.empty() &&
                text.size() <= 2 * Object::max_bytes && text.size() % 2 == 0 &&
                text.find_first_not_of("0123456789abcdef") == string::npos);
        item.has_initializer = true;
        item.initializer = unhex(text);
      }
      if (!field.empty() && !record.is_union)
        earlier_fields.push_back(field);
      record.fields.push_back(std::move(item));
    }
    if (!row.get("methods").null()) {
      require(record.complete);
      for (auto &mrow : row.at("methods").array()) {
        Method m;
        m.name = mrow.at("name").str();
        m.location = site(mrow);
        m.access = read_access(mrow);
        m.result = type(mrow.at("result"));
        m.is_ctor = mrow.at("ctor").boolean();
        m.is_dtor = mrow.at("dtor").boolean();
        m.is_static = mrow.at("static").boolean();
        m.is_const = mrow.at("const").boolean();
        m.is_volatile = mrow.at("volatile").boolean();
        m.is_constexpr = mrow.at("constexpr").boolean();
        if (!mrow.get("consteval").null())
          m.is_consteval = mrow.at("consteval").boolean();
        if (!mrow.get("inline").null())
          m.is_inline = mrow.at("inline").boolean();
        require(!m.is_consteval || m.is_constexpr);
        m.is_defaulted = mrow.at("defaulted").boolean();
        m.is_explicit = mrow.at("explicit").boolean();
        if (!mrow.get("virtual").null())
          m.is_virtual = mrow.at("virtual").boolean();
        if (!mrow.get("override").null())
          m.is_override = mrow.at("override").boolean();
        if (!mrow.get("final").null())
          m.is_final = mrow.at("final").boolean();
        if (!mrow.get("conversion").null())
          m.is_conversion = mrow.at("conversion").boolean();
        if (!mrow.get("pure").null())
          m.is_pure = mrow.at("pure").boolean();
        if (!mrow.get("deleted").null())
          m.is_deleted = mrow.at("deleted").boolean();
        if (!mrow.get("ordering").null()) {
          m.ordering = mrow.at("ordering").str();
          require(m.is_defaulted && !m.is_deleted && m.name == "operator<=>" &&
                  (m.ordering == "strong_ordering" ||
                   m.ordering == "weak_ordering" ||
                   m.ordering == "partial_ordering"));
        }
        if (!mrow.get("deletion_message").null()) {
          m.deletion_message = mrow.at("deletion_message").str();
          require(m.is_deleted && dialect.year >= 26);
        }
        require(!m.is_pure || m.is_virtual);
        require(!m.is_deleted || !m.is_pure);
        if (m.is_deleted && m.is_defaulted)
          require((m.is_ctor || m.is_dtor || m.name == "operator==" ||
                   m.name == "operator<=>" || m.name == "operator=") &&
                  m.deletion_message.empty());
        require(!m.is_static ||
                (!m.is_virtual && !m.is_override && !m.is_final && !m.is_pure));
        require(!m.is_ctor ||
                (!m.is_virtual && !m.is_override && !m.is_final && !m.is_pure));
        if (!m.is_ctor && !m.is_dtor && m.is_defaulted)
          require((m.name == "operator==" || m.name == "operator<=>" ||
                   m.name == "operator=") &&
                  (m.is_constexpr || m.is_deleted) && !m.is_virtual &&
                  !m.is_static && !m.variadic && !m.is_conversion);
        m.variadic = mrow.at("variadic").boolean();
        m.vector_call = read_vector_call(mrow, m.variadic);
        m.no_throw = mrow.at("noexcept").boolean();
        m.explicit_noexcept = mrow.at("explicit_noexcept").boolean();
        m.no_return = mrow.at("noreturn").boolean();
        m.dll_import =
            !mrow.get("dllimport").null() && mrow.at("dllimport").boolean();
        bool deallocation = is_storage_operator(m.name) &&
                            m.name.starts_with("operator delete");
        if (deallocation && !m.explicit_noexcept)
          require(m.no_throw);
        require(!m.no_throw || m.explicit_noexcept || m.is_defaulted ||
                m.is_dtor || deallocation);
        if (m.is_ctor || m.is_dtor)
          require(!m.is_static && !m.is_const && !m.is_volatile &&
                  !m.is_conversion && !m.is_consteval && !m.is_inline &&
                  mrow.get("ref").null());
        if (m.is_dtor) {
          require(!m.is_ctor && !m.is_explicit && !m.variadic &&
                  mrow.at("parameters").array().empty() &&
                  (!m.is_constexpr || m.is_defaulted || m.is_deleted) &&
                  m.name.starts_with("~"));
          identifier(m.name.substr(1), dialect);
        } else if (m.is_conversion) {
          require(m.name == "operator" && !m.is_ctor && !m.is_static &&
                  !m.variadic && mrow.at("parameters").array().empty());
        } else if (is_storage_operator(m.name)) {
          require(m.is_static && !m.is_const && !m.is_volatile &&
                  !m.is_explicit && mrow.get("ref").null());
        } else if (m.name == "operator co_await") {
          require(!m.is_static && !m.is_explicit && !m.variadic);
        } else {
          identifier(m.name, dialect, true);
        }
        if (!mrow.get("ref").null()) {
          auto &rk = mrow.at("ref").str();
          require(rk == "lvalue" || rk == "rvalue");
          m.ref_qualifier = rk == "rvalue" ? K::RRef : K::Ref;
        }
        Parameters visible_params;
        FileSet pnames;
        bool saw_default = false;
        for (auto &p : mrow.at("parameters").array()) {
          auto &pid = p.at("name").str();
          if (!pid.empty()) {
            identifier(pid, dialect);
            require(pnames.insert(pid).second);
          }
          auto ptype = type(p.at("type"));
          TemplateParameter tp{pid};
          tp.value_type = "int";
          visible_params.push_back(std::move(tp));
          Parameter item{pid, site(p), std::move(ptype)};
          if (!p.get("object").null()) {
            item.is_object_param = p.at("object").boolean();
            require(!item.is_object_param ||
                    (m.parameters.empty() && !m.is_static && !m.is_ctor &&
                     !m.is_dtor && !m.is_virtual && !m.is_const &&
                     !m.is_volatile && m.ref_qualifier == K::Void));
          }
          if (!p.get("default_expression").null()) {
            require(p.get("default_initializer").null());
            item.has_default = true;
            item.default_expr = reader.value(p.at("default_expression"), {});
          } else if (!p.get("default_initializer").null()) {
            auto &text = p.at("default_initializer").str();
            require(!text.empty() && text.size() <= 2 * Object::max_bytes &&
                    text.size() % 2 == 0 &&
                    text.find_first_not_of("0123456789abcdef") == string::npos);
            item.has_default = true;
            item.default_bytes = unhex(text);
          }
          if (item.has_default)
            saw_default = true;
          else
            require(!saw_default);
          m.parameters.push_back(std::move(item));
        }
        if (m.name == "operator co_await")
          require(m.parameters.empty() || (m.parameters.size() == 1 &&
                                           m.parameters[0].is_object_param));
        if (!mrow.get("initializers").null()) {
          require(m.is_ctor && m.is_constexpr && !m.is_defaulted);
          for (auto &in : mrow.at("initializers").array()) {
            auto &tname = in.at("target").str();
            bool is_base = in.at("base").boolean();
            require(!tname.empty());
            if (!is_base)
              require(seen.contains(tname));
            m.initializers.push_back(
                {tname, is_base,
                 reader.value(in.at("expression"), visible_params,
                              earlier_fields, false, 0, false, true)});
          }
        }
        if (!mrow.get("return_expr").null()) {
          require(!m.is_ctor && !m.is_dtor && !m.is_defaulted &&
                  !m.is_deleted && !m.is_virtual && !m.is_pure && !m.variadic &&
                  (m.is_constexpr || m.is_consteval || m.is_inline));
          m.return_expr = reader.value(mrow.at("return_expr"), visible_params,
                                       (m.is_static || record.is_union)
                                           ? std::span<const string>{}
                                           : earlier_fields,
                                       !record.is_union, 0, true, true);
        }
        if (!m.is_ctor && !m.is_dtor && !m.is_defaulted && !m.is_deleted)
          require(!(m.is_constexpr || m.is_consteval || m.is_inline) ||
                  bool(m.return_expr));
        if (auto &defined = mrow.get("provided_definition"); !defined.null()) {
          require(defined.boolean() && !m.is_defaulted && !m.is_deleted &&
                  !m.dll_import && !m.is_inline && !m.return_expr &&
                  !m.is_constexpr);
          m.provided_definition = true;
        }
        record.methods.push_back(std::move(m));
      }
    }
    if (!row.get("aliases").null()) {
      require(record.complete);
      FileSet alias_names;
      for (auto &arow : row.at("aliases").array()) {
        auto &aname = arow.at("name").str();
        identifier(aname, dialect);
        require(alias_names.insert(aname).second && !seen.contains(aname));
        record.nested_aliases.push_back(
            {aname, site(arow), type(arow.at("target")), read_access(arow),
             !arow.get("from_using").null() &&
                 arow.at("from_using").boolean()});
      }
    }
    if (!row.get("static_fields").null()) {
      require(record.complete);
      FileSet static_names;
      for (auto &srow : row.at("static_fields").array()) {
        auto &sname = srow.at("name").str();
        identifier(sname, dialect);
        require(static_names.insert(sname).second && !seen.contains(sname));
        require(srow.get("symbol").null());
        Aggregate::StaticField sf{sname,
                                  site(srow),
                                  type(srow.at("type")),
                                  read_access(srow),
                                  srow.at("alignment").integer(),
                                  srow.at("defined").boolean(),
                                  srow.at("constexpr").boolean(),
                                  srow.at("inline").boolean(),
                                  srow.at("thread_local").boolean()};
        sf.dll_import =
            !srow.get("dllimport").null() && srow.at("dllimport").boolean();
        require(!sf.dll_import || !sf.thread_storage);
        if (!srow.get("value").null()) {
          auto &text = srow.at("value").str();
          require(!text.empty() && text.size() <= 2 * Object::max_bytes &&
                  text.size() % 2 == 0 &&
                  text.find_first_not_of("0123456789abcdef") == string::npos);
          sf.value = unhex(text);
        }
        if (!srow.get("addresses").null())
          sf.addresses = read_addresses(srow.at("addresses"), sf.value.size());
        record.static_fields.push_back(std::move(sf));
      }
    }
    if (!row.get("friend_classes").null()) {
      for (auto &fc : row.at("friend_classes").array()) {
        auto &fc_name = fc.str();
        require(!fc_name.empty());
        record.friend_classes.push_back(fc_name);
      }
    }
    if (!row.get("friend_functions").null()) {
      for (auto &ff : row.at("friend_functions").array()) {
        Aggregate::FriendFunction entry;
        entry.name = ff.at("name").str();
        require(!entry.name.empty());
        for (auto &p : ff.at("parameters").array())
          entry.parameters.push_back(type(p));
        entry.variadic = ff.at("variadic").boolean();
        entry.vector_call = read_vector_call(ff, entry.variadic);
        record.friend_functions.push_back(std::move(entry));
      }
    }
    if (!row.get("member_usings").null()) {
      for (auto &mu : row.at("member_usings").array()) {
        auto &name = mu.at("name").str();
        auto &declaring = mu.at("declaring").str();
        require(!name.empty() && !declaring.empty());
        record.member_usings.push_back({name, declaring, read_access(mu)});
      }
    }
    if (!row.get("using_enums").null()) {
      require(record.complete);
      for (auto &ue : row.at("using_enums").array()) {
        auto &ename = ue.at("enum").str();
        require(!ename.empty());
        record.using_enums.push_back({ename, site(ue), read_access(ue)});
      }
    }
    if (!row.get("inherited_bases").null()) {
      for (auto &ib : row.at("inherited_bases").array()) {
        auto &base_name = ib.str();
        require(!base_name.empty());
        record.inherited_bases.push_back(base_name);
      }
    }
    return record;
  };
  for (auto &row : stored.at("records").array()) {
    string enclosing;
    if (!row.get("enclosing").null())
      enclosing = row.at("enclosing").str();
    auto id =
        enclosing.empty() ? qualified(row) : nested_qualified(row, enclosing);
    require(result.records.emplace(id, read_record(row)).second);
  }
  if (!stored.get("specializations").null()) {
    for (auto &srow : stored.at("specializations").array()) {
      auto &primary = srow.at("primary").str();
      require(!primary.empty());
      auto &brow = srow.at("body");
      require(brow.get("enclosing").null());
      result.specializations.push_back(
          {primary, site(srow), read_arguments(srow.at("arguments").array(), 0),
           read_record(brow)});
    }
  }
  for (auto &[rname, rec] : result.records) {
    if (rec.enclosing_record.empty())
      continue;
    require(result.records.contains(rec.enclosing_record));
    size_t steps = 0;
    for (string cur = rec.enclosing_record; !cur.empty();) {
      require(cur != rname && ++steps <= ModuleDeclarations::max_layers &&
              result.records.contains(cur));
      cur = result.records.at(cur).enclosing_record;
    }
  }
  for (auto &[ename, en] : result.enums) {
    (void)ename;
    if (!en.enclosing_record.empty())
      require(result.records.contains(en.enclosing_record));
  }
  for (auto &row : stored.at("aliases").array()) {
    auto id = qualified(row);
    require(result.aliases
                .emplace(id, Alias{site(row), type(row.at("target")),
                                   row.at("exported").boolean()})
                .second);
  }
  if (!stored.get("objects").null())
    for (auto &row : stored.at("objects").array()) {
      auto id = qualified(row);
      Object v{site(row),
               type(row.at("type")),
               row.at("alignment").integer(),
               row.at("exported").boolean(),
               row.at("defined").boolean(),
               row.at("constexpr").boolean(),
               row.at("inline").boolean(),
               row.at("thread_local").boolean()};
      v.c_link = !row.get("c_link").null() && row.at("c_link").boolean();
      v.dll_import =
          !row.get("dllimport").null() && row.at("dllimport").boolean();
      require(!v.dll_import || (!v.defined && !v.thread_storage));
      require(row.get("symbol").null());
      if (!row.get("value").null()) {
        auto &text = row.at("value").str();
        require(!text.empty() && text.size() <= 2 * Object::max_bytes &&
                text.size() % 2 == 0 &&
                text.find_first_not_of("0123456789abcdef") == string::npos);
        v.value = unhex(text);
      }
      if (!row.get("addresses").null())
        v.addresses = read_addresses(row.at("addresses"), v.value.size());
      require(result.objects.emplace(id, std::move(v)).second);
    }
  if (!stored.get("var_specializations").null())
    for (auto &srow : stored.at("var_specializations").array()) {
      auto &primary = srow.at("primary").str();
      require(!primary.empty());
      auto &vrow = srow.at("value");
      require(vrow.get("symbol").null());
      Object v{site(vrow),
               type(vrow.at("type")),
               vrow.at("alignment").integer(),
               false,
               true,
               vrow.at("constexpr").boolean(),
               vrow.at("inline").boolean(),
               vrow.at("thread_local").boolean()};
      if (!vrow.get("value").null()) {
        auto &text = vrow.at("value").str();
        require(!text.empty() && text.size() <= 2 * Object::max_bytes &&
                text.size() % 2 == 0 &&
                text.find_first_not_of("0123456789abcdef") == string::npos);
        v.value = unhex(text);
      }
      if (!vrow.get("addresses").null())
        v.addresses = read_addresses(vrow.at("addresses"), v.value.size());
      result.var_specializations.push_back(
          {primary, site(srow), read_arguments(srow.at("arguments").array(), 0),
           std::move(v)});
    }
  // Older images have no order metadata. For ordered images require a
  // permutation, never an epoch or an index supplied by another unit.
  size_t count = stored.at("templates").array().size() +
                 stored.at("functions").array().size();
  if (!stored.get("using_declarations").null())
    for (auto &row : stored.at("using_declarations").array())
      if (!row.get("order").null())
        ++count;
  std::unordered_set<unsigned> positions;
  auto read_order = [&](const Json &row) -> unsigned {
    if (row.get("order").null())
      return 0;
    auto order = row.at("order").integer();
    require(order > 0 && size_t(order) <= count &&
            positions.insert(unsigned(order)).second);
    return unsigned(order);
  };
  for (auto &row : stored.at("templates").array()) {
    TypeTemplate entry{qualified(row), site(row), site(row, "declaration"),
                       row.at("exported").boolean()};
    entry.order = read_order(row);
    entry.definition_order = entry.order;
    if (!row.get("definition_order").null()) {
      auto point = row.at("definition_order").integer();
      require(entry.order && point > 0 && size_t(point) >= entry.order &&
              size_t(point) <= count);
      entry.definition_order = unsigned(point);
    }
    FileSet seen;
    entry.parameters = reader.template_head(row.at("parameters"), seen,
                                            !row.get("function").null());
    if (!row.get("constraint").null())
      entry.constraint = reader.value(row.at("constraint"), entry.parameters);
    if (!row.get("partial").null() && row.at("partial").boolean()) {
      require(!entry.exported &&
              (!row.get("record").null() || !row.get("variable").null() ||
               !row.get("forward").null()));
      entry.is_partial = true;
      auto &pargs = row.at("partial_arguments").array();
      require(!pargs.empty());
      for (auto &arg : pargs)
        if (arg.at("kind").str() == "value")
          entry.partial_arguments.emplace_back().value =
              reader.value(arg.at("expression"), entry.parameters);
        else
          entry.partial_arguments.push_back(
              reader.pattern(arg, entry.parameters));
    }
    if (!row.get("forward").null()) {
      require(row.get("record").null() && row.get("target").null() &&
              row.get("concept").null() && row.get("variable").null() &&
              row.get("function").null());
      auto &key = row.at("forward").str();
      require(key == "struct" || key == "class" || key == "union");
      entry.forward = true;
      entry.record = ClassTemplate{key == "class", key == "union", false};
    } else if (!row.get("record").null()) {
      require(row.get("target").null() && row.get("concept").null());
      auto read_class = [&](auto &&self_rc, const Json &record,
                            unsigned depth) -> ClassTemplate {
        require(depth <= 8);
        auto &key = record.at("key").str();
        require(key == "struct" || key == "class" || key == "union");
        ClassTemplate body{key == "class", key == "union",
                           record.at("final").boolean(), read_packing(record),
                           read_packing(record, "end_packing")};
        if (!record.get("bases").null()) {
          require(!body.is_union);
          for (auto &b : record.at("bases").array()) {
            auto btype = reader.pattern(b.at("type"), entry.parameters);
            require(btype.layers.empty() && btype.cv == DependentType::Cv{});
            bool is_virtual =
                !b.get("virtual").null() && b.at("virtual").boolean();
            body.bases.push_back(
                {std::move(btype), site(b), read_access(b), is_virtual});
          }
        }
        FileSet fields;
        if (!record.get("nested_enums").null()) {
          for (auto &nrow : record.at("nested_enums").array()) {
            auto &nname = nrow.at("name").str();
            require(!nname.empty());
            auto &und = nrow.at("underlying").str();
            require(DependentValue::integral_kind(und).has_value());
            ClassTemplate::TemplateNestedEnum ne;
            ne.name = nname;
            ne.location = site(nrow);
            ne.scoped = nrow.at("scoped").boolean();
            ne.fixed_base = nrow.at("fixed_base").boolean();
            ne.underlying = und;
            ne.access = read_access(nrow);
            FileSet eseen;
            for (auto &erow : nrow.at("enumerators").array()) {
              auto &en = erow.at("name").str();
              identifier(en, dialect);
              require(eseen.insert(en).second);
              ValuePattern ev;
              if (!erow.get("value").null())
                ev = reader.value(erow.at("value"), entry.parameters);
              ne.enumerators.push_back({en, site(erow), std::move(ev)});
            }
            body.nested_enums.push_back(std::move(ne));
          }
        }
        auto declaration = reader;
        vector<string> static_data;
        if (!record.get("statics").null()) {
          for (auto &s : record.at("statics").array()) {
            auto &id = s.at("name").str();
            identifier(id, dialect);
            require(!seen.contains(id) && fields.insert(id).second);
            declaration.operands.fields = static_data;
            auto st = declaration.constant_type(s, entry.parameters, site(s));
            require(!incomplete_self_member(st));
            bool shared_auto =
                !s.get("shared_auto").null() && s.at("shared_auto").boolean();
            auto access = read_access(s);
            if (shared_auto) {
              require(st.deduced() && !body.statics.empty());
              auto &previous = body.statics.back();
              require(previous.type.placeholder == st.placeholder &&
                      previous.type.cv == st.cv && previous.access == access);
            }
            body.statics.push_back(
                {id, site(s), std::move(st),
                 reader.value(s.at("value"), entry.parameters, static_data),
                 access, shared_auto});
            static_data.push_back(id);
          }
        }
        if (!record.get("aliases").null()) {
          size_t before = 0;
          for (auto &a : record.at("aliases").array()) {
            auto &id = a.at("name").str();
            identifier(id, dialect);
            require(!seen.contains(id) && fields.insert(id).second);
            auto n = a.get("after_statics").null()
                         ? 0
                         : a.at("after_statics").integer();
            require(n >= 0 && size_t(n) >= before &&
                    size_t(n) <= static_data.size());
            before = size_t(n);
            declaration.operands.fields = std::span(static_data).first(before);
            body.aliases.push_back(
                {id, site(a),
                 declaration.pattern(a.at("type"), entry.parameters, 0, true),
                 read_access(a), before});
          }
        }
        declaration.operands.fields = static_data;
        if (!record.get("static_asserts").null()) {
          for (auto &sarow : record.at("static_asserts").array()) {
            string msg;
            if (!sarow.get("message").null())
              msg = sarow.at("message").str();
            body.static_asserts.push_back(
                {site(sarow),
                 reader.value(sarow.at("condition"), entry.parameters,
                              static_data),
                 std::move(msg)});
          }
        }
        if (!record.get("using_enums").null()) {
          for (auto &ue : record.at("using_enums").array()) {
            auto &ename = ue.at("enum").str();
            require(!ename.empty());
            body.using_enums.push_back({ename, site(ue), read_access(ue)});
          }
        }
        if (!record.get("member_usings").null()) {
          require(!body.is_union);
          for (auto &mrow : record.at("member_usings").array()) {
            auto btype = reader.pattern(mrow.at("base"), entry.parameters);
            require(btype.layers.empty() && btype.cv == DependentType::Cv{});
            auto &name = mrow.at("name").str();
            auto kind = MemberUsingKind::Name;
            if (!mrow.get("constructor").null() &&
                mrow.at("constructor").boolean())
              kind = MemberUsingKind::Constructor;
            if (!mrow.get("typename").null() && mrow.at("typename").boolean()) {
              require(kind == MemberUsingKind::Name);
              kind = MemberUsingKind::Type;
            }
            identifier(name, dialect, kind == MemberUsingKind::Name);
            body.member_usings.push_back(
                {std::move(btype), name, site(mrow), read_access(mrow), kind});
          }
        }
        auto visible_data = static_data;
        size_t initialized = 0;
        for (auto &field : record.at("fields").array()) {
          auto &id = field.at("name").str();
          identifier(id, dialect);
          require(!seen.contains(id) && ((id == "_" && dialect.year >= 26) ||
                                         fields.insert(id).second));
          ClassTemplate::Member item{
              id, site(field), field.at("mutable").boolean(),
              declaration.pattern(field.at("type"), entry.parameters, 0, true)};
          require(!incomplete_self_member(item.type));
          item.access = read_access(field);
          item.packing = read_packing(field);
          if (!field.get("no_unique_address").null())
            item.no_unique_address = field.at("no_unique_address").boolean();
          if (!field.get("bit_width").null())
            item.bit_width = reader.value(field.at("bit_width"),
                                          entry.parameters, static_data);
          if (!field.get("alignment").null())
            item.alignment_expr = reader.value(field.at("alignment"),
                                               entry.parameters, static_data);
          require(!item.bit_width ||
                  (!item.no_unique_address && !item.alignment_expr));
          if (!field.get("initializer").null()) {
            require(!body.is_union || ++initialized <= 1);
            auto &init = field.at("initializer");
            item.init_location = site(init);
            bool direct = init.at("brace").boolean();
            std::shared_ptr<DependentValue> value;
            if (!init.get("value_init").null()) {
              require(init.at("value_init").boolean() &&
                      init.get("expression").null());
            } else {
              value = reader.value(init.at("expression"), entry.parameters,
                                   body.is_union ? static_data : visible_data,
                                   false, 0, false, false, false, true);
              require(!value->direct_init);
            }
            // Restore compact field encodings once, before substitution.
            if (!value || (direct && !value->is_init)) {
              auto list = std::make_shared<DependentValue>();
              list->loc = item.init_location;
              list->is_init = true;
              if (value)
                list->elements.push_back({value});
              value = std::move(list);
            }
            value->direct_init = direct;
            item.default_value = std::move(value);
          }
          visible_data.push_back(id);
          body.fields.push_back(std::move(item));
        }
        // [class.mem.general] Check the expression only once the complete
        // list of fields and the function's parameter slots are known.
        auto exception_spec =
            [&](const Json &row, bool unconditional, const Parameters &params,
                bool object, size_t count,
                std::span<const size_t> packs = {}) -> ValuePattern {
          if (row.get("noexcept_expr").null())
            return {};
          require(!unconditional);
          return reader.value(row.at("noexcept_expr"), params,
                              object ? visible_data : static_data, true, count,
                              false, false, object && !body.bases.empty(),
                              object, false, packs);
        };
        if (!record.get("defaulted_eqs").null()) {
          require(!body.is_union);
          for (auto &eq : record.at("defaulted_eqs").array()) {
            bool is_friend = eq.at("friend").boolean();
            bool by_value = eq.at("by_value").boolean();
            bool is_noexcept = eq.at("noexcept").boolean();
            auto noexcept_expr =
                exception_spec(eq, is_noexcept, entry.parameters, !is_friend,
                               is_friend ? 2 : 1);
            ValuePattern constraint_expr;
            if (!eq.get("constraint_expr").null())
              constraint_expr = reader.value(eq.at("constraint_expr"),
                                             entry.parameters, static_data);
            bool is_spaceship =
                !eq.get("spaceship").null() && eq.at("spaceship").boolean();
            string ordering;
            if (!eq.get("ordering").null())
              ordering = eq.at("ordering").str();
            require(!by_value || is_friend);
            require(ordering.empty() ||
                    (is_spaceship && (ordering == "strong_ordering" ||
                                      ordering == "weak_ordering" ||
                                      ordering == "partial_ordering")));
            body.defaulted_eqs.push_back(
                {site(eq), read_access(eq), is_friend, by_value, is_noexcept,
                 is_spaceship, std::move(ordering), std::move(noexcept_expr),
                 std::move(constraint_expr)});
          }
        }
        if (!record.get("constructors").null()) {
          for (auto &crow : record.at("constructors").array()) {
            bool is_explicit = crow.at("explicit").boolean();
            bool is_constexpr = crow.at("constexpr").boolean();
            bool is_consteval = crow.at("consteval").boolean();
            bool is_noexcept = crow.at("noexcept").boolean();
            bool is_defaulted = crow.at("defaulted").boolean();
            bool is_deleted = crow.at("deleted").boolean();
            bool is_copy = crow.at("copy").boolean();
            bool is_move = crow.at("move").boolean();
            require(!(is_constexpr && is_consteval) &&
                    !(is_defaulted && is_deleted) && !(is_copy && is_move));
            ClassTemplate::TemplateCtor tc;
            tc.location = site(crow);
            tc.access = read_access(crow);
            tc.is_explicit = is_explicit;
            tc.is_constexpr = is_constexpr;
            tc.is_consteval = is_consteval;
            tc.is_noexcept = is_noexcept;
            tc.is_defaulted = is_defaulted;
            tc.is_deleted = is_deleted;
            if (!crow.get("deletion_message").null()) {
              tc.deletion_message = crow.at("deletion_message").str();
              require(is_deleted && dialect.year >= 26);
            }
            tc.is_copy = is_copy;
            tc.is_move = is_move;
            if (!crow.get("explicit_expr").null()) {
              require(!is_explicit);
              tc.explicit_expr = reader.value(crow.at("explicit_expr"),
                                              entry.parameters, static_data);
            }
            if (!crow.get("constraint_expr").null())
              tc.constraint_expr = reader.value(crow.at("constraint_expr"),
                                                entry.parameters, static_data);
            declaration.parameters(crow, entry.parameters, tc.params,
                                   ParameterForm::Ordinary);
            tc.noexcept_expr =
                exception_spec(crow, is_noexcept, entry.parameters, true,
                               is_move || is_copy ? 1 : tc.params.size());
            FileSet seen_fields;
            vector<bool> seen_bases(body.bases.size(), false);
            auto &init_rows = crow.at("initializers").array();
            require(!body.is_union || init_rows.size() <= 1);
            for (auto &irow : init_rows) {
              ClassTemplate::TemplateCtorInit ci;
              ci.location = site(irow);
              ci.value_init = irow.at("value_init").boolean();
              bool is_delegating = !irow.get("delegating").null() &&
                                   irow.at("delegating").boolean();
              if (is_delegating) {
                require(init_rows.size() == 1 &&
                        irow.get("base_index").null() &&
                        irow.get("target").null());
                ci.delegating = true;
              } else if (!irow.get("base_index").null()) {
                auto bi = irow.at("base_index").integer();
                require(bi >= 0 && size_t(bi) < body.bases.size() &&
                        !seen_bases[size_t(bi)]);
                seen_bases[size_t(bi)] = true;
                ci.base_index = size_t(bi);
              } else {
                auto &target = irow.at("target").str();
                identifier(target, dialect);
                require(std::ranges::find(visible_data, target) !=
                            visible_data.end() &&
                        std::ranges::find(static_data, target) ==
                            static_data.end() &&
                        seen_fields.insert(target).second);
                ci.target = target;
              }
              for (auto &a : irow.at("arguments").array())
                ci.args.push_back(reader.value(
                    a, entry.parameters, visible_data, false, tc.params.size(),
                    false, false, !body.bases.empty()));
              require(ci.value_init == ci.args.empty());
              if (ci.args.size() > 1)
                require(std::ranges::none_of(
                    ci.args, [](const auto &arg) { return arg->direct_init; }));
              tc.inits.push_back(std::move(ci));
            }
            if (is_defaulted || is_deleted)
              require(tc.params.empty() && tc.inits.empty());
            if (!crow.get("body").null()) {
              require(!is_defaulted && !is_deleted);
              tc.body = reader.value(crow.at("body"), entry.parameters,
                                     visible_data, true, tc.params.size(), true,
                                     false, !body.bases.empty(), true, true);
            }
            body.ctors.push_back(std::move(tc));
          }
        }
        if (!record.get("assignments").null()) {
          require(!body.is_union);
          for (auto &arow : record.at("assignments").array()) {
            bool is_defaulted = arow.at("defaulted").boolean();
            bool is_deleted = arow.at("deleted").boolean();
            bool is_noexcept = arow.at("noexcept").boolean();
            auto noexcept_expr =
                exception_spec(arow, is_noexcept, entry.parameters, true, 1);
            ValuePattern constraint_expr;
            if (!arow.get("constraint_expr").null())
              constraint_expr = reader.value(arow.at("constraint_expr"),
                                             entry.parameters, static_data);
            string del_msg;
            if (!arow.get("deletion_message").null()) {
              del_msg = arow.at("deletion_message").str();
              require(is_deleted && dialect.year >= 26);
            }
            require(is_defaulted != is_deleted);
            body.assigns.push_back(
                {site(arow), read_access(arow), arow.at("move").boolean(),
                 arow.at("constexpr").boolean(), is_noexcept, is_defaulted,
                 is_deleted, std::move(del_msg), std::move(noexcept_expr),
                 std::move(constraint_expr)});
          }
        }
        if (!record.get("destructors").null()) {
          for (auto &drow : record.at("destructors").array()) {
            bool is_defaulted = drow.at("defaulted").boolean();
            bool is_deleted = drow.at("deleted").boolean();
            bool is_noexcept = drow.at("noexcept").boolean();
            auto noexcept_expr =
                exception_spec(drow, is_noexcept, entry.parameters, true, 0);
            ValuePattern constraint_expr;
            if (!drow.get("constraint_expr").null())
              constraint_expr = reader.value(drow.at("constraint_expr"),
                                             entry.parameters, static_data);
            ValuePattern body_val;
            if (!drow.get("body").null()) {
              require(!is_defaulted && !is_deleted);
              body_val = reader.value(drow.at("body"), entry.parameters,
                                      visible_data, true, 0, true, false,
                                      !body.bases.empty(), true, true);
            } else {
              require(is_defaulted != is_deleted);
            }
            string del_msg;
            if (!drow.get("deletion_message").null()) {
              del_msg = drow.at("deletion_message").str();
              require(is_deleted && dialect.year >= 26);
            }
            body.dtors.push_back(ClassTemplate::TemplateSpecialDtor{
                site(drow), read_access(drow), drow.at("constexpr").boolean(),
                is_noexcept, is_defaulted, is_deleted, std::move(del_msg),
                std::move(noexcept_expr), std::move(constraint_expr),
                std::move(body_val)});
          }
        }
        if (!record.get("methods").null()) {
          for (auto &mrow : record.at("methods").array()) {
            auto &mname = mrow.at("name").str();
            bool is_conversion = !mrow.get("conversion").null() &&
                                 mrow.at("conversion").boolean();
            bool is_explicit =
                !mrow.get("explicit").null() && mrow.at("explicit").boolean();
            bool is_deleted =
                !mrow.get("deleted").null() && mrow.at("deleted").boolean();
            string del_msg;
            if (!mrow.get("deletion_message").null()) {
              del_msg = mrow.at("deletion_message").str();
              require(is_deleted && dialect.year >= 26);
            }
            ValuePattern explicit_expr;
            if (!mrow.get("explicit_expr").null()) {
              require(!is_explicit);
              explicit_expr = reader.value(mrow.at("explicit_expr"),
                                           entry.parameters, static_data);
            }
            bool is_static = mrow.at("static").boolean();
            bool is_const = mrow.at("const").boolean();
            bool is_constexpr = mrow.at("constexpr").boolean();
            bool is_consteval = mrow.at("consteval").boolean();
            bool is_noexcept = mrow.at("noexcept").boolean();
            ValuePattern constraint_expr;
            if (!mrow.get("constraint_expr").null())
              constraint_expr = reader.value(mrow.at("constraint_expr"),
                                             entry.parameters, static_data);
            K ref_qualifier = K::Void;
            if (!mrow.get("ref").null()) {
              auto &rk = mrow.at("ref").str();
              require(!is_static && (rk == "lvalue" || rk == "rvalue"));
              ref_qualifier = rk == "rvalue" ? K::RRef : K::Ref;
            }
            if (is_conversion)
              require(mname.empty() && !is_static);
            else {
              identifier(mname, dialect, true);
              require(!is_explicit && !explicit_expr &&
                      !(is_static && mname.starts_with("operator") &&
                        !(dialect.year >= 23 &&
                          (mname == "operator()" || mname == "operator[]"))));
            }
            require(!(is_static && is_const) &&
                    !(is_constexpr && is_consteval));
            auto mresult =
                declaration.return_type(mrow, entry.parameters, site(mrow),
                                        !is_conversion, is_conversion);
            ClassTemplate::TemplateMethod tm{mname,
                                             site(mrow),
                                             std::move(mresult),
                                             {},
                                             {},
                                             read_access(mrow),
                                             is_static,
                                             is_const,
                                             is_constexpr,
                                             is_consteval,
                                             is_noexcept,
                                             is_conversion,
                                             is_explicit,
                                             is_deleted,
                                             std::move(del_msg),
                                             ref_qualifier,
                                             std::move(explicit_expr),
                                             {},
                                             std::move(constraint_expr)};
            bool allow_object = !is_static && !is_const &&
                                ref_qualifier == K::Void && !is_conversion;
            declaration.parameters(mrow, entry.parameters, tm.params,
                                   allow_object ? ParameterForm::ExplicitObject
                                                : ParameterForm::Ordinary);
            if (is_conversion)
              require(tm.params.empty());
            bool has_object_param =
                !tm.params.empty() && tm.params[0].is_object_param;
            bool implicit_obj = !is_static && !has_object_param;
            tm.noexcept_expr =
                exception_spec(mrow, is_noexcept, entry.parameters,
                               implicit_obj, tm.params.size());
            if (is_deleted) {
              require(mrow.get("return_expr").null());
            } else {
              tm.return_expr = reader.value(
                  mrow.at("return_expr"), entry.parameters,
                  implicit_obj ? visible_data : static_data, true,
                  tm.params.size(), true, false,
                  implicit_obj && !body.bases.empty(), implicit_obj, true);
            }
            body.methods.push_back(std::move(tm));
          }
        }
        if (!record.get("member_templates").null()) {
          for (auto &mtrow : record.at("member_templates").array()) {
            auto &mtname = mtrow.at("name").str();
            identifier(mtname, dialect);
            bool is_static = mtrow.at("static").boolean();
            bool is_const = mtrow.at("const").boolean();
            bool is_constexpr = mtrow.at("constexpr").boolean();
            bool is_consteval = mtrow.at("consteval").boolean();
            bool is_noexcept = mtrow.at("noexcept").boolean();
            require(!(is_static && is_const) &&
                    !(is_constexpr && is_consteval));
            K ref_qualifier = K::Void;
            if (!mtrow.get("ref").null()) {
              auto &rk = mtrow.at("ref").str();
              require(!is_static && (rk == "lvalue" || rk == "rvalue"));
              ref_qualifier = rk == "rvalue" ? K::RRef : K::Ref;
            }
            ClassTemplate::TemplateMemberTemplate mt;
            mt.name = mtname;
            mt.location = site(mtrow);
            mt.access = read_access(mtrow);
            mt.is_static = is_static;
            mt.is_const = is_const;
            mt.is_constexpr = is_constexpr;
            mt.is_consteval = is_consteval;
            mt.is_noexcept = is_noexcept;
            mt.ref_qualifier = ref_qualifier;
            FileSet inner_names;
            auto combined_params =
                declaration.template_head(mtrow.at("template_parameters"),
                                          inner_names, true, entry.parameters);
            mt.template_params.assign(combined_params.begin() +
                                          entry.parameters.size(),
                                      combined_params.end());
            mt.result = declaration.return_type(mtrow, combined_params,
                                                site(mtrow), true);
            if (!mtrow.get("constraint_expr").null())
              mt.constraint_expr = reader.value(mtrow.at("constraint_expr"),
                                                combined_params, static_data);
            auto cur_method_pack =
                declaration.parameters(mtrow, combined_params, mt.params,
                                       ParameterForm::MemberTemplate);
            mt.noexcept_expr =
                exception_spec(mtrow, is_noexcept, combined_params, !is_static,
                               mt.params.size(), cur_method_pack);
            mt.return_expr = reader.value(
                mtrow.at("return_expr"), combined_params,
                !is_static ? visible_data : static_data, true, mt.params.size(),
                true, false, !is_static && !body.bases.empty(), !is_static,
                true, cur_method_pack);
            body.member_templates.push_back(std::move(mt));
          }
        }
        if (!record.get("nested_classes").null()) {
          for (auto &nrow : record.at("nested_classes").array()) {
            auto &nname = nrow.at("name").str();
            identifier(nname, dialect);
            body.nested_classes.push_back(
                {nname, site(nrow),
                 nrow.get("record_location").null()
                     ? site(nrow)
                     : site(nrow, "record_location"),
                 read_access(nrow),
                 std::make_shared<ClassTemplate>(
                     self_rc(self_rc, nrow.at("record"), depth + 1))});
          }
        }
        return body;
      };
      reader.class_context = true;
      entry.record = read_class(read_class, row.at("record"), 0);
      reader.class_context = false;
    } else if (!row.get("variable").null()) {
      require(row.get("target").null() && row.get("concept").null());
      auto &vrow = row.at("variable");
      entry.variable = VariableTemplate{
          reader.constant_type(vrow, entry.parameters, entry.declaration),
          reader.value(vrow.at("value"), entry.parameters),
          vrow.at("inline").boolean()};
    } else if (!row.get("concept").null() && row.at("concept").boolean()) {
      require(row.get("target").null() && row.get("record").null() &&
              row.get("variable").null() && row.get("function").null() &&
              entry.constraint);
      entry.is_concept = true;
    } else if (!row.get("function").null()) {
      require(row.get("target").null() && row.get("record").null() &&
              row.get("variable").null() && row.get("concept").null());
      auto &frow = row.at("function");
      bool is_constexpr = frow.at("constexpr").boolean();
      bool is_consteval = frow.at("consteval").boolean();
      bool is_inline = frow.at("inline").boolean();
      bool is_noexcept = frow.at("noexcept").boolean();
      bool is_deleted =
          !frow.get("deleted").null() && frow.at("deleted").boolean();
      entry.forward = !frow.get("declaration_only").null() &&
                      frow.at("declaration_only").boolean();
      require(!(entry.forward && is_deleted));
      string del_msg;
      if (!frow.get("deletion_message").null()) {
        del_msg = frow.at("deletion_message").str();
        require(is_deleted && dialect.year >= 26);
      }
      require(!(is_constexpr && is_consteval));
      FunctionTemplate ft;
      ft.result = reader.return_type(frow, entry.parameters, entry.declaration);
      auto cur_method_pack = reader.parameters(
          frow, entry.parameters, ft.params, ParameterForm::FreeTemplate);
      if (entry.forward || is_deleted) {
        require(frow.get("return_expr").null());
      } else {
        ft.return_expr = reader.value(frow.at("return_expr"), entry.parameters,
                                      {}, false, ft.params.size(), true, false,
                                      false, false, false, cur_method_pack);
      }
      if (!frow.get("trailing_constraint").null())
        ft.trailing_constraint =
            reader.value(frow.at("trailing_constraint"), entry.parameters, {},
                         false, ft.params.size(), false, false, false, false,
                         false, cur_method_pack);
      ft.is_constexpr = is_constexpr;
      ft.is_consteval = is_consteval;
      ft.is_inline = is_inline;
      ft.is_noexcept = is_noexcept;
      ft.is_deleted = is_deleted;
      ft.deletion_message = std::move(del_msg);
      if (!frow.get("noexcept_expr").null()) {
        require(!is_noexcept);
        ft.noexcept_expr =
            reader.value(frow.at("noexcept_expr"), entry.parameters, {}, false,
                         ft.params.size(), false, false, false, false, false,
                         cur_method_pack);
      }
      entry.function = std::move(ft);
    } else
      entry.target = reader.pattern(row.at("target"), entry.parameters);
    result.templates.push_back(std::move(entry));
  }
  auto read_parameters = [&](const Json &row, vector<Parameter> &params,
                             size_t inherited = 0) {
    auto count = row.at("parameters").array().size();
    require(inherited <= count);
    Parameters visible_params;
    FileSet names;
    bool saw_default = false;
    for (auto &p : row.at("parameters").array()) {
      auto &id = p.at("name").str();
      if (!id.empty()) {
        identifier(id, dialect);
        require(names.insert(id).second);
      }
      Parameter item{id, site(p), type(p.at("type"))};
      TemplateParameter tp{id};
      tp.value_type = "int";
      visible_params.push_back(std::move(tp));
      if (!p.get("object").null()) {
        item.is_object_param = p.at("object").boolean();
        require(!item.is_object_param);
      }
      if (!p.get("default_expression").null()) {
        require(p.get("default_initializer").null());
        item.has_default = true;
        item.default_expr = reader.value(p.at("default_expression"), {});
      } else if (!p.get("default_initializer").null()) {
        auto &text = p.at("default_initializer").str();
        require(!text.empty() && text.size() <= 2 * Object::max_bytes &&
                text.size() % 2 == 0 &&
                text.find_first_not_of("0123456789abcdef") == string::npos);
        item.has_default = true;
        item.default_bytes = unhex(text);
      }
      if (params.size() >= count - inherited)
        require(!item.has_default);
      else if (item.has_default)
        saw_default = true;
      else
        require(!saw_default);
      params.push_back(std::move(item));
    }
    return visible_params;
  };
  if (auto &changes = stored.get("partition_functions"); !changes.null()) {
    require(has_partition && !changes.array().empty());
    for (auto &row : changes.array()) {
      auto &id = row.at("name").str();
      qualified_identifier(id, dialect);
      auto inherited = row.at("inherited_defaults").integer();
      require(inherited >= 0);
      FunctionUpdate update{id,
                            site(row, "declaration"),
                            site(row),
                            {},
                            size_t(inherited),
                            row.at("definition").boolean(),
                            row.at("publish").boolean()};
      read_parameters(row, update.parameters, update.inherited_defaults);
      require(update.definition || update.publish ||
              std::ranges::any_of(update.parameters, &Parameter::has_default));
      result.function_updates.push_back(std::move(update));
    }
  }
  for (auto &row : stored.at("functions").array()) {
    bool c_link = !row.get("c_link").null() && row.at("c_link").boolean();
    bool is_deleted = !row.get("deleted").null() && row.at("deleted").boolean();
    string deletion_message;
    if (!row.get("deletion_message").null()) {
      deletion_message = row.at("deletion_message").str();
      require(is_deleted && dialect.year >= 26);
    }
    bool is_defaulted =
        !row.get("defaulted").null() && row.at("defaulted").boolean();
    bool is_constexpr =
        !row.get("constexpr").null() && row.at("constexpr").boolean();
    bool is_consteval =
        !row.get("consteval").null() && row.at("consteval").boolean();
    bool is_inline = !row.get("inline").null() && row.at("inline").boolean();
    require(!is_consteval || is_constexpr);
    vector<string> hidden_in;
    if (!row.get("hidden_in").null()) {
      require(is_defaulted);
      for (auto &h : row.at("hidden_in").array()) {
        auto &hname = h.str();
        require(!hname.empty());
        hidden_in.push_back(hname);
      }
    }
    string ordering;
    if (!row.get("ordering").null()) {
      ordering = row.at("ordering").str();
      require(is_defaulted &&
              (ordering == "strong_ordering" || ordering == "weak_ordering" ||
               ordering == "partial_ordering"));
    }
    Signature f{qualified(row, !c_link),
                site(row),
                type(row.at("result")),
                {},
                row.at("exported").boolean(),
                row.at("defined").boolean(),
                row.at("variadic").boolean(),
                row.at("noexcept").boolean(),
                row.at("explicit_noexcept").boolean(),
                row.at("noreturn").boolean(),
                read_vector_call(row, row.at("variadic").boolean()),
                c_link,
                is_deleted,
                std::move(deletion_message),
                is_defaulted,
                is_constexpr,
                is_consteval,
                is_inline,
                {},
                std::move(hidden_in),
                std::move(ordering)};
    f.dll_import =
        !row.get("dllimport").null() && row.at("dllimport").boolean();
    require(!f.dll_import || (!f.is_consteval && !f.is_deleted &&
                              (!f.defined || f.is_inline || f.is_constexpr)));
    if (f.is_defaulted)
      require((unqualified(f.name) == "operator==" ||
               (unqualified(f.name) == "operator<=>" && !f.ordering.empty())) &&
              !f.variadic && !f.c_link &&
              row.at("parameters").array().size() == 2 &&
              f.deletion_message.empty());
    require(!f.is_deleted || f.defined);
    require(!f.no_throw || f.explicit_noexcept || f.is_defaulted);
    auto visible_params = read_parameters(row, f.parameters);
    if (!row.get("return_expr").null()) {
      require(f.defined && !f.is_deleted && !f.is_defaulted && !f.variadic &&
              !f.c_link && (is_constexpr || is_consteval || is_inline));
      f.return_expr = reader.value(row.at("return_expr"), visible_params, {},
                                   false, 0, true, true);
    }
    require(!(is_constexpr || is_consteval || is_inline) || f.is_defaulted ||
            bool(f.return_expr));
    f.order = read_order(row);
    result.functions.push_back(std::move(f));
  }
  if (auto &global = stored.get("global_module"); !global.null()) {
    FileSet names;
    for (auto &item : global.at("names").array()) {
      auto &id = item.str();
      require((result.records.contains(id) || result.enums.contains(id) ||
               result.objects.contains(id)) &&
              names.insert(id).second);
      result.global_names.push_back(id);
    }
    // Only the function and template positions have been read so far.
    // A using-declaration's introduction cannot be a global attachment.
    std::unordered_set<unsigned> seen;
    for (auto &item : global.at("overloads").array()) {
      auto order = item.integer();
      require(order > 0 && size_t(order) <= count &&
              positions.contains(unsigned(order)) &&
              seen.insert(unsigned(order)).second);
      result.global_overloads.push_back(unsigned(order));
    }
  }
  if (!stored.get("using_directives").null())
    for (auto &row : stored.at("using_directives").array()) {
      auto &sp = row.at("space").str();
      auto &target = row.at("target").str();
      require((sp.empty() || result.spaces.contains(sp)) && !target.empty() &&
              result.spaces.contains(target));
      result.using_directives.push_back({sp, target, site(row)});
    }
  if (!stored.get("using_enums").null())
    for (auto &row : stored.at("using_enums").array()) {
      auto &sp = row.at("space").str();
      auto &ename = row.at("enum").str();
      require((sp.empty() || result.spaces.contains(sp)) && !ename.empty());
      if (!result.enums.contains(ename)) {
        require(has_partition);
        qualified_identifier(ename, dialect);
      }
      result.using_enums.push_back(
          {sp, ename, site(row), row.at("exported").boolean()});
    }
  if (!stored.get("using_declarations").null())
    for (auto &row : stored.at("using_declarations").array()) {
      auto id = qualified(row);
      auto &target = row.at("target").str();
      auto &kind = row.at("kind").str();
      require(!target.empty() &&
              (kind == "type" || kind == "object" || kind == "enumerator" ||
               kind == "function" || kind == "template"));
      UsingDeclaration u{id, target, kind, site(row),
                         row.at("exported").boolean()};
      if (!row.get("partition_declaration").null() ||
          !row.get("occurrence").null()) {
        require(has_partition && (kind == "function" || kind == "template") &&
                id != target && row.get("entity").null());
        u.partition_declaration = site(row, "partition_declaration");
        u.order = read_order(row);
        auto occurrence = row.at("occurrence").integer();
        require(u.order && occurrence > 0);
        u.entity = unsigned(occurrence);
      } else if (!row.get("entity").null() || !row.get("order").null()) {
        require((kind == "function" || kind == "template") && id != target);
        u.order = read_order(row);
        auto entity = row.at("entity").integer();
        require(entity > 0 && size_t(entity) < u.order);
        u.entity = unsigned(entity);
        auto selected = [&](const auto &item) {
          return item.order == u.entity && item.name == target;
        };
        require(kind == "function"
                    ? std::ranges::any_of(result.functions, selected)
                    : std::ranges::any_of(result.templates, selected));
      }
      result.using_declarations.push_back(std::move(u));
    }
  require(positions.empty() || positions.size() == count);
  return result;
}
} // namespace cf::front
