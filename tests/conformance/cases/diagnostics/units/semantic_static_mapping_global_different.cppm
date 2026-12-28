export module semantic_static_mapping_global_different;
export template<int V>
concept Count = (V > 0);
export inline constexpr int Q = 5;
export template<int N> struct X {
  static constexpr int Q = 4;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<::Q> && true)
  {
    return 42;
  }
};
