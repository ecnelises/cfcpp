#include "base/lifetime.hpp"
#include "base/utf8.hpp"

namespace cf {
void LifetimeTrace::reset() {
  log.clear();
  storage.clear();
  overflow = false;
}
bool LifetimeTrace::full() {
  if (log.size() < limit)
    return false;
  overflow = true;
  return true;
}
uint32_t LifetimeTrace::schedule(const Loc &loc, const string &type,
                                 bool extended) {
  if (full())
    return 0;
  log.push_back(
      {extended ? Kind::RangeScope : Kind::FullExpression, loc, type});
  return uint32_t(log.size());
}
void LifetimeTrace::ended(uint32_t site, uint64_t step) {
  if (!site || site > log.size() || full())
    return;
  const auto &decision = log[site - 1];
  log.push_back({Kind::End, decision.loc, decision.type, site, step});
}
void LifetimeTrace::return_read(const Loc &loc, uint64_t step, int32_t value) {
  if (!full())
    log.push_back({Kind::ReturnRead, loc, "i32", 0, step, value});
}
namespace {
string type_name(string_view id) {
  // A hand-written image can use another spelling. Observation must
  // never turn a guest result into a decoder failure.
  if (id.size() % 2 == 0 &&
      id.find_first_not_of("0123456789abcdef") == string_view::npos) {
    auto name = unhex(id);
    if (valid_utf8(name))
      return name;
  }
  return string(id);
}

void describe_object(Json &row, const LifetimeTrace::Object &object) {
  using enum LifetimeTrace::Action;
  string_view kind = "object.begin", rule = "basic.life", operation;
  switch (object.action) {
  case New:
    operation = "new";
    break;
  case Placement:
    operation = "placement-new";
    break;
  case Construct:
    operation = "construct-at";
    break;
  case Start:
    operation = "start-lifetime-as";
    rule = "obj.lifetime";
    break;
  case Destroy:
    kind = "object.end";
    operation = "destroy";
    break;
  case Launder:
    kind = "pointer.launder";
    operation = "launder";
    rule = "ptr.launder";
    break;
  case Stale:
    kind = "pointer.stale";
    operation = "access";
    break;
  }
  row["kind"] = kind;
  row["operation"] = operation;
  row["rule"] = rule;
  row["storage"] = object.storage;
  row["offset"] = to_string(object.offset);
  row["bytes"] = to_string(object.bytes);
  row["generation"] = object.current;
  if (object.previous)
    row["previous_generation"] = object.previous;
  if (!object.previous_type.empty()) {
    row["previous_type"] = object.previous_type;
    row["transparent"] = object.previous == object.current;
  }
}
} // namespace

void LifetimeTrace::observe(const Loc &loc, uint64_t step, uint64_t owner,
                            string_view type, Object object,
                            string_view previous_type) {
  if (full())
    return;
  auto &slot = storage.try_emplace(owner, Storage{uint32_t(storage.size() + 1)})
                   .first->second;
  object.storage = slot.id;
  object.previous_type = type_name(previous_type);
  auto action = object.action;
  log.push_back({Kind::Object, loc, type_name(type), slot.last, step, 0,
                 std::move(object)});
  if (action != Action::Launder && action != Action::Stale)
    slot.last = uint32_t(log.size());
}

Json LifetimeTrace::json(const Dialect &dialect) const {
  Json::Array list;
  for (auto &event : log) {
    Json row{{"id", int64_t(list.size() + 1)},
             {"location", event.loc.json()},
             {"type", event.type}};
    if (event.step) {
      row["phase"] = "vm";
      row["step"] = to_string(event.step);
      if (event.kind == Kind::Object) {
        describe_object(row, event.object);
        if (event.cause)
          row["cause"] = event.cause;
      } else if (event.kind == Kind::End) {
        row["kind"] = "lifetime.end";
        row["cause"] = event.cause;
      } else {
        row["kind"] = "return.read";
        row["decimal"] = to_string(event.value);
      }
    } else {
      row["phase"] = "lower";
      row["kind"] = "range.temporary";
      row["rule"] = "class.temporary";
      row["cleanup"] =
          event.kind == Kind::RangeScope ? "range-scope" : "full-expression";
    }
    list.push_back(std::move(row));
  }
  return dialect.describe({{"format", "cfcpp.lifetime/1"},
                           {"draft", dialect.draft()},
                           {"target", "vm"},
                           {"truncated", overflow},
                           {"events", std::move(list)}});
}
} // namespace cf
