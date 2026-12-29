export module semantic_class_scope_self_add_pointer;
export template<class V> struct Tag {};
export template<class U>
concept A = sizeof(Tag<U>) > 0;
export template<class T, class U> struct X {
  using S = X;
  int f() const
    requires A<typename X<T, U>::S>
  {
    return 1;
  }
  int f() const
    requires(A<X *> && true)
  {
    return 42;
  }
};
