export module semantic_static_mapping_global_initializer;
export template<int V>
concept Count = (V > 0);
export inline constexpr int Q = 4;
export template<int N> struct X {
  static constexpr int Q = N;
  static constexpr int R = ::Q;
  int f() const
    requires Count<R>
  {
    return 1;
  }
  int f() const
    requires(Count<4> && true)
  {
    return 42;
  }
};
