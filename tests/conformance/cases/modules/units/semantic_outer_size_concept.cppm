export module semantic_outer_size_concept;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T>
concept Kind = Count<sizeof(T)>;
export template<class T> struct X {
  int f(int v) const
    requires Count<sizeof(T)>
  {
    return 1;
  }
  int f(int v) const
    requires(Kind<T> && true)
  {
    return 42;
  }
};
