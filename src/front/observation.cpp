#include "front/observation.hpp"
#include "front/ast.hpp"

namespace cf::front {
SemanticEvent::SemanticEvent(Context &ctx, string_view kind, string_view rule,
                             const Loc &use, const Template *pattern,
                             bool trial)
    : state(ctx.observations) {
  if (!ctx.opt.semantics || kind.empty() || ctx.opt.semantics->full())
    return;
  log = ctx.opt.semantics;
  parent = state.parent;
  tentative = state.tentative;
  Json info{{"phase", "frontend"},
            {"unit", state.unit},
            {"kind", kind},
            {"rule", rule},
            {"location", use.json()},
            {"tentative", tentative || trial},
            {"instantiation_epoch", ctx.declarations.epoch},
            {"outcome", "interrupted"}};
  if (parent)
    info["parent"] = parent;
  if (pattern) {
    info["template"] = pattern->name;
    info["declaration"] = pattern->loc.json();
    if (pattern->first_declaration)
      info["declaration_id"] = pattern->first_declaration;
    if (!pattern->body.empty()) {
      auto &token = pattern->body.front();
      if (token.lookup_epoch)
        info["definition_epoch"] = token.lookup_epoch;
      if (!pattern->forward)
        info["definition"] = token.loc.json();
    }
  }
  state.parent = id = log->record(std::move(info));
  state.tentative = tentative || trial;
}

SemanticEvent::~SemanticEvent() {
  if (log) {
    state.parent = parent;
    state.tentative = tentative;
  }
}

void SemanticEvent::identify(unsigned &identity) {
  if (!identity)
    identity = id;
  row()["entity_id"] = identity;
}

void SemanticEvent::binding(const TemplateParam &param, size_t index,
                            string_view origin, string_view argument,
                            size_t supplied, size_t count) {
  auto &event = row();
  event["binding_count"] = unsigned(index + 1);
  if (index >= 32)
    return;
  Json item{{"position", unsigned(index)},
            {"parameter", param.name},
            {"kind", param.template_params ? "template"
                     : param.type          ? "type"
                                           : "value"},
            {"origin", origin}};
  if (param.pack) {
    item["elements"] = unsigned(count);
    item["explicit_elements"] = unsigned(supplied);
  } else {
    item["argument"] = argument;
    if (origin == "default")
      item["default_site"] = param.fallback.front().loc.json();
  }
  if (!index)
    event["bindings"] = Json::Array{};
  std::get<Json::Array>(event["bindings"].data).push_back(std::move(item));
}

void SemanticEvent::entity(const void *identity) {
  if (log && identity)
    identify(state.entities[identity]);
}

void SemanticEvent::application(const string &key) {
  if (log) {
    row()["instance"] = key;
    identify(state.applications[key]);
  }
}

void SemanticEvent::finish(string_view outcome) {
  if (log)
    row()["outcome"] = outcome;
}

bool SemanticEvent::satisfied(bool result) {
  finish(result ? "satisfied" : "unsatisfied");
  return result;
}

void SemanticEvent::reject(const Error &error, string_view outcome) {
  if (log) {
    finish(outcome);
    row()["reason"] = Json{{"location", error.loc.json()},
                           {"code", error.code},
                           {"message", error.what()}};
  }
}
} // namespace cf::front
