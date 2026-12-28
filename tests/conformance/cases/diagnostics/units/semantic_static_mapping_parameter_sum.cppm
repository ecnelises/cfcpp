export module semantic_static_mapping_parameter_sum;
export template<int V>
concept Count = (V > 0);
export inline constexpr int N = 4;
export template<int N> struct X {

  int f() const
    requires Count<N + 1>
  {
    return 1;
  }
  int f() const
    requires(Count<::N + 1> && true)
  {
    return 42;
  }
};
