export module semantic_static_mapping_parameter_fixed;
export template<int V>
concept Count = (V > 0);
export inline constexpr int N = 4;
export template<int N> struct X {

  int f() const
    requires Count<::N>
  {
    return 1;
  }
  int f() const
    requires(Count<4> && true)
  {
    return 42;
  }
};
