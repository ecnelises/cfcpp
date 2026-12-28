export module semantic_static_constraint_bad_empty;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 4;
export template<class... T> struct X {
  static constexpr int Q = sizeof...(T);
  int f() const
    requires Good<Q>
  {
    return 42;
  }
};
