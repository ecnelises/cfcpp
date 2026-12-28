export module semantic_static_mapping_bad_fixed_value;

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
    requires(Count<4> && true)
  {
    return 42;
  }
};
