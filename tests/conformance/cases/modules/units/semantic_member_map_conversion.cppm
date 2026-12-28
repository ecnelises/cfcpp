export module semantic_member_map_conversion;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  operator int() const
    requires A<Q>
  {
    return 1;
  }
  operator int() const
    requires(A<T> && true)
  {
    return 42;
  }
};
