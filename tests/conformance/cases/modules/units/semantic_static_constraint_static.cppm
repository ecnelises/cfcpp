export module semantic_static_constraint_static;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  static int f()
    requires Good<Q>
  {
    return 42;
  }
};
