export module semantic_static_constraint_move_assignment;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  int n;
  X &operator=(X &&)
    requires Good<Q>
  = default;
};
