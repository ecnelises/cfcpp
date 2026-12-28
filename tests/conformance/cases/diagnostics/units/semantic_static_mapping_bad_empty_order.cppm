export module semantic_static_mapping_bad_empty_order;

export template<int V>
concept C = (V > 0);
export template<class... T> struct X {
  static constexpr int Q = sizeof...(T) + 1;
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<1> && true)
  {
    return 42;
  }
};
