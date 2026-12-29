export module semantic_class_scope_dependent_position;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export struct I {
  using type = int;
};
export template<class T, class U> struct X {
  using P = typename T::type;
  int f() const
    requires A<typename X<T, U>::P>
  {
    return 1;
  }
  int f() const
    requires(A<typename U::type> && true)
  {
    return 42;
  }
};
