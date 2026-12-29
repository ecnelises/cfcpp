export module semantic_class_scope_alias_inner;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T> struct X {
  using P = T;
  using Y = X;
  int f() const
    requires A<typename X::Y::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
