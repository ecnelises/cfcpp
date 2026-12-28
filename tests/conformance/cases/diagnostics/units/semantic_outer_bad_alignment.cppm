export module semantic_outer_bad_alignment;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  template<class V>
  int f(V v) const
    requires Count<alignof(T)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<4> && true)
  {
    return 42;
  }
};
