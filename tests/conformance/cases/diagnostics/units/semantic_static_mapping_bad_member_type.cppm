export module semantic_static_mapping_bad_member_type;

export template<int V>
concept C = (V > 0);
export template<class T> struct X {
  static constexpr T Q = 4;
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<4> && true)
  {
    return 42;
  }
};
