export module semantic_static_mapping_parameter_size;
export template<int V>
concept Count = (V > 0);
export inline constexpr int N = 4;
export template<int N> struct X {

  int f() const
    requires Count<sizeof(N)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(::N)> && true)
  {
    return 42;
  }
};
