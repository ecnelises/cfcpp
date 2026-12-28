export module semantic_static_mapping_bad_distinct;

export template<int V>
concept Count = (V > 0);

export template<int N> struct X {
  static constexpr int Q = N;
  static constexpr int R = Q;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<R> && true)
  {
    return 42;
  }
};
