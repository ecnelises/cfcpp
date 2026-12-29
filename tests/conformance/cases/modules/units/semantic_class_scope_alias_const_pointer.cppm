export module semantic_class_scope_alias_const_pointer;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T> struct X {
  using P = T;
  int f() const
    requires A<const typename X<T>::P *>
  {
    return 1;
  }
  int f() const
    requires(A<const T *> && true)
  {
    return 42;
  }
};
