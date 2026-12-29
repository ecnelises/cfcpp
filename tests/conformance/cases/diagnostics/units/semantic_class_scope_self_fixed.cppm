export module semantic_class_scope_self_fixed;
export template<class V> struct Tag {};
export template<class U>
concept A = (sizeof(Tag<U>) > 0);
export template<class T> struct X {
  int f() const
    requires A<X>
  {
    return 1;
  }
  int f() const
    requires(A<X<int>> && true)
  {
    return 42;
  }
};
