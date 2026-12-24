#include "front/match.hpp"
#include "front/reflection.hpp"

namespace cf::front {
uint64_t ReflectionStore::annotate(uint64_t target, uint64_t constant,
                                   Loc loc) {
  const auto &r = get(constant, loc);
  Reflection a{Entity::Annotation, {}, r.type, loc};
  a.index = constant;
  // Two occurrences can have identical values and source positions
  // after macro expansion or template instantiation.
  a.key = loc.str() + "@" + to_string(entries.size());
  auto id = intern(std::move(a));
  if (target)
    annotations[target].push_back(id);
  return id;
}

void ReflectionStore::annotate(uint64_t target, const Args &values) {
  auto &list = annotations[target];
  for (auto e : values)
    list.push_back(e->bits);
}

void Parser::read_annotation() {
  auto &store = reflections(ctx);
  store.active = true;
  auto e = decay(expression(3));
  if (!e->type || !structural(e->type) || e->type->ref())
    diagnostic(e->loc, "annotation requires a structural value",
               "E.annotation");
  if (e->type->ptr())
    e = template_value(ctx, e).expression;
  auto id = store.annotate(0, store.constant(e), e->loc);
  // A single annotation on a simple-declaration applies to every
  // declarator in its list, with one shared identity.
  annotations.push_back(ctx.literal(e->loc, ty[K::Info], id));
}

void Parser::attach_annotations(const Args &values, Variable *v, Function *f,
                                Ty t, const Template *pattern) {
  if (values.empty())
    return;
  auto &store = reflections(ctx);
  auto id = v   ? store.variable(v, fn)
            : f ? store.function(f)
            : t ? store.type(t)
                : store.pattern(pattern);
  store.annotate(id, values);
}
} // namespace cf::front
