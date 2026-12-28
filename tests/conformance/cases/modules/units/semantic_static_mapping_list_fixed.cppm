export module semantic_static_mapping_list_fixed;

export template<int V>
concept C = (V > 0);
export template<class T> struct X {
  static constexpr int Q = sizeof(T), R = 4;
  int f() const
    requires C<R>
  {
    return 1;
  }
  int f() const
    requires(C<4> && true)
  {
    return 42;
  }
};
