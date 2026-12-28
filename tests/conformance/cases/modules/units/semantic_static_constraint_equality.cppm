export module semantic_static_constraint_equality;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int n;
  bool operator==(const X &) const
    requires Good<Q>
  = default;
};
