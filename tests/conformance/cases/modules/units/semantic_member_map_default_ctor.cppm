export module semantic_member_map_default_ctor;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int result;
  using Q = T;
  X()
    requires A<Q>
  {
    result = 1;
  }
  X()
    requires(A<T> && true)
  {
    result = 42;
  }
};
