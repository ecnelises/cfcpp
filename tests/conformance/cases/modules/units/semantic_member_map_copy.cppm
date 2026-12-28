export module semantic_member_map_copy;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int result;
  X() = default;
  using Q = T;
  X(const X &)
    requires A<Q>
  {
    result = 1;
  }
  X(const X &)
    requires(A<T> && true)
  {
    result = 42;
  }
};
