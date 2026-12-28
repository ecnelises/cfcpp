export module semantic_outer_bad_reference;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int f(int v) const
    requires A<T &>
  {
    return 1;
  }
  int f(int v) const
    requires(A<int &> && true)
  {
    return 42;
  }
};
