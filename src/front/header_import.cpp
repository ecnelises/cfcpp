#include "front/pp.hpp"
#include <algorithm>

namespace cf::front {
bool Macro::compatible(const Macro &other) const {
  return function == other.function && variadic == other.variadic &&
         params == other.params &&
         render(body, true) == render(other.body, true);
}

void MacroHistory::merge(const MacroHistory &from) {
  removed.insert(from.removed.begin(), from.removed.end());
  active.insert(from.active.begin(), from.active.end());
  for (auto &definition : removed)
    active.erase(definition);
}

void Preprocessor::undefine(const string &id) {
  if (auto found = definitions.find(id); found != definitions.end()) {
    auto &history = found->second;
    history.removed.merge(history.active);
    history.active.clear();
  }
  macros.erase(id);
  conflicts.erase(id);
}

void Preprocessor::merge_macros(const MacroTable &table) {
  for (auto &[id, imported] : table) {
    if (id == "module" || id == "import" || keyword(id))
      continue;
    auto &history = definitions[id];
    bool had_definition = !history.active.empty();
    history.merge(imported);
    conflicts.erase(id);
    if (history.active.empty()) {
      if (had_definition)
        macros.erase(id);
      continue;
    }
    auto &first = *history.active.begin();
    if (std::ranges::any_of(history.active, [&](auto &definition) {
          return !first->compatible(*definition);
        }))
      conflicts.insert(id);
    macros[id] = first;
  }
}

bool Preprocessor::import_header(const Tokens &tokens, size_t begin,
                                 size_t end) {
  auto start = begin + size_t(tokens[begin].is("export")) + 1;
  if (start >= end ||
      (!tokens[start].is("<") && tokens[start].kind != Kind::String &&
       !macros.contains(tokens[start].text)))
    return false;
  auto loc = tokens[start - 1].loc;
  Tokens line(tokens.begin() + start, tokens.begin() + end);
  // A direct header-name is one preprocessing token. The second form of
  // pp-import instead forms the header name after macro replacement.
  if (!line.front().is("<") && line.front().kind != Kind::String)
    line = expand(line);
  result.tokens.insert(result.tokens.end(), tokens.begin() + begin,
                       tokens.begin() + start);
  result.tokens.insert(result.tokens.end(), line.begin(), line.end());
  if (line.empty() ||
      (!line.front().is("<") && line.front().kind != Kind::String))
    return true;
  auto h = header(line, loc);
  auto path = find(h, true);
  // A dependency scan may precede generation of an imported header.
  if (path.empty()) {
    if (opt.scanning)
      return true;
    fail(loc, "header unit not found: " + h.name, "E.module.header");
  }
  auto key = opt.project.identity(path);
  if (headers.active.size() >= 128)
    fail(loc, "header import depth exceeded", "E.module.depth");
  if (!headers.active.insert(key).second)
    fail(loc, "cyclic header import of '" + h.name + "'", "E.module.cycle");
  auto it = headers.sources.find(key);
  if (it == headers.sources.end()) {
    Preprocessor child(opt, &headers);
    child.system_dependency = h.system_path;
    auto unit = child.run(path);
    it = headers.sources
             .emplace(key,
                      HeaderSource{std::move(unit),
                                   std::move(child.definitions), path.string()})
             .first;
  }
  headers.active.erase(key);
  merge_macros(it->second.macros);
  return true;
}
} // namespace cf::front
