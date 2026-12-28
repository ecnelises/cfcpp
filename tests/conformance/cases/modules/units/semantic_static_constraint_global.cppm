export module semantic_static_constraint_global;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires(Q > ::Q)
  {
    return 42;
  }
  int f() const { return 1; }
};
