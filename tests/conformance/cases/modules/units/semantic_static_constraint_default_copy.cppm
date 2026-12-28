export module semantic_static_constraint_default_copy;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int n;
  X() = default;
  X(const X &)
    requires Good<Q>
  = default;
};
