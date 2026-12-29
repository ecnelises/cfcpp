export module semantic_class_scope_alias_reordered;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T, class U> struct X {
  using P = T;
  int f() const
    requires A<typename X<U, T>::P>
  {
    return 1;
  }
  int f() const
    requires(A<T> && true)
  {
    return 42;
  }
};
