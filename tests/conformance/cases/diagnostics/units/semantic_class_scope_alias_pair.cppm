export module semantic_class_scope_alias_pair;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T, class U> struct X {
  using P = T;
  using Q = U;
  int f() const
    requires A<X::P>
  {
    return 1;
  }
  int f() const
    requires(A<X::Q> && true)
  {
    return 42;
  }
};
