export module semantic_class_scope_mixed_position;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U, int N> struct X {
  using Q = U;
  int f() const
    requires A<typename X<T, U, N>::Q>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
