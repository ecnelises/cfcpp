export module semantic_member_map_typedef_array;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  typedef T Q[2];
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T[2]> && true)
  {
    return 42;
  }
};
