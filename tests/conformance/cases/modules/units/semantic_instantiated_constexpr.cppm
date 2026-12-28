export module semantic_instantiated_constexpr;
export template<class T> constexpr T twice(T n) { return n + n; }
static_assert(twice(5) == 10);
