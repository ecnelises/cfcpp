export module semantic_member_map_ctor;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int result;
  using Q = T;
  X(int)
    requires A<Q>
  {
    result = 1;
  }
  X(int)
    requires(A<T> && true)
  {
    result = 42;
  }
};
