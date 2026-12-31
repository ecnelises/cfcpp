export module semantic_argument_clauses;

export template<class C> constexpr int by_name(C cb, int x) {
  return cb({.n = x});
}
export template<class C> constexpr int nested(C cb, int x) {
  return cb({{x}});
}
export template<class C> constexpr int empty(C cb) { return cb({}); }
