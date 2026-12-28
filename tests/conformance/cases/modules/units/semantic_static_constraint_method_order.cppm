export module semantic_static_constraint_method_order;
export template<int V>
concept Good = (V > 0);
export inline constexpr int Q = 0;
export template<int N> struct X {
  static constexpr int Q = N;
  template<class T>
  int f(T v) const
    requires Good<Q>
  {
    return 1;
  }
  template<class T>
  int f(T v) const
    requires(Good<Q> && sizeof(T) > 0)
  {
    return v;
  }
};
