export module semantic_static_constraint_constructor;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int n;
  X()
    requires Good<Q>
      : n(42) {}
  X() : n(1) {}
};
