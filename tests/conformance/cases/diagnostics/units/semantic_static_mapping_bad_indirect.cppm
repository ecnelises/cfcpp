export module semantic_static_mapping_bad_indirect;

export template<int V>
concept Count = (V > 0);

export template<int N> struct X {
  static constexpr int Q = N;
  static constexpr int R = Q;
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
