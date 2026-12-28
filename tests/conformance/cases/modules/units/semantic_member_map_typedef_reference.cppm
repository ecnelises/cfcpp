export module semantic_member_map_typedef_reference;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  typedef T &Q;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T &> && true)
  {
    return 42;
  }
};
