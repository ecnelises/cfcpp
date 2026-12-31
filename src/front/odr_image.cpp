#include "base/image_target.hpp"
#include "front/odr.hpp"
#include <bit>
#include <climits>

namespace cf::front {
namespace {
// Source-map site numbers are local to a compiler invocation.
Json location(const Loc &loc) {
  return {{"file", loc.file.str()}, {"line", loc.line}, {"column", loc.column}};
}

int natural(const Json &value) {
  int n = value.integer();
  if (n < 0)
    throw std::runtime_error("negative index in definition evidence");
  return n;
}

unsigned occurrence(const Json &value) {
  auto n = value.number();
  if (n <= 0 || n > UINT_MAX)
    throw std::runtime_error("invalid template-id occurrence");
  return unsigned(n);
}

Loc location(const Json &value) {
  return {value.at("file").str(), natural(value.at("line")),
          natural(value.at("column"))};
}
} // namespace

Json DefinitionIndex::image(const CompileRequest &request) const {
  Json::Object records, choices;
  for (const auto &[key, d] : definitions) {
    // Persist only observed bindings. A '<' could also be a comparison.
    auto sites = [&](const DefaultSyntax::Sites &list) {
      Json::Array result;
      for (auto [position, id] : list)
        if (d.arguments.contains(id))
          result.emplace_back(Json::Array{int64_t(position), id});
      return result;
    };
    auto defaults = [&](const vector<DefaultUse> &list) {
      Json::Array result;
      for (const auto &use : list)
        result.emplace_back(Json{{"use", location(use.use)},
                                 {"callee", use.callee},
                                 {"parameter", int64_t(use.parameter)},
                                 {"default", location(use.syntax.loc)},
                                 {"tokens", use.syntax.tokens},
                                 {"sites", sites(use.syntax.sites)},
                                 {"template", use.template_default},
                                 {"binding", use.binding},
                                 {"local", use.local}});
      return result;
    };
    Json::Array arguments, uses;
    for (const auto &[id, list] : d.arguments)
      arguments.emplace_back(Json{{"id", id}, {"defaults", defaults(list)}});
    for (const auto &use : d.uses)
      uses.emplace_back(Json{{"kind", int(use.kind)},
                             {"location", location(use.loc)},
                             {"name", use.name},
                             {"identity", use.identity},
                             {"local", use.local}});
    Json row{{"name", d.name},
             {"location", location(d.loc)},
             {"tokens", d.tokens},
             {"type", d.type},
             {"attached", d.attached},
             {"uses", std::move(uses)},
             {"defaults", defaults(d.defaults)},
             {"sites", sites(d.sites)},
             {"arguments", std::move(arguments)}};
    if (d.characteristic) {
      Json::Array sequence;
      for (const auto &member : *d.characteristic)
        sequence.emplace_back(member);
      row["characteristic"] = std::move(sequence);
    }
    if (d.layout.size) {
      Json::Array fields, slots;
      for (const auto &f : d.layout.fields) {
        fields.emplace_back(Json::Array{f.offset, f.shift, f.width, f.link});
        if (f.vbtable_index)
          slots.emplace_back(f.vbtable_index);
      }
      row["layout"] = Json{{"size", d.layout.size},
                           {"alignment", d.layout.alignment},
                           {"base_size", d.layout.base_size},
                           {"fields", std::move(fields)}};
      if (!slots.empty())
        row["layout"]["vbtable"] = std::move(slots);
    }
    records.emplace(key, std::move(row));
  }
  for (const auto &[key, s] : selections)
    choices.emplace(key, Json{{"use", location(s.use)},
                              {"declaration", location(s.declaration)},
                              {"symbol", s.symbol},
                              {"local", s.local},
                              {"owner", s.owner},
                              {"subobject", s.subobject},
                              {"operation", int(s.operation)},
                              {"declared", s.declared}});
  return request.dialect.describe({{"format", "cfcpp.odr/1"},
                                   {"target", request.target.name()},
                                   {"freestanding", request.freestanding},
                                   {"contracts", int(request.contracts)},
                                   {"source", request.inputs.front()},
                                   {"definitions", std::move(records)},
                                   {"selections", std::move(choices)}});
}

void DefinitionIndex::read(const CompileRequest &request, const string &path) {
  Loc loc{path, 1, 1};
  if (request.dependencies)
    request.dependencies->push_back({path});
  auto data = request.project.json(path);
  if (!data)
    fail(loc, data.error().what(), "E.odr.image");
  try {
    const auto &image = *data;
    if (image.at("format").str() != "cfcpp.odr/1")
      fail(loc, "unsupported definition index format", "E.odr.image");
    if (image_target_name(image) != request.target.name())
      fail(loc, "definition index target mismatch", "E.odr.target");
    auto dialect = Dialect::from_ir(image);
    if (!dialect || *dialect != request.dialect ||
        image.get("standard").null() ||
        image.at("freestanding").boolean() != request.freestanding ||
        image.at("contracts").integer() != int(request.contracts))
      fail(loc, "incompatible definition index language mode", "E.odr.dialect");
    if (image.at("source").str().empty())
      fail(loc, "missing source in definition index", "E.odr.image");
    for (const auto &[key, value] : image.at("definitions").object()) {
      Definition d;
      d.name = value.at("name").str();
      d.loc = location(value.at("location"));
      d.tokens = value.at("tokens").str();
      d.type = value.at("type").str();
      d.attached = value.at("attached").boolean();
      if (auto &layout = value.get("layout"); !layout.null()) {
        auto &r = d.layout;
        r.size = natural(layout.at("size"));
        r.alignment = natural(layout.at("alignment"));
        r.base_size = natural(layout.at("base_size"));
        if ((!key.starts_with("type:") && !key.starts_with("layout:")) ||
            !r.size || !r.base_size || r.base_size > r.size ||
            r.alignment > 4096 || !std::has_single_bit(unsigned(r.alignment)))
          fail(loc, "invalid record layout in index", "E.odr.image");
        for (auto &entry : layout.at("fields").array()) {
          auto &f = entry.array();
          if (f.size() != 4)
            fail(loc, "invalid field layout in index", "E.odr.image");
          auto &field = r.fields.emplace_back(natural(f[0]), natural(f[1]),
                                              natural(f[2]), natural(f[3]));
          if (field.offset > r.size || field.shift > 63 ||
              (!field.width && field.shift) ||
              (field.link && field.link > r.size - 8))
            fail(loc, "invalid field position in index", "E.odr.image");
        }
        if (auto &vb = layout.get("vbtable"); !vb.null()) {
          // The virtual-base prefix is in construction order. Its
          // vbtable slots form a permutation, all reached via one vbptr.
          const auto &slots = vb.array();
          if (!request.target.windows_x64() ||
              request.target.abi != Target::MSVC || slots.empty() ||
              slots.size() > r.fields.size())
            fail(loc, "invalid vbtable in index", "E.odr.image");
          vector<bool> used(slots.size());
          int link = r.fields.front().link;
          for (size_t i = 0; i < slots.size(); ++i) {
            auto &field = r.fields[i];
            int slot = natural(slots[i]);
            if (field.link != link || link > r.base_size - 8 ||
                field.offset < r.base_size || field.width || slot == 0 ||
                size_t(slot) > slots.size() || used[slot - 1])
              fail(loc, "invalid vbtable slot in index", "E.odr.image");
            used[slot - 1] = true;
            field.vbtable_index = slot;
          }
        }
        // Only a Microsoft virtual base can be placed at the end of
        // its enclosing object without requiring another byte.
        for (auto &field : r.fields)
          if (field.offset == r.size && !field.vbtable_index)
            fail(loc, "invalid field position in index", "E.odr.image");
      } else if (key.starts_with("layout:"))
        fail(loc, "missing record layout in index", "E.odr.image");
      if (auto &sequence = value.get("characteristic"); !sequence.null()) {
        if (!d.layout.size || !d.tokens.empty() ||
            (d.type != "class" && d.type != "union"))
          fail(loc, "invalid injected definition in index", "E.odr.image");
        auto &members = d.characteristic.emplace();
        for (const auto &member : sequence.array()) {
          if (member.str().empty())
            fail(loc, "empty member description in index", "E.odr.image");
          members.push_back(member.str());
        }
        if (members.size() < d.layout.fields.size())
          fail(loc, "missing member description in index", "E.odr.image");
      }
      if (key.empty() || d.name.empty())
        fail(loc, "unnamed definition in index", "E.odr.image");
      for (const auto &use : value.at("uses").array()) {
        int kind = natural(use.at("kind"));
        if (kind > Use::Enumerator)
          fail(loc, "unknown name use in index", "E.odr.image");
        d.uses.push_back({Use::Kind(kind), location(use.at("location")),
                          use.at("name").str(), use.at("identity").str(),
                          use.at("local").boolean()});
      }
      auto sites = [&](const Json &item) {
        DefaultSyntax::Sites result;
        for (const auto &entry : item.at("sites").array()) {
          auto &pair = entry.array();
          if (pair.size() != 2)
            fail(loc, "invalid occurrence in index", "E.odr.image");
          auto position = size_t(natural(pair[0]));
          if (!result.empty() && position <= result.back().first)
            fail(loc, "unordered occurrences in index", "E.odr.image");
          result.emplace_back(position, occurrence(pair[1]));
        }
        return result;
      };
      auto defaults = [&](const Json &item, bool nested) {
        vector<DefaultUse> result;
        for (const auto &use : item.at("defaults").array()) {
          auto position = size_t(natural(use.at("parameter")));
          bool pattern = use.at("template").boolean();
          if (nested && (!pattern || (!result.empty() &&
                                      result.back().parameter >= position)))
            fail(loc, "invalid template default in index", "E.odr.image");
          result.push_back({location(use.at("use")),
                            use.at("callee").str(),
                            position,
                            {location(use.at("default")),
                             use.at("tokens").str(), sites(use)},
                            pattern,
                            use.at("binding").str(),
                            use.at("local").boolean()});
        }
        return result;
      };
      d.sites = sites(value);
      d.defaults = defaults(value, false);
      for (auto &entry : value.at("arguments").array()) {
        auto id = occurrence(entry.at("id"));
        if (!d.arguments.try_emplace(id, defaults(entry, true)).second)
          fail(loc, "duplicate occurrence in index", "E.odr.image");
      }
      // Walk the edges once. Do not expand shared defaults into trees.
      vector<unsigned> pending;
      auto enqueue = [&](const DefaultSyntax::Sites &list) {
        for (auto &item : list)
          pending.push_back(item.second);
      };
      enqueue(d.sites);
      for (auto &use : d.defaults)
        enqueue(use.syntax.sites);
      std::unordered_set<unsigned> seen;
      for (size_t i = 0; i < pending.size(); ++i) {
        auto id = pending[i];
        if (!seen.insert(id).second)
          continue;
        auto it = d.arguments.find(id);
        if (it == d.arguments.end())
          fail(loc, "missing template-id in index", "E.odr.image");
        for (auto &use : it->second)
          enqueue(use.syntax.sites);
      }
      if (seen.size() != d.arguments.size())
        fail(loc, "unused template-id in index", "E.odr.image");
      merge(key, std::move(d));
    }
    for (const auto &[key, s] : image.at("selections").object()) {
      auto op = natural(s.at("operation"));
      if (key.empty() || op > int(Operation::MoveAssign))
        fail(loc, "invalid subobject selection in index", "E.odr.image");
      merge(key, Selection{location(s.at("use")), location(s.at("declaration")),
                           s.at("symbol").str(), s.at("local").boolean(),
                           s.at("owner").str(), s.at("subobject").str(),
                           Operation(op), s.at("declared").boolean()});
    }
  } catch (const Error &) {
    throw;
  } catch (const std::runtime_error &error) {
    fail(loc, error.what(), "E.odr.image");
  }
}
} // namespace cf::front
