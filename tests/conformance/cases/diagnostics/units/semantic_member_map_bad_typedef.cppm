export module semantic_member_map_bad_typedef;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  typedef T Q;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<int> && true)
  {
    return 42;
  }
};
