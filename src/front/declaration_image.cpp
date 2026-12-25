#include "front/modules.hpp"

namespace cf::front {
namespace {
using Description = ModuleDeclarations::Type;

Json site(Loc loc) {
  loc.site = 0;
  return loc.json();
}

Json describe(const Description &type) {
  Json::Array layers;
  for (auto &layer : type.layers) {
    auto kind = layer.kind == K::Ptr   ? "pointer"
                : layer.kind == K::Ref ? "lvalue-reference"
                                       : "rvalue-reference";
    layers.emplace_back(Json{
        {"kind", kind}, {"const", layer.constant}, {"volatile", layer.vol}});
  }
  return {{"base", type.base},
          {"const", type.constant},
          {"volatile", type.vol},
          {"layers", std::move(layers)}};
}

void require(bool valid) {
  if (!valid)
    throw std::runtime_error("invalid module declaration");
}

Loc site(const Json &row) {
  auto &value = row.at("location");
  Loc loc{value.at("file").str(), value.at("line").integer(),
          value.at("column").integer()};
  require(!loc.file.empty() && !loc.file.contains('\0') && loc.line >= 0 &&
          loc.column >= 0);
  return loc;
}

Description type(const Json &row) {
  Description result{row.at("base").str(), row.at("const").boolean(),
                     row.at("volatile").boolean()};
  auto &layers = row.at("layers").array();
  require(layers.size() <= ModuleDeclarations::max_layers);
  for (auto &layer : layers) {
    auto &kind = layer.at("kind").str();
    require(kind == "pointer" || kind == "lvalue-reference" ||
            kind == "rvalue-reference");
    result.layers.push_back({kind == "pointer"            ? K::Ptr
                             : kind == "lvalue-reference" ? K::Ref
                                                          : K::RRef,
                             layer.at("const").boolean(),
                             layer.at("volatile").boolean()});
  }
  return result;
}

// Check spelling only. In particular, no qualified name may inject
// a source fragment or escape the provider's namespace.
void identifier(const string &id, const Dialect &dialect) {
  require(!id.empty() && !keyword(id));
  try {
    auto words = lex(id, {}, dialect);
    // The lexer terminates a source file with a newline.
    require(words.size() == 2 && words.back().kind == Kind::Newline &&
            words.front().id() && words.front().text == id);
  } catch (const Error &) {
    throw std::runtime_error("invalid identifier in module declaration");
  }
}
} // namespace

Json ModuleDeclarations::json() const {
  Json::Array dependencies, namespaces, types, declarations;
  for (auto &edge : imports)
    dependencies.emplace_back(Json{{"name", edge.name},
                                   {"location", site(edge.location)},
                                   {"reexport", edge.reexport}});
  for (auto &[name, space] : spaces)
    namespaces.emplace_back(Json{{"name", name},
                                 {"location", site(space.location)},
                                 {"exported", space.exported},
                                 {"imported", space.imported}});
  for (auto &[name, alias] : aliases)
    types.emplace_back(Json{{"name", name},
                            {"location", site(alias.location)},
                            {"target", describe(alias.target)},
                            {"exported", alias.exported}});
  for (auto &f : functions) {
    Json::Array params;
    for (auto &p : f.parameters)
      params.emplace_back(Json{{"name", p.name},
                               {"location", site(p.location)},
                               {"type", describe(p.type)}});
    declarations.emplace_back(Json{{"name", f.name},
                                   {"location", site(f.location)},
                                   {"result", describe(f.result)},
                                   {"parameters", std::move(params)},
                                   {"exported", f.exported},
                                   {"defined", f.defined},
                                   {"variadic", f.variadic},
                                   {"noexcept", f.no_throw},
                                   {"explicit_noexcept", f.explicit_noexcept},
                                   {"noreturn", f.no_return}});
  }
  return {{"format", "cfcpp.declarations/1"},
          {"location", site(location)},
          {"imports", std::move(dependencies)},
          {"namespaces", std::move(namespaces)},
          {"aliases", std::move(types)},
          {"functions", std::move(declarations)}};
}

ModuleDeclarations ModuleDeclarations::read(const Json &stored,
                                            const string &name,
                                            const Dialect &dialect) {
  require(stored.at("format").str() == "cfcpp.declarations/1");
  size_t start = 0;
  for (;;) {
    auto dot = name.find('.', start);
    auto part = name.substr(start, dot - start);
    identifier(part, dialect);
    require(part != "import" && part != "module");
    if (dot == string::npos)
      break;
    start = dot + 1;
  }
  ModuleDeclarations result;
  result.location = site(stored);
  for (auto &edge : stored.at("imports").array()) {
    auto &id = edge.at("name").str();
    require(!id.empty() && id != name);
    result.imports.push_back({id, site(edge), edge.at("reexport").boolean()});
  }
  auto qualified = [&](const Json &row) {
    auto &id = row.at("name").str();
    auto split = id.rfind("::");
    if (split == string::npos)
      identifier(id, dialect);
    else {
      require(result.spaces.contains(id.substr(0, split)));
      identifier(id.substr(split + 2), dialect);
    }
    return id;
  };
  for (auto &row : stored.at("namespaces").array()) {
    auto id = qualified(row);
    require(result.spaces
                .emplace(id, Space{site(row), row.at("exported").boolean(),
                                   row.at("imported").boolean()})
                .second);
  }
  for (auto &row : stored.at("aliases").array()) {
    auto id = qualified(row);
    require(result.aliases
                .emplace(id, Alias{site(row), type(row.at("target")),
                                   row.at("exported").boolean()})
                .second);
  }
  for (auto &row : stored.at("functions").array()) {
    Signature f{qualified(row),
                site(row),
                type(row.at("result")),
                {},
                row.at("exported").boolean(),
                row.at("defined").boolean(),
                row.at("variadic").boolean(),
                row.at("noexcept").boolean(),
                row.at("explicit_noexcept").boolean(),
                row.at("noreturn").boolean()};
    require(!f.no_throw || f.explicit_noexcept);
    FileSet names;
    for (auto &p : row.at("parameters").array()) {
      auto &id = p.at("name").str();
      if (!id.empty()) {
        identifier(id, dialect);
        require(names.insert(id).second);
      }
      f.parameters.push_back({id, site(p), type(p.at("type"))});
    }
    result.functions.push_back(std::move(f));
  }
  return result;
}
} // namespace cf::front
