export module semantic_class_scope_alias_equivalent;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T> struct X {
  using P = T;
  int f() const
    requires A<typename X<P>::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
