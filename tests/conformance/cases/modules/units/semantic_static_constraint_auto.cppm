export module semantic_static_constraint_auto;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr auto Q = N;
  int f() const
    requires Good<Q>
  {
    return 42;
  }
};
