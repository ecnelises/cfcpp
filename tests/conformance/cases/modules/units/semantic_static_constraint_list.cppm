export module semantic_static_constraint_list;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int R = N, Q = R + 1;
  int f() const
    requires Good<Q>
  {
    return 42;
  }
};
