export module semantic_static_constraint_fallback;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 4;
export template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Good<Q>
  {
    return 1;
  }
  int f() const { return 42; }
};
