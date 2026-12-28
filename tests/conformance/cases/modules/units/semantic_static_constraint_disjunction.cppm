export module semantic_static_constraint_disjunction;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires(Good<0> || Good<Q>)
  {
    return 42;
  }
  int f() const { return 1; }
};
