export module semantic_outer_bad_member_positions;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T, class U> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<U> && true)
  {
    return 42;
  }
};
