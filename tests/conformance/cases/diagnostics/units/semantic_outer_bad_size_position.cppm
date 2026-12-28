export module semantic_outer_bad_size_position;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T, int N> struct X {
  template<class V>
  int f(V v) const
    requires Count<sizeof(T)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<N> && true)
  {
    return 42;
  }
};
