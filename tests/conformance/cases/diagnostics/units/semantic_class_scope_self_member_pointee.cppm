export module semantic_class_scope_self_member_pointee;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  using P = T;
  using Q = U;
  using S = X;
  using M = const T *;
  int f() const
    requires A<X::M>
  {
    return 1;
  }
  int f() const
    requires(A<const U *> && true)
  {
    return 42;
  }
};
