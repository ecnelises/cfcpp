export module semantic_class_scope_pack_empty;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class... U> struct X {
  using P = T;
  int f() const
    requires A<X<T, U...>::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
