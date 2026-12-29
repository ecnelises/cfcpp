export module semantic_class_scope_fixed_parameter;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  using P = int;
  int f() const
    requires A<X<T, U>::P>
  {
    return 1;
  }
  int f() const
    requires(A<U> && true)
  {
    return 42;
  }
};
