export module semantic_class_scope_alias_second;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T, class U> struct X {
  using Q = U;
  int f() const
    requires A<typename X<T, U>::Q>
  {
    return 1;
  }
  int f() const
    requires(A<U> && true)
  {
    return 42;
  }
};
