#pragma once
#include "base/observe.hpp"
#include <unordered_map>

namespace cf::front {
struct Context;
struct Template;
struct TemplateParam;

// A deferred operation resumes the causal context of its first request.
struct SemanticCause {
  unsigned parent = 0;
  bool tentative = false;
};

struct ScopedSemanticCause {
  SemanticCause &active;
  SemanticCause saved = active;
  ~ScopedSemanticCause() { active = saved; }
};

// These handles expire with the unit. A specialization can be named
// before its definition is chosen, or acquire a body after a first use.
struct Observations {
  unsigned unit = 1;
  SemanticCause cause;
  std::unordered_map<const void *, unsigned> entities;
  std::unordered_map<string, unsigned> applications;
};

// A single record spans the operation and its outcome. Even a truncated
// log contains a closed prefix of causes. Nested parsing can reallocate
// the log, so the guard never keeps a reference to one of its entries.
class SemanticEvent {
  Observations &state;
  SemanticTrace *log = nullptr;
  unsigned id = 0;
  ScopedSemanticCause scope{state.cause};
  void identify(unsigned &identity);

public:
  SemanticEvent(Context &ctx, string_view kind, string_view rule,
                const Loc &use, const Template *pattern = nullptr,
                bool trial = false);
  SemanticEvent(const SemanticEvent &) = delete;
  SemanticEvent &operator=(const SemanticEvent &) = delete;
  explicit operator bool() const { return log; }
  Json &row() { return log->at(id); }
  void entity(const void *identity);
  void binding(const TemplateParam &param, size_t index, string_view origin,
               string_view argument, size_t supplied = 0, size_t count = 0);
  void application(const string &key);
  void finish(string_view outcome);
  bool satisfied(bool result);
  void reject(const Error &error, string_view outcome = "failed");
};
} // namespace cf::front
