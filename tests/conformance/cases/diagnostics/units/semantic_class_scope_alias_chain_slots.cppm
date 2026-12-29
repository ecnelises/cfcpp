export module semantic_class_scope_alias_chain_slots;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  using P = T;
  using Q = U;
  using S = X;
  using M = const T *;
  int f() const
    requires A<typename X<T, U>::S::P>
  {
    return 1;
  }
  int f() const
    requires(A<U> && true)
  {
    return 42;
  }
};
