export module semantic_static_constraint_method_head;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  template<class T>
    requires Good<Q>
  int f(T v) const {
    return v;
  }
};
