export module semantic_static_mapping_global_literal;
export template<int V>
concept Count = (V > 0);
export inline constexpr int Q = 4;
export template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Count<::Q>
  {
    return 1;
  }
  int f() const
    requires(Count<4> && true)
  {
    return 42;
  }
};
