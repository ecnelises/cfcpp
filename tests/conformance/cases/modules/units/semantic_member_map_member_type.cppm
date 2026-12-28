export module semantic_member_map_member_type;
export template<class T>
concept A = sizeof(T) > 0;
export struct R {
  using type = int;
};
export template<class T> struct X {
  using Q = typename T::type;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<typename T::type> && true)
  {
    return 42;
  }
};
