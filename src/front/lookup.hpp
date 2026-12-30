#pragma once
#include "front/ast.hpp"

namespace cf::front {
enum class NameLinkage { None, Internal, Module, External };
NameLinkage name_linkage(const Context &ctx, const Function &f);
NameLinkage name_linkage(const Context &ctx, const Template &def);
NameLinkage name_linkage(const Context &ctx, const Variable &v);
NameLinkage name_linkage(const Context &ctx, Ty type);

// Gather exclusions while parsing the callee. The overload attempt starts
// only after its arguments have been parsed, possibly after nested calls.
struct LookupExclusion {
  string path;
  Loc declaration;
  bool is_template;
  unsigned entity;
  unsigned definition;
  const DeclarationIndex::Point *introduction;
  Json event(unsigned attempt, bool adl) const;
};
struct LookupBuffer {
  size_t limit;
  vector<LookupExclusion> excluded;
  void add(LookupExclusion item);
};

// A transient view of one semantic query. Epochs compare declarations
// within a translation, never across compiler invocations. Module reachability
// remains independent of class access and namespace visibility.
struct SemanticContext {
  const DeclarationIndex &declarations;
  unsigned definition, instantiation;
  const ModuleVisibility *modules;
  string module;
  const string &file;
  // Only dependent ADL merges the template's context with that of
  // the instantiating translation unit ([temp.dep.candidate]).
  bool dependent_adl = false;
  bool hidden_header_name(const string &path, unsigned entity = 0) const;
  bool hidden_directive(const string &scope, const string &target) const;
  bool foreign_module(const string &path) const;
  bool visible(const Map<DeclarationIndex::Point> &bindings,
               const string &path) const;
  bool excluded(const string &path, const auto *item, unsigned limit,
                LookupBuffer *buffer = nullptr) const {
    if (item->owner)
      return false;
    auto first = item->first_declaration;
    if (modules && hidden_header_name(path, first))
      return true;
    if (!limit)
      return false;
    const DeclarationIndex::Point *point = nullptr;
    if (first <= limit) {
      auto bindings = declarations.introductions.find(path);
      if (bindings == declarations.introductions.end())
        return false;
      auto it = bindings->second.find(first);
      if (it == bindings->second.end() || it->second.epoch <= limit)
        return false;
      // Importing an existing global declaration at the same path only
      // introduces it to the importer. Lookup in the original header still
      // uses the declaration point, including for alias-template deduction.
      if (modules && it->second.imported && item->name == path &&
          modules->headers.contains(file))
        return false;
      point = &it->second;
    }
    if (buffer) {
      if constexpr (requires { item->function_template; }) {
        if (!item->function_template)
          buffer->add({path, item->loc, false, first, limit, point});
      } else if (item->kind() == TemplateKind::Function)
        buffer->add({path, item->loc, true, first, limit, point});
    }
    return true;
  }
};
} // namespace cf::front
