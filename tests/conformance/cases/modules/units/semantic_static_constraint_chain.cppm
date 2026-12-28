export module semantic_static_constraint_chain;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N, R = Q;
  int f() const
    requires Good<R>
  {
    return 42;
  }
  int f() const { return 1; }
};
