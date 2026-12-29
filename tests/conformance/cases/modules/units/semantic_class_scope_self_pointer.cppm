export module semantic_class_scope_self_pointer;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  using S = const X<T, U> *;
  int f() const
    requires A<S>
  {
    return 1;
  }
  int f() const
    requires(A<const X<T, U> *> && true)
  {
    return 42;
  }
};
